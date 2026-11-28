"use client";

import dynamic from "next/dynamic";

const BoatMap = dynamic(() => import("./BoatMap"), {
  ssr: false,
  loading: () => <div className="map-loading" role="status">Loading map…</div>,
});

export default function MapLoader() {
  return <BoatMap />;
}
