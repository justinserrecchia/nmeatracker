"use client";

import dynamic from "next/dynamic";

const BoatMap = dynamic(() => import("./BoatMap"), {
  ssr: false,
  loading: () => <div className="map-loading" role="status">Loading map…</div>,
});

export default function MapLoader(
    { isRunning, multiplier, resetCount, onSpeedChange }: {
        isRunning: boolean;
        multiplier: number;
        resetCount: number;
        onSpeedChange: (speed: number | null) => void;
    }
) {
  console.log("MapLoader multiplier:", multiplier);
    return (
        <BoatMap
            isRunning={isRunning}
            multiplier={multiplier}
            resetCount={resetCount}
            onSpeedChange={onSpeedChange}
        />
    );
}