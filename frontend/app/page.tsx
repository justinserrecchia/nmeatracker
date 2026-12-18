"use client";

import MapLoader from "../components/MapLoader";
import { useState } from "react";

export default function Home() {
  const [isRunning, setIsRunning] = useState(false);
  const [resetCount, setResetCount] = useState(0);
  const [multiplier, setMultiplier] = useState(1);
  const [speed, setSpeed] = useState<number | null>(null);

  // Cycle through the available simulation speeds.
  function changeSpeed() {
      const speeds = [1, 2, 5, 10];

      const currentIndex = speeds.indexOf(multiplier);
      const nextIndex = (currentIndex + 1) % speeds.length;

      setMultiplier(speeds[nextIndex]);
  }

  // Stop the simulation and reset the playback controls.
  function resetSimulation() {
      setIsRunning(false);
      setMultiplier(1);
      setResetCount((previous) => previous + 1);
  }

  return (
    <main>
      <header>
        <h1>NMEA Tracker</h1>
        <p></p>
      </header>

      <section aria-label="Boat route">
        <div className="map-heading">
          <h2>Boat route</h2>
          <span></span>
        </div>
        <MapLoader isRunning={isRunning} multiplier={multiplier} resetCount={resetCount} onSpeedChange={setSpeed}/>
      </section>

      <p className="hint">
        Pan and zoom to explore. Click either endpoint for details.
      </p>

      <h3 aria-live="polite">Vessel Speed (MPH): {speed === null ? "Unavailable" : speed.toFixed(2)}</h3>
      <button onClick={() => setIsRunning(!isRunning)}>
        {isRunning ? "Pause Simulation" : "Run Simulation"}
      </button>
      <button onClick={changeSpeed}>
          {multiplier}x
      </button>
      <button onClick={resetSimulation}>
        Reset Simulation
      </button>
    </main>
  );
}