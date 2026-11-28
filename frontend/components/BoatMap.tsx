"use client";

import { CircleMarker, MapContainer, Polyline, Popup, TileLayer } from "react-leaflet";
import { useEffect, useState } from "react";
import type { LatLngTuple } from "leaflet";

export default function BoatMap() {
  const [route, setRoute] = useState<LatLngTuple[] | null>(null);
  const [error, setError] = useState<string | null>(null);

  useEffect(() => {
    const controller = new AbortController();

    async function loadRoute() {
      try {
        // Files in public/ are served directly from the site's root URL.
        const response = await fetch("/route.json", {
          signal: controller.signal,
          cache: "no-store",
        });
        if (!response.ok) {
          throw new Error("Could not load route.json. Run the C++ parser first.");
        }

        const data: unknown = await response.json();
        // The parser writes an array of [latitude, longitude] pairs.
        if (!Array.isArray(data) || !data.every((point) =>
          Array.isArray(point) && point.length === 2 &&
          typeof point[0] === "number" && Number.isFinite(point[0]) && Math.abs(point[0]) <= 90 &&
          typeof point[1] === "number" && Number.isFinite(point[1]) && Math.abs(point[1]) <= 180
        )) {
          throw new Error("route.json must contain valid [latitude, longitude] pairs.");
        }
        setRoute(data as LatLngTuple[]);
      } catch (error) {
        if (!controller.signal.aborted) {
          setError(error instanceof Error ? error.message : "Could not load route.");
        }
      }
    }

    void loadRoute();
    return () => controller.abort();
  }, []);

  if (error) return <div className="map-loading" role="alert">{error}</div>;
  if (route === null) return <div className="map-loading" role="status">Loading route…</div>;
  if (route.length === 0) return <div className="map-loading">No positions found in route.json.</div>;

  const start = route[0];
  const end = route[route.length - 1];

  return (
    <MapContainer
      bounds={route}
      boundsOptions={{ padding: [40, 40], maxZoom: 16 }}
      className="boat-map"
      scrollWheelZoom={true}
    >
      <TileLayer
        attribution='&copy; <a href="https://www.openstreetmap.org/copyright">OpenStreetMap</a> contributors'
        url="https://{s}.tile.openstreetmap.org/{z}/{x}/{y}.png"
      />
      <Polyline positions={route} pathOptions={{ color: "#2563eb", weight: 4 }} />
      <CircleMarker center={start} radius={7} pathOptions={{ color: "#15803d", fillOpacity: 1 }}>
        <Popup>Start of route</Popup>
      </CircleMarker>
      <CircleMarker center={end} radius={7} pathOptions={{ color: "#dc2626", fillOpacity: 1 }}>
        <Popup>End of route</Popup>
      </CircleMarker>
    </MapContainer>
  );
}
