from datetime import datetime, timezone
import time
from fastapi import FastAPI
from fastapi.middleware.cors import CORSMiddleware
import httpx

app = FastAPI(title="RA-MAP Feed Aggregator")
app.add_middleware(
    CORSMiddleware,
    allow_origins=["*"],
    allow_methods=["*"],
    allow_headers=["*"],
)

USGS_URL = "https://earthquake.usgs.gov/earthquakes/feed/v1.0/summary/4.5_day.geojson"
CELESTRAK_URL = "https://celestrak.org/NORAD/elements/gp.php?GROUP=STATIONS&FORMAT=JSON"
CACHE_TTL_SECONDS = 60
_cache = {"expires": 0.0, "payload": None}


@app.get("/api/feeds")
async def get_feeds():
    now = time.monotonic()
    if _cache["payload"] is not None and now < _cache["expires"]:
        return _cache["payload"]

    earthquakes = []
    satellites = []

    async with httpx.AsyncClient(timeout=15.0) as client:
        try:
            eq_resp = await client.get(USGS_URL)
            eq_resp.raise_for_status()
            for feat in eq_resp.json().get("features", [])[:100]:
                coords = feat.get("geometry", {}).get("coordinates") or []
                if len(coords) >= 2:
                    earthquakes.append({
                        "title": feat.get("properties", {}).get("title", "Seismic Event"),
                        "lon": coords[0],
                        "lat": coords[1],
                        "depth_km": coords[2] if len(coords) > 2 else None,
                    })
        except httpx.HTTPError:
            pass

        try:
            sat_resp = await client.get(CELESTRAK_URL)
            sat_resp.raise_for_status()
            for item in sat_resp.json()[:50]:
                satellites.append({
                    "name": item.get("OBJECT_NAME", "SAT"),
                    "norad_id": item.get("OBJECT_ID"),
                    "inclination": item.get("INCLINATION"),
                    "mean_motion": item.get("MEAN_MOTION"),
                })
        except httpx.HTTPError:
            pass

    payload = {
        "updated_at": datetime.now(timezone.utc).isoformat(),
        "earthquakes": earthquakes,
        "satellites": satellites,
    }
    _cache["payload"] = payload
    _cache["expires"] = now + CACHE_TTL_SECONDS
    return payload
