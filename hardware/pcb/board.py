"""Washing machine sensor board for the puck. x and y are the case's own (as in hardware/source/tub.part.txt)."""
from boardkit import Board, run
b = Board("washing_sensor", "Washing machine sensor board",
          outline=[(4.2, -18.4), (34.0, -18.4), (34.0, 18.4), (4.2, 18.4)], radius=1.2,
          holes=[(6.8, 15.6, 2.2), (6.8, -15.6, 2.2), (29.5, -6.0, 2.2)],
          notes=["Pins as in washing_sensor.ino: D0, D6 and D7 are free. The accelerometer is inside the XIAO nRF52840 Sense.",
                 "Three M2 x 5 screws press the board onto its posts, so that it shakes with the machine."])
b.core(xiao=(22.2, 9.3), wio=(22.2, -9.3), rot=-90, d0=None, d6=None, d7=None)
b.battery(plug=(7.4, 5.0), fet=(7.4, -4.6), res=(7.4, -8.4), plug_rot=90)
b.radio_caps(c10u=(17.6, -9.3), c100n=(21.8, -9.3), rot10=90, rot100=90)
run(b)
