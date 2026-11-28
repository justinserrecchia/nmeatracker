# NMEA Tracker frontend

Next.js, TypeScript, and React Leaflet frontend for displaying the parser's route output.

See the [project README](../README.md) for setup and sample data instructions.

From this directory:

| Command | Purpose |
|---|---|
| `npm run dev` | Start the development server |
| `npm run typecheck` | Check TypeScript types |
| `npm run build` | Create a production build |
| `npm start` | Serve the production build |

The map loads `public/route.json`, an array of `[latitude, longitude]` pairs. Run the C++ parser and refresh the page to update it.
