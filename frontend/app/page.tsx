import MapLoader from "../components/MapLoader";

export default function Home() {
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
        <MapLoader />
      </section>

      <p className="hint">
        Pan and zoom to explore. Click either endpoint for details.
      </p>
    </main>
  );
}
