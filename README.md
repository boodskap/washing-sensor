# Washing Sensor

A small battery puck that sticks to the outside of a washing machine, feels it shake, and tells you when the wash has finished. It reports to a [home receiver](https://github.com/boodskap/lora-receiver) or a LoRaWAN gateway. You can print and build it yourself.

![The puck, beside the optional holder](docs/images/puck.png)

![The circuit board, both sides](docs/images/pcb.png)

![The board with the radio boards on it](docs/images/pcb_assembled.png)

> [!IMPORTANT]
> This is a proof of concept that a company can take further. The program compiles and its logic is tested on a computer with made-up washes. Nothing has been printed, wired or tried on a real washing machine yet, and nobody has made the circuit board. Have someone qualified check the design, the board and the wiring before you use them.

## What it does

- **Tells you when the wash is done.** By default, about 8 minutes after the last spin.
- **Is not fooled by soaking.** Standing still without a spin before it is taken for soaking or filling, and it waits three times as long.
- **Never touches the mains.** It only feels the shaking from outside. There is nothing to open and nothing to connect.
- **Comes off to charge.** Four magnets hold it. Pull it off, open the rubber plug and use any USB-C cable and charger.
- **Runs about a year on a charge.** That is [worked out, not measured](#battery-life).
- **Simple to build.** Use the [circuit board](#circuit-board), or plug two bought boards together and solder two wires. 75 × 44 × 27 mm.
- **Home receiver or LoRaWAN.** Each puck can use either, and you can switch it later without opening it. Both can pass the readings on to [Boodskap](https://boodskap.io), an IoT platform.

```mermaid
flowchart LR
  A[Washing sensor] -- LoRa --> R[Home receiver]
  B[Washing sensor] -- LoRaWAN --> G[Gateway and network server]
  R --> D[Notice on display and web page]
  R -- home Wi-Fi --> S[Boodskap]
  G --> S
```

There is no solar panel, because laundry corners are dark. A larger battery does the job.

## Contents

[Parts and cost](#parts-and-cost) · [Printing](#printing) · [Wiring](#wiring) · [Circuit board](#circuit-board) · [Loading the firmware](#loading-the-firmware) · [Assembly](#assembly) · [Using it](#using-it) · [How it decides](#how-it-decides) · [Battery life](#battery-life) · [LoRaWAN](#using-a-lorawan-gateway) · [Limits and cautions](#limits-and-cautions) · [Packaging](#packaging) · [To make this a product](#to-make-this-a-product)

## How it fits together

![Cutaway of the puck on the steel top of a washing machine](docs/images/cutaway.png)

![Exploded view of the puck with every part named](docs/images/exploded.png)

The magnets lie in pockets in the floor, behind 0.8 mm of plastic. The pictures are drawn from the 3D model. They show the version with the [circuit board](#circuit-board). Small details on the boards are simplified, and the antenna, the wires and the optional holder are left out.

## Parts and cost

One puck costs about **₹2,500** in parts, plus about ₹200 for the case and assembly materials, before delivery. The [receiver](https://github.com/boodskap/lora-receiver#parts-and-cost) costs about ₹3,100 and serves many sensors. Prices were seen in December 2026, and those marked "est." are estimates. DigiKey may add tax at checkout.

| Part | Qty | About ₹ |
|---|---|---|
| **Electronics and magnets** | | **2,500** |
| Seeed XIAO nRF52840 **Sense** ([DigiKey India](https://www.digikey.in/en/products/detail/seeed-technology-co-ltd/102010469/16652896)) | 1 | 1,490 |
| Seeed Wio-SX1262 for XIAO, LoRa radio ([Evelta](https://evelta.com/wio-sx1262-lora-module-for-xiao-seeed-studio)) | 1 | 617 |
| LiPo cell 103035, 3.7 V 1000 mAh, with protection board | 1 | 250 (est.) |
| JST plug and socket with wires, 2-pin ([Probots](https://probots.co.in/jst-sm-2-pin-connector-pair-15cm-wire.html)) | 1 | 39 |
| Neodymium disc magnet 10 × 2 mm ([Probots](https://probots.co.in/10mm-x-2mm-neodymium-magnet-disc.html)) | 4 | 96 |
| **Case and assembly** | | **200 (est.)** |
| PETG filament, about 47 g with the holder, and TPU filament, about 1 g | | 50 |
| M2.5 × 8 mm pan head screws | 4 | 10 |
| Epoxy glue, thin double-sided tape, foam tape, heat-shrink | | 140 |

- **It must be the Sense version.** The plain XIAO nRF52840 has no accelerometer.
- Check that a LoRa antenna for 865 MHz and pin headers come with the boards. If not, add about ₹150 (est.).
- The optional holder needs 4 more magnets, about ₹96.
- With the circuit board, leave out the JST SM pair and add about ₹200 (est.): your share of a small order of boards, the small parts, a JST PH plug with wires, two 1×7 pin rows and three M2 × 5 mm screws.
- No Indian shop with this exact cell in stock is confirmed yet. Any protected 3.7 V LiPo cell up to 35 × 30 × 11 mm fits.

You also need a soldering iron, a USB-C cable and a USB charger.

## Printing

The STL files in [`hardware/stl`](hardware/stl) are already turned the right way up, and none needs supports. The two 3MF files hold whole plates, one for each material. [The STEP file](hardware/washing_sensor.step) and [the parametric source](hardware/source) are there for changes.

| File | Copies | Material |
|---|---|---|
| `tub`, `lid` | 1 each | PETG |
| `usb_plug_TPU` | 1 | TPU |
| `holder_optional` | 1, only for machines without steel to stick to | PETG |

Use a 0.4 mm nozzle, 0.2 mm layers, 4 walls and 30% infill. Print the tub and the lid from the same version of these files: parts from before the circuit board (73 mm long) do not fit the new ones.

The tub was tested in a computer simulation, as a typical PETG print at room temperature. Gripping it with 50 N on each side and pulling it off with 80 N leaves a safety factor of 2.4. Pushing a USB plug against the board with 47 N in all leaves 3.1. A poor print could break at these loads. The glue, the screws, drops and long shaking were not tested.

## Wiring

This is the hand-wired way. The [circuit board](#circuit-board) below replaces it.

The diagram is also in [a PDF](docs/wiring_diagram.pdf) for printing.

![Wiring diagram with every part named](docs/images/wiring.png)

| From | To |
|---|---|
| Battery +, through the plug | XIAO BAT+ pad |
| Battery −, through the plug | XIAO BAT− pad |
| Wio-SX1262 | plugs onto the XIAO's two pin rows |
| LoRa antenna | the small round socket on the Wio-SX1262 |

1. Solder the battery lead to the BAT pads under the XIAO, before the radio board covers them.
2. **Cut the XIAO's D0 pin** flush with its black strip, before you join the two boards. It is the first pin on the left with the USB socket at the top. The radio board has a 10 kΩ resistor and a button on that pin. This program does not use D0, but anything you add there later would read wrong.
3. Join the boards. With no battery and no USB, check with a meter that there is **not** about 10 kΩ between D0 on the XIAO and 3V3.

D0, D6 and D7 stay free.

## Circuit board

The pictures of the board are [at the top of this page](#washing-sensor).

The board replaces the wiring above. The radio boards are the same bought ones, and the program does not change. It also protects the XIAO against a battery plugged in the wrong way round.

> [!IMPORTANT]
> This board has been designed and checked on a computer only. Nobody has made or tested one. Have someone qualified review it before you order it.

**Try its shape on paper first.** Print the [paper template](hardware/pcb/fabrication/washing_sensor_paper_template.pdf) on A4 at 100 % ("Actual size"), check its rulers, stick it on card, cut it out and lay it in the printed case. It shows the outline, the screw holes and the height, not the circuit.

| In [`hardware/pcb`](hardware/pcb) | What it is for |
|---|---|
| [`fabrication/washing_sensor_gerbers.zip`](hardware/pcb/fabrication/washing_sensor_gerbers.zip) | Upload this to a board maker: 2 layers, 1.6 mm, lead-free finish |
| [`washing_sensor_parts_list.csv`](hardware/pcb/fabrication/washing_sensor_parts_list.csv), [`washing_sensor_placement.csv`](hardware/pcb/fabrication/washing_sensor_placement.csv) | If the maker also fits the small parts. Shop part numbers are left empty: choose them, and check each part's direction in the maker's preview |
| [`washing_sensor_schematic.pdf`](hardware/pcb/fabrication/washing_sensor_schematic.pdf), [`washing_sensor_assembly_drawing.pdf`](hardware/pcb/fabrication/washing_sensor_assembly_drawing.pdf) | For whoever builds or reviews it |
| `washing_sensor.kicad_pro` | The KiCad 9 project, for changes |

The board is 29.8 × 36.8 mm. The battery socket (JST PH, 2 pins) and the two radio boards are soldered by hand.

1. Solder the small parts, and then the battery socket.
2. Solder a short, stiff wire to each BAT pad under the XIAO, standing straight down. Put the XIAO on with the wires through the two inner holes. Check that they touch nothing else, solder the 14 pins and then the two wires, and cut them short.
3. Solder two 1×7 pin rows for the LoRa board. It goes on **face down**, with the end that has the button at the end marked BUTTON. The wrong way round puts the supply on the wrong pins. Do not solder it to the rows: it has to come off again to reach the third screw. Cut all pins under the board to 2 mm or less.
4. Before the battery goes anywhere near, check with a meter that BAT+ and GND, 3V3 and GND, and 5V and GND are not joined.
5. Fit the antenna. Give the board its first power from USB only, without the battery, and load the program. Then unplug USB, check the battery's polarity with a meter against the + and − on the board, and plug it in. Ready-made leads come in both polarities.

The height of the LoRa board's sockets, the thickness of the two bought boards and the length of their pins are not confirmed by a maker's drawing. Measure yours before you order. The LoRa board has about 0.9 mm of room to the lid's closest part.

## Loading the firmware

The program loads from the Arduino IDE over USB-C. **Fit the antenna before you power the radio.**

1. In Preferences, add this board address: `https://files.seeedstudio.com/arduino/package_seeeduino_boards_index.json`
2. In Boards Manager, install **Seeed nRF52 Boards**. In Library Manager, install **RadioLib 8.0.0**.
3. Open `firmware/washing_sensor`, choose **Seeed XIAO nRF52840 Sense**, and upload. If the port does not appear, press the reset button twice quickly.

**Then give it the key of your home.** Until then it speaks with a key that is published in this repository, so anybody could pose as your sensor. On the receiver's page, open **Add a sensor** and press **Show the line**. With the sensor on USB, open the Serial Monitor, with line ending "New Line", send that line, and close the Serial Monitor again. You can do this now, before you close the case.

The green light blinks once when the radio works. Five red blinks mean that the radio was not found. The receiver needs the version from 25 December 2026 or later to know this sensor.

## Assembly

Test everything on the table first: load the program, and see that the puck appears on the receiver's web page.

1. Try each magnet on the machine's steel, and mark the side that faces it. For the puck alone the direction does not matter. With the holder, each pair must attract: check before you glue.
2. Glue the four magnets into the pockets in the tub's floor with epoxy, flush or lower. Let it cure fully. Keep magnets apart from each other while you work, because they snap together.
3. Stick the battery flat between the end wall and the fence, over the magnets, with thin double-sided tape. Never press, bend or pierce it. Keep sharp wire ends away from it.
4. Fix the electronics beside it, USB-C socket in the opening, and try a cable:
   - **Circuit board:** unplug the LoRa board, press the board onto the three posts with M2 × 5 mm screws, no longer ones, and plug the LoRa board back on. The screws matter, because the shaking reaches the accelerometer through the posts.
   - **Hand-wired:** fix the stack to the floor on the USB side of the tub with **thin** double-sided tape on a flat plastic spacer, so that the socket sits in the middle of the opening. Thick foam would soak up the shaking.
5. Stick the antenna flat under the lid, as far from the steel as it can be.
6. Glue the rubber plug's peg into its small seat beside the opening.
7. Plug in the battery. Put the lid's tongue into the slot in the end wall beside the USB opening, lower the lid, and close it with the four side screws. No wire may lie under the edge or across the battery's corners.

## Using it

1. Put the puck on flat, bare steel: the top or the upper part of a side, where nothing drips and nobody bumps into it. Wipe the place first.
2. If the machine has no steel there, stick the holder on with strong double-sided tape and set the puck into it.
3. Set up the [LoRa Receiver](https://github.com/boodskap/lora-receiver) and open its web page. The puck has its own card there, where you can name it.
4. Run a wash. Within a few minutes of washing the card says that it is running.

If the puck creeps during a spin, move it to the top of the machine or use the holder.

| What you see | What to do |
|---|---|
| "Finished" comes in the middle of a wash | Raise `still_min` to 12 or 15 |
| "Finished" comes late | Lower `still_min` |
| It misses gentle programs | Raise `sensitivity` to 7 or 8 |
| It says "running" when the machine is off | Lower `sensitivity`, or move the puck |

"Finished" goes away when the puck feels you unload, when the next wash starts, or after 6 hours.

**To charge it,** pull it off, open the rubber plug and connect a USB-C cable, away from water. A full charge takes a night.

### What it reports

| Name | Meaning |
|---|---|
| `finished` | yes when the wash is done. The receiver shows it as a notice |
| `running` | yes while it washes |
| `run_time_min` | length of this wash so far, or of the last one |
| `sensor_fault` | sent only when the accelerometer does not answer |
| `battery_mv`, `charging`, `battery_low` | its battery |

### Settings

They can be changed on the receiver's web page, from a LoRaWAN gateway and over USB.

| Name | At first | Meaning |
|---|---|---|
| `period_s` | 10800 | Seconds between the reports that say "still here". News does not wait for them |
| `sensitivity` | 6 | 1 to 10. 6 counts shaking from 0.014 g, 10 from 0.005 g |
| `still_min` | 8 | Finished after standing still for this many minutes, if it ended with a spin. Without a spin, three times as long |

For USB, open the Arduino IDE's Serial Monitor with line ending "New Line" and type `help`. Close it and the puck starts again with the new settings.

## How it decides

Every 20 seconds the accelerometer is switched on for about a second. The program works out how far the readings spread, which leaves gravity out.

- **Running:** at least 8 of the last 15 looks shake.
- **Spin:** one minute in which it shakes at least twice as hard as the average of this wash.
- **Finished:** nothing shakes for `still_min` minutes after a spin, or three times as long without one. Runs under 6 minutes are ignored, so that loading the machine is not told as a wash.

`vibration.h` and `shake_math.h` only measure shaking and know nothing about washing. Copy them unchanged into any other product with this board.

## Battery life

Expect to charge it about **once a year**. The estimate is 10 to 13 months for a new 1000 mAh cell at the home receiver. It has not been measured.

| Per day | About mAh |
|---|---|
| Sleeping, at 20 µA (at 50 µA) | 0.5 (1.2) |
| Feeling for a second, every 20 seconds | 0.4 |
| About 12 reports | 0.1 |
| The cell's own loss, taken as 3% a month, and its protection board | 1.1 |
| **Together** | **2.1 (2.8)** |

This counts 85% of the cell's capacity. The receiver shows the battery and warns when it is low. LoRaWAN over a long distance uses more.

## Using a LoRaWAN gateway

You need a LoRaWAN gateway in range and a network server, such as The Things Stack or ChirpStack 4. The firmware is set to India's IN865 band. For another country, change `LORAWAN_REGION` in `config.h`, and check that your antenna and the home receiver's frequency are allowed there.

1. Connect the puck by USB and type `show` to see its DevEUI. Register it as an OTAA device, Class A, LoRaWAN 1.0.4 with regional parameters RP002-1.0.4, and then type:
   ```
   joineui 0000000000000000
   appkey  <the 32 digits from the network server>
   link lorawan
   ```
2. Paste [`lorawan/payload_formatter.js`](lorawan/payload_formatter.js) into the network server, for uplinks and downlinks.
3. Make the network server or Boodskap alert you when `finished` is true.

To change settings, send a downlink on port 1. The puck takes it after its next report, which can be three hours away.

| JSON, with the formatter | Bytes | What it does |
|---|---|---|
| `{"period_minutes": 360}` | `00 01 C0 D1 02` | Minutes between the usual reports, 1 to 720 |
| `{"sensitivity": 8}` | `00 29 10` | Feel gentler shaking |
| `{"still_min": 12}` | `00 2F 18` | Wait 12 minutes after the last spin |
| `{"link": "receiver"}` | `02` | Go back to the home receiver |

The puck keeps within 30 seconds of sending a day, which is The Things Network's fair use limit. News may pass it: up to six messages at a time, and then one an hour.

## Limits and cautions

- **A convenience, not a safety device.** It cannot see leaks, faults or fire, and it cannot stop the machine.
- **The strengths are guesses.** Machines differ a lot, and no real one has been measured. Expect to adjust `sensitivity` and `still_min`.
- **Anti-crease programs** keep turning the drum now and then after the end, which delays the notice. Turn that off if you can.
- **Semi-automatic machines** have separate tubs. The washing tub does not spin, so its notice comes after three times `still_min`: set 2 or 3. Dryers are the same.
- **A machine that shakes the floor** can also move a puck on the appliance beside it.
- **Steel and range.** A steel machine weakens the radio. Try the place before you decide on it.
- **Magnets.** Two or more swallowed magnets can cause serious injury. Glue them in fully, and keep loose ones away from children, pacemakers and other medical implants.
- **Battery.** Keep the puck off hot surfaces. Do not use a swollen, dented or unprotected cell. If water got inside, unplug the battery, do not charge it, and replace it.
- **Water.** The case resists a splash. It is not watertight.
- **Privacy.** Readings to the home receiver are signed, so they cannot be forged without your key, but they are not encrypted. Anyone in range could learn when you do the laundry. LoRaWAN encrypts them.
- **Radio rules.** The home link uses 865.4 MHz, in India's licence-exempt 865 to 868 MHz band. Other countries have other rules.

## Packaging

![The open box from above, with the washing machine sensor and its parts in their thermocol pockets](docs/images/packaging_open.png)

A snug cardboard box, 175 x 150 x 85 mm inside, with pockets cut from flat thermocol (EPS) sheets. [`packaging`](packaging) has the cutting files, full-size paper patterns and a packing guide, with notes on sending the battery. It is a design: nothing has been cut or drop-tested yet.

## To make this a product

- **Record real machines first:** front loaders, top loaders and semi-automatic ones, with gentle, quick and heavy programs. Set the limits from those recordings.
- **Measure** the battery current, the radio range on a steel machine, and how well the magnets hold during the hardest spin and on thin painted steel.
- **One board with its own certified radio module,** the accelerometer and the charger, in place of the two bought boards on our [circuit board](#circuit-board). That would cut the cost and size, and the accelerometer could then wake the processor by itself.
- **A molded, sealed case** with the magnets enclosed, tested against splashes, warmth, drops and long shaking.
- **Its own secret key for each unit,** in place of the one in `config.h`.
- **Approvals to look at in India:** WPC equipment type approval for the radio, and BIS certification for the lithium cell (IS 16046). Transport tests for lithium cells (UN 38.3) apply too. Other countries have their own, such as CE and FCC. Check the current rules with a test laboratory.

## In this repository

| Folder | What is in it |
|---|---|
| [`firmware/washing_sensor`](firmware/washing_sensor) | The program. `washing_sensor.ino` and `wash_logic.h` are about washing, `vibration.h` and `shake_math.h` measure shaking. `sensor_node.h` and `sensor_link.h` are shared with other sensor products and come from the [receiver's repository](https://github.com/boodskap/lora-receiver) |
| [`lorawan`](lorawan) | Payload formatter for The Things Stack and ChirpStack |
| [`hardware`](hardware) | STL, 3MF and STEP files, the parametric source, and the circuit board in `pcb` |
| [`docs`](docs) | Wiring diagram and pictures |
| [`tests`](tests) | Checks that need no hardware: `tests/run.sh` |
| [`packaging`](packaging) | Cardboard box and thermocol insert: cutting files, paper patterns and the packing guide |

## License

[MIT](LICENSE). The program uses [RadioLib](https://github.com/jgromes/RadioLib), which has the MIT license too.
