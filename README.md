# NMEA Tracker

A boat route viewer built with C++, Next.js, and Leaflet. It extracts GPS positions from an NMEA 2000 text log and plots the trip on an interactive map.

## How it works

1. The C++ parser reads the log and filters for PGN `129025` (Position, Rapid Update) and `129026` (Course and Speed Over Ground, Rapid Update).
2. It decodes the little-endian latitude and longitude values and writes timestamped positions with speed over ground in MPH to `frontend/public/route.json`.
3. The frontend loads that file and displays the route with start and end markers using OpenStreetMap tiles. During playback, it displays the recorded speed at the current position.

## Run locally

Requires Node.js 20.9+ and a C++ compiler with C++17 support. The commands below use PowerShell and `g++`.

From the project root, generate the route:

```powershell
New-Item -ItemType Directory -Force frontend/public | Out-Null
cd backend
g++ -std=c++17 main.cpp parser.cpp -o main.exe
.\main.exe
```

Then start the frontend:

```powershell
cd ../frontend
npm install
npm run dev
```

Open [localhost:3000](http://localhost:3000). Run the parser from `backend` so its relative file paths resolve correctly. After generating a new route, refresh the page.

## Sample data

The default input is `backend/samples/New_England_Buzzards_Bay_Synthetic.log`: a fictional 30-minute trip from the New Bedford waterfront into Buzzards Bay, Massachusetts. It contains 10,269 messages across nine PGNs, including 1,801 GPS positions alongside heading, speed, depth, wind, attitude, rate of turn, and battery data.

The sample is generated test data, not a real recording or a navigation route. Position and speed-over-ground messages are decoded; the other message types are skipped. Speed readings are matched to positions in the same timestamp second, which fits the sample's one-position/one-speed-per-second format. Missing or unavailable speed is exported as null.

To use another log, change the input path in `backend/main.cpp` and recompile. The expected line format is:

```text
timestamp,priority,pgn,source,destination,length,hex byte,hex byte,...
```

The current parser combines all `129025` messages. Logs with multiple GPS sources need source filtering to keep their positions and speed readings separate. Logs with multiple readings per second need finer timestamp matching.

## Project layout

| Path | Purpose |
|---|---|
| `backend/main.cpp` | Log parsing, coordinate decoding, and JSON export |
| `backend/samples/` | Input logs |
| `frontend/components/BoatMap.tsx` | Route loading and map rendering |
| `frontend/public/route.json` | Generated coordinates |
| `frontend/app/` | Page layout and styles |

This version processes saved logs; it does not connect to live boat hardware. Map tiles require an internet connection. PGN field reference: [CANboat documentation](https://canboat.github.io/canboat/canboat.html).
