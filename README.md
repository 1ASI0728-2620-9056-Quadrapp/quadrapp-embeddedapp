# Quadrapp Embedded (Wokwi)

Simulated ESP32 sensor node. It measures, and the edge decides: the LEDs show the state the edge answers.

```
ESP32 in Wokwi  --HTTP-->  edge  --HTTP-->  backend
```

| Part | Qty | Device | Pins |
| --- | --- | --- | --- |
| HC-SR04 | 4 | `demo-ss-n1-01` ... `demo-ss-n1-04` | TRIG 13, 14, 27, 26; ECHO 34, 35, 32, 33 |
| PIR | 2 | `demo-ps-01` (IN), `demo-ps-02` (OUT) | 36 (VP), 39 (VN) |
| Green / red LED | 4 + 4 | free / occupied; both off = unknown | 16, 17, 18, 19 / 4, 5, 23, 25 |
| LCD 16x2 I2C | 1 | free spaces and edge connection | SDA 21, SCL 22 |

## Run (VS Code with the PlatformIO and Wokwi extensions)

1. Register the sensors in the edge (once), from `edge/`: `flask --app app import-seed ../backend/tools/out/seed-output.json`.
   To try the node without the backend, use `flask --app app register-device <sensorId> SPACE_SENSOR|PASS_SENSOR` for the six ids.
2. Start the edge: `python app.py`.
3. Open this folder, build with PlatformIO, then F1 > **Wokwi: Start Simulator**.
4. Click an HC-SR04 and move its distance: up to 100 cm is occupied; more than 110 cm is free again.
   Click a PIR and simulate motion: one vehicle.

## Reaching the edge

`EDGE_URL` and `EDGE_API_KEY` are in `src/Config.h`; override them in `src/Secrets.h` (ignored by git).

- **Deployed edge (default URL):** `https://edge.54-198-188-252.sslip.io/api/v1/sensor-readings`, the edge that runs on
  the Quadrapp EC2 behind Caddy and publishes to the backend over MQTT. Works from wokwi.com without any gateway. Ask
  the team for its device key and define `EDGE_API_KEY` in `src/Secrets.h` (never commit it).
- **Edge on this computer:** `http://host.wokwi.internal:5001/api/v1/sensor-readings` with the edge's development key
  `dev-device-key`. It needs the Wokwi Private Gateway (F1 > **Enable Private Wokwi IoT Gateway**), a paid feature.

For the browser (wokwi.com), upload the files of `src/`, `diagram.json` and `libraries.txt`, and use an `https://` URL.

## Several nodes

A parking lot has several sensor nodes, each one covering a row, and all of them report to the same edge.
Every copy of the Wokwi project has the same circuit; `NODE_ID` in `src/Secrets.h` picks the spaces it covers:

| NODE_ID | Spaces | Pass sensors |
|---|---|---|
| 1 (default) | `demo-ss-n1-01` .. `demo-ss-n1-04` | `demo-ps-01` (IN), `demo-ps-02` (OUT) |
| 2 | `demo-ss-n1-05` .. `demo-ss-n1-08` | none (the PIRs are ignored, so entries are not counted twice) |
| 3 | `demo-ss-c1-01` .. `demo-ss-c1-04` | none |

To add a node in Wokwi: open the project, **Save a copy**, and in the copy's `src/Secrets.h` write:

```c
#define EDGE_API_KEY "<edge device key>"
#define NODE_ID 2
```

The edge emulator on the EC2 (`deploy/` of quadrapp-backend, profile `edge`) covers the remaining spaces of the
demo lot, so the app shows a full parking lot even when no Wokwi node is running.

Check the node identities without an ESP32: `sh test/run.sh`.

## Behavior

- Spaces are sampled every 2 s; an ultrasonic sensor without echo sends nothing and its LEDs go off.
- Passages wait in a queue of 32 while the edge is unreachable. The edge stamps the time on arrival, so a
  delayed passage counts when it is delivered. A request that times out is not repeated, to never count a car twice.
- A heartbeat per sensor every 60 s, without battery: the simulated sensors are mains powered.

Simplifications: a PIR also detects people (a real access would use an infrared barrier or an induction loop);
vehicles of one lane less than about 1.2 s apart count as one; HTTPS does not check the certificate; on real
hardware the 5 V ECHO needs a voltage divider.
