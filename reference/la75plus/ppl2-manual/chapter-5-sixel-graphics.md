[← 4 Fonts](chapter-4-fonts.md) · [Contents](README.md) · [6 Control Characters →](chapter-6-control-characters.md)

# 5 Sixel Graphics

<a id="page-5-1"></a>

This chapter describes the Sixel Graphics protocol. You use sixels to transmit and print black and white or color bitmap data to create a graphics image.

This chapter covers the following topics:

- Terminology and concepts — [Section 5.1](#s-5-1)

- Converting Sixel Graphics data for transmission — [Section 5.2](#s-5-2)

- Selecting Sixel Graphics mode — [Section 5.3](#s-5-3)

- Protocol structure — [Section 5.4](#s-5-4)

- Character processing in Sixel Graphics mode — [Section 5.5](#s-5-5)

- Graphics and text interactions — [Section 5.6](#s-5-6)

- Programming considerations — [Section 5.7](#s-5-7)

- Sixel control codes — [Section 5.8](#s-5-8)

<a id="s-5-1"></a>
## 5.1 Terminology and Concepts

To print a graphics picture in Digital Sixel Graphics protocol, you send the picture to the device in bitmap form. The bitmap data for the picture, known as the **raster**, is divided into horizontal scan lines, each of which is six bitmap elements high. Before sending the data, you can define the horizontal and vertical spacing between elements. Small spacing provides a fine-grained picture. Larger spacing produces a coarse-grained picture, but requires less time to transmit.

The bitmap elements that you send to the device are known as **pixels**. A pixel is the logical rectangular image area defined by each bit of graphics data that you send. Six pixels arranged vertically on the page and grouped together for transmission are known as a **sixel**. Sixels are in turn arranged into horizontal rows known as **scan lines**.

<a id="page-5-2"></a>

The positions on the page where the device places pixels is known as the **grid**. When you change the grid size using the parameters given in this chapter, you are changing the spacing (horizontally, vertically, or both) between adjacent pixels. The **pixel aspect ratio** is the ratio of the length of the pixel to its width. For example, a square pixel has an aspect ratio of 1 to 1 (or 100 to 100) and a pixel twice as high as wide has an aspect ratio of 2 to 1 (or 200 to 100).

The actual area imaged for each pixel is known as a **pixel-spot**. The shape and size of a pixel-spot is device-dependent and may vary. Pixel-spots are, however, spaced to coincide with the grid size. Therefore, there may be overlap or white space between adjacent pixel-spots. The exact relationship between pixel-spot and grid size varies from device to device and from one set of parameters to the next on the same device.

The smallest unit that can be displayed on a particular device is known as a **dot**. Dots can be round, oval, square, or rectangular, and small or large. A device may use several dots to represent a single pixel as a pixel-spot, and to ensure good coverage of an entire grid position.

The data describing the image, including colors, grid size, pixel aspect ratio, and the encoded raster, is known as the **picture data**. The picture data does not include formatting information, such as position or actual size when printed. Within the picture data are **sixel control codes** that provide additional information beyond the encoded raster, such as line breaking.

Figure 5–1 illustrates the relationship between sixels, pixels, and dots.

<a id="figure-5-1"></a>
**Figure 5–1: Sixel Representation** ([PDF page 5–2](../PPLV2PMB.PDF#page=56))

- Dot

Pixels Defined by Sixel

Pixel

- This example has

- 12 dots per pixel.

  MLO-003978

In the Sixel Graphics protocol the software sets the context and attributes for the pixels and then prints the sixels consecutively on adjacent grid positions.

<a id="page-5-3"></a>

The **graphics left margin** marks the left edge of the picture. The **graphics active position** keeps track of the current grid position.

Sixel Graphics mode is selected using the device control string shown in Figure 5–2.

Upon entering Sixel Graphics mode, the device sets the graphics active position and graphics left margin as described in [Section 5.6.1](#s-5-6-1).

After each sixel is printed, the graphics active position advances to the next horizontal grid position.

A Graphics Carriage Return ([DECGCR](#cmd-decgcr)) control code or a Graphics Next Line ([DECGNL](#cmd-decgnl)) control code moves the graphics active position to the graphics left margin. In addition, a Graphics Next Line (DECGNL) control code moves the graphics active position down to the next scan line (six vertical grid positions below the current active position). See these control codes in [Section 5.8](#s-5-8) for further information.

The String Terminator (ST) control character causes the device to exit Sixel Graphics mode and return to text mode. Other control characters may cause an abnormal termination of Sixel Graphics mode. See Table 2–2 for more information.

<a id="s-5-2"></a>
## 5.2 Converting Sixel Data

Sixels are coded as 7-bit or 8-bit bytes. Each byte is represented in this document as an ASCII character code. When Sixel Graphics mode is selected, the device interprets the bytes as sixel data. The device processes printable sixel data as bits of information. A bit value of 1 means print the pixel. A bit value of 0 means do not print the pixel (leave a space).

To create a byte of printable sixel data, first determine the sixel you want to print, as described in [Section 5.5.1](#s-5-5-1). Then add 3F hexadecimal to form a coded character between 3F and 7E hexadecimal.

<a id="s-5-3"></a>
## 5.3 Selecting Sixel Graphics Mode

The device control string envelope defined by DEC PPL2 contains the graphics introducer and all graphics data. This envelope is initiated using the Device Control String introducer (DCS) control character and is terminated with the String Terminator (ST) control character. The following components make up the Device Control String for the sixel protocol:

- String introducer

<a id="page-5-4"></a>

- Picture data

- String terminator

Figure 5–2 shows the control string format.

<a id="figure-5-2"></a>
**Figure 5–2: Sixel Graphics Device Control String (DCS) Envelope** ([PDF page 5–4](../PPLV2PMB.PDF#page=58))

DCS Ps1 ; Ps2 ; Pn3 q <sixel data> ST

Protocol Picture Selector Data

String String

Introducer Terminator

MLO-003979

<a id="s-5-4"></a>
## 5.4 Protocol Structure

The structure of the Sixel Graphics protocol supports a layered system approach, whereby several independent processes define or interpret portions of the total data. Thus the size of an image can be described independently of the actual image definition.

The primary data and command fields include:

- **Picture data** — This is the body of the protocol. Software that creates or edits the graphic picture uses the picture data part of the protocol, either with no formatting information or with default formatting information, to describe the graphics image.

- **Formatting information** — The protocol selector provides formatting information only. Page-composition software adds the formatting information to the picture data to define the size of the picture.

<a id="s-5-4-1"></a>
### 5.4.1 Protocol Selector — Formatting Information

The page composition software includes formatting information in the sixel protocol selector. The format of the protocol selector is:

<a id="page-5-5"></a>

```
Ps1 ;  Ps2   ;    Pn3 q
*** 3/11 *** 3/11 *** 7/1
```

**5.4.1.1 Ps1**

Ps1 is a macro parameter that selects the horizontal grid size and pixel aspect ratio. These implicitly define the vertical grid size.

Table 5–1 lists the Ps1 parameter macro values. These values are compatibile with devices that use a native grid size of 1/660 inch. Some devices may use slight variations of these grid sizes to provide high-quality approximations. See the Programming Supplement for the table that relates directly to a particular device.

<a id="table-5-1"></a>
**Table 5–1: Macro Parameter Selections** ([PDF page 5–5](../PPLV2PMB.PDF#page=59))

<a id="page-5-6"></a>

|  | Ps1 | True Horiz. Grid Size (1/660 in.) | Approx. Horiz. Grid Size (Centipoints) | Aspect Ratio | True Vert. Grid Size (Centipoints) |
|---|---|---|---|---|---|
|  | 0<br>(default)<br>1<br>2<br>3<br>4<br>5<br>6<br>7<br>8<br>9<br>> 9 | 5 5 2 3 4 5 6 7 8 9 5 | 50<br>50<br>22<br>33<br>40<br>54<br>66<br>77<br>89<br>100 50 | 200:100 200:100 450:100 300:100 250:100 183:100 150:100 130:100 112:100 100:100 200:100 | 100 100 100 100 100 100 100 100 100 100 100 |
| **5.4.1.2 Ps2** | Ps2 selects a background color. The device ignores this parameter. Software can include Ps2 for compatibility with video devices. |  |  |  |  |
| **5.4.1.3 Pn3** | Pn3 selects the horizontal grid size explicitly, in decipoints (1/720 inch). Any value other than 0 overrides the Ps1 value for horizontal grid size. The maximum horizontal grid size is 99 decipoints. |  |  |  |  |
| Together, the Pn3 value and the pixel aspect ratio define the vertical grid size. |  |  |  |  |  |
| The vertical grid size equals the horizontal grid size times the pixel aspect |  |  |  |  |  |
| ratio. The pixel aspect ratio may be defined by Ps1 (Section 5.4.1.1) or the Set |  |  |  |  |  |
| Raster Attributes sixel control code (see Table 5–3). The maximum value for |  |  |  |  |  |
| the vertical grid size is 99,000 decipoints. |  |  |  |  |  |
| These are the device-independent maximum values. Level 2 devices have a |  |  |  |  |  |
| more limited range. See the Programming Supplement for Sixel Graphics |  |  |  |  |  |
| mode fallbacks. |  |  |  |  |  |

<a id="s-5-4-1-4"></a>
#### 5.4.1.4 q — Sixel Graphics Protocol Selector Final

The character *q* identifies this protocol selector as the Sixel Graphics envelope and places the device in Sixel Graphics mode.

<a id="s-5-4-2"></a>
### 5.4.2 Picture Data

**Picture data** includes sixel printable characters and sixel control codes. These are processed as defined in [Section 5.5](#s-5-5).

<a id="s-5-4-3"></a>
### 5.4.3 String Terminator

The String Terminator (ST) control character is used to exit Sixel Graphics mode and return to text mode.

<a id="s-5-5"></a>
## 5.5 Character Processing in Sixel Graphics Mode

Sixel printable characters and sixel control codes, including the aspect ratio, form the picture data. Sixel printable characters comprise the encoded graphics image raster. Sixel control codes further define how the device images the raster.

<a id="s-5-5-1"></a>
### 5.5.1 Sixel Printable Characters

Characters in the range 3/15–7/14 are interpreted as sixel printable characters. The device subtracts the offset (3F hexadecimal) from the received code, assigning each of the remaining low-order six bits to a grid position. The six pixels are arranged vertically, as follows:

Top pixel Bit 0 (LSB)

Bit 1 Bit 2 Bit 3 Bit 4

Bottom pixel Bit 5 (MSB)

<a id="page-5-7"></a>

For example, if the device receives the character code 43 hexadecimal (01000011 binary), it subtracts the offset value (3F hexadecimal) from the code value. The resulting value of 4 maps into the scan line, as follows:

```
     MSB               LSB
      5   4  3   2  1   0
    +---+---+---+---+---+---+
4  = | 0 | 0 | 0 | 1 | 0 | 0 |
    +---+---+---+---+---+---+
    Sixel:    o (top --- LSB)
              o
              x
              o
              o
              o (bottom --- MSB)
```

The letter ''x'' indicates a printed pixel-spot, and the letter ''o'' indicates an unprinted pixel-spot.

Table 5–2 shows the printable dot patterns for a select group of representative character codes.

<a id="table-5-2"></a>
**Table 5–2: Printable Dot Patterns for Sixel Graphics Mode** ([PDF page 5–7](../PPLV2PMB.PDF#page=61))

<a id="page-5-8"></a>

| Character | Hexadecimal Value | Dot Pattern | Action |
|---|---|---|---|
| ? | 3F | o o o o o o | Advance by a sixel space |
| @ | 40 | x o o o o o | Print only top pixel |

**Table 5–2 (Cont.): Printable Dot Patterns for Sixel Graphics Mode** ([PDF page 5–8](../PPLV2PMB.PDF#page=62))

| Character | Hexadecimal Value | Dot Pattern | Action |
|---|---|---|---|
| A | 41 | o x o o o o | Print second-from-top pixel |
| y | 79 | o x o x x x | Print second-from-top pixel and bottom three pixels |
| ~ | 7E | x x x x x x | Print one full column |
| See also [Section 2.5.4](chapter-2-character-processing.md#s-2-5-4) for error handling. |  |  |  |

<a id="s-5-5-2"></a>
### 5.5.2 Sixel Graphics Control Codes

Sixel control codes provide further definition of the encoded graphics image raster, beyond that provided by the protocol selector, as well as line breaks and color information.

Table 5–3 summarizes sixel control codes and functions. Specific sixel control codes (commands) consist of a code in the range 2/1–3/14 (except parameter characters 3/0–3/9 and the parameter separator 3/11), followed by zero or more parameters. Sixel commands are terminated by any non-parameter character.

<a id="page-5-9"></a>

<a id="table-5-3"></a>
**Table 5–3: Sixel Graphics Control Codes** ([PDF page 5–9](../PPLV2PMB.PDF#page=63))

| Name | Abbreviation | Code | Function |
|---|---|---|---|
| Set Raster | [DECGRA](#cmd-decgra) | " | Sets raster attributes. |
| Attributes |  | 2/2 |  |
| Graphics | [DECGRI](#cmd-decgri) | ! | Begins repeat sequence. |
| Repeat |  | 2/1 |  |
| Introducer |  |  |  |
| Graphics | [DECGCR](#cmd-decgcr) | $ | Returns active position to |
| Carriage |  | 2/4 | graphics left margin. |
| Return |  |  |  |
| Graphics | [DECGNL](#cmd-decgnl) | – | Returns active position to graphics left |
| Next Line |  | 2/13 | margin and increments to next graphics line. |
| Graphics | [DECGCI](#cmd-decgci) | # | Specifies color. Monochrome devices |
| Color |  | 2/3 | ignore [DECGCI](#cmd-decgci). All sixel data is printed |
| Introducer |  |  | in black. |
| Parameter |  | 0–9 | Parameters. |
| Characters |  | 3/0–3/9 |  |
| Parameter |  | ; | Separates parameters. |
| Separator |  | 3/11 |  |
| Other codes in the range 2/1–3/14 are reserved for future use. |  |  |  |

<a id="s-5-5-3"></a>
### 5.5.3 Parameters

Sixel Graphics control codes are sometimes followed by one or more numeric parameters. Each parameter value is encoded as a decimal number using the characters in the range 0–9 (3/0–3/9). A numeric value is terminated by any non-digit value.

<a id="s-5-5-4"></a>
### 5.5.4 Parameter Separator

The parameter separator (;) is used to separate a series of numeric parameters. If a number does not precede the separator, a value of zero is assumed. If a number does not follow the separator, a value of zero is assumed.

<a id="s-5-5-5"></a>
### 5.5.5 Exiting Sixel Graphics Mode

To exit Sixel Graphics mode, use the String Terminator (ST) control character.

<a id="page-5-10"></a>

<a id="s-5-6"></a>
## 5.6 Sixel Graphics and Text Interactions

Interactions between the Sixel Graphics protocol and text mode occur in the area of the active position and margins.

<a id="s-5-6-1"></a>
### 5.6.1 State upon Entering Sixel Graphics Mode

Upon entering Sixel Graphics mode, the device sets the graphics horizontal active position to the text active horizontal position. The device sets the graphics vertical position so that the top dot of the first sixel falls 700 centipoints above the baseline of adjacent text. The device also sets the graphics left margin to the text active horizontal position.

<a id="s-5-6-2"></a>
### 5.6.2 Interaction with Text Margins

There is no horizontal autowrap in Sixel Graphics mode. Sixels that extend beyond the right margin are ignored. The Graphics Carriage Return ([DECGCR](#cmd-decgcr)) sixel control code brings the horizontal position back to the graphics left margin, not the text left margin.

If the bottom pixel would fall below the bottom margin, the device performs a Form Feed before printing the sixel ([Section 3.3.3](chapter-3-page-coordinate-system.md#s-3-3-3)).

<a id="s-5-6-3"></a>
### 5.6.3 State After Exiting Sixel Graphics Mode

After exiting Sixel Graphics mode, the device returns to text mode with the following conditions:

- The text active horizontal position is the same as just before entering Sixel Graphics mode.

- The text active vertical position is the same as the graphics active vertical position. As a result, the baseline of subsequent text is contiguous with a point 700 centipoints below the top pixel of the last sixel line.

In addition, the first text mode vertical motion command (LF, VT, and so on) causes the device to advance to the next text mode line (get back on grid) before executing the vertical motion command.

- All text attributes, font selections, pitches, margins, and so on are restored to the state that existed before the device entered Sixel Graphics mode.

<a id="s-5-7"></a>
## 5.7 Graphics Programming Considerations

Because different devices have different native resolutions (dot sizes), be sure to take issues of compatibility and quality into account when determining the parameters of the protocol selector and the Set Raster Attributes ([DECGRA](#cmd-decgra))

<a id="page-5-11"></a>

<a id="s-5-7-1"></a>
### 5.7.1 Parameter Usage and Interactions

This section uses a generic Sixel Graphics envelope to explain the relationships and interactions between parameters, as follows:

`DCS Ps1 ; Ps2 ; Pn3 q " Pn4 ; Pn5 ; Pn6 ; Pn7 picture_data ST`

**Ps1** A selective parameter that specifies horizontal grid size and aspect ratio. Ps1 is the only parameter recognized by older impact printers.

**Ps2** A selective parameter for background color. Digital printers ignore Ps2. However, software can include Ps2 for compatibility with video terminals.

**Pn3** A numeric parameter that specifies the horizontal grid size in centipoints. Pn3 overrides the horizontal grid size in Ps1. It does not override the aspect ratio.

**Pn4 and Pn5** Numeric parameters that together specify the aspect ratio. For example, 100;250 gives a 1:2.5 aspect ratio. These parameters override the aspect ratio defined by Ps1. To ensure maximum device-independence of the graphics image, specify the aspect ratio with Pn4 and Pn5 as well as Ps1 .

**Pn6 and Pn7** Numeric parameters that together specify the extent (size) of the picture in pixels. The device ignores Pn6 and Pn7. However, page composition software can include these parameters for compatibility with video terminals.

<a id="s-5-7-2"></a>
### 5.7.2 Compatibility

Problems of device compatibility may occur if application programs use an incompatible graphics string for the grid size calculation. This is most likely when software is designed to be used without modification on level 3 devices as well as level 2 devices. See the *Digital ANSI-Compliant Printing Protocol— Level 3 Programming Reference Manual* for suggestions for mixed-level programming.

Level 2 devices do vary in their native resolutions. The fallbacks listed in this chapter allow the devices to maintain a relatively high degree of compatibility. Older level 2 devices, however (for example, the LA100), ignore Ps2–Pn7. When compatibility with older devices is desired, use Ps1 only, or use Ps1 along with equivalent values for Ps2–Pn7.

<a id="page-5-12"></a>

<a id="s-5-7-3"></a>
### 5.7.3 Quality

Follow these suggestions to ensure highest graphics quality.

- Ensure that the grid size is an integral number of dots. This helps eliminate beat frequencies or undesirable secondary patterns. Such patterns are especially noticeable in grey scale or cross-hatching.

- Use lines at least two dots in thickness. Dots on some devices are irregular in shape. Depending on the orientation of the line, this can result in lines that vary in width. Increasing the thickness of the lines lessens this visual effect.

<a id="s-5-7-4"></a>
### 5.7.4 Compatibility or Quality

There are tradeoffs in choosing between compatibility and quality. Choosing compatibility can force the device to emulate a grid size that is not a multiple of its native dot size, causing problems with print quality. This does, however, allow one figure to have a similar size and shape when printed on two very different devices.

Choosing quality implies either of the following:

- The page composition software calls the creating software with different parameters for different devices to get both the correct size and quality.

- The page composition software adjusts the size of the image to find a match between the natural grid of the printer, the pixel aspect ratio, and the desired size.

The page composition software controls the Sixel Graphics introducer (DCS through *q*). The creating software controls the picture data (the pixel aspect ratio, extent, and the actual sixels).

<a id="s-5-8"></a>
## 5.8 Sixel Control Codes

This section describes each sixel control code in detail, organized as follows:

Format Description Error Handling

<a id="page-5-13"></a>

<a id="cmd-decgci"></a>
## DECGCI ( # ) — Graphics Color Introducer

Assigns a color to a color number or selects a predefined color number.

### Format

```
#   Pc  ;    Pu   ;   Px   ;   Py  ;    Pz
2/3 *** 3/11 ***  3/11 *** 3/11 *** 3/11 ***
```

### Description

[DECGCI](#cmd-decgci) parameters are as follows:

| Parameter | Description |
|---|---|
| Pc | Color number parameter |
| Pu | Universal coordinate system selector |
| Px | System color coordinate |
| Py | System color coordinate |
| Pz | System color coordinate |

Pc indicates the color number (from 0–255) to be used for subsequent sixel data. Pu, Px, Py, and Pz indicate a specific color to be assigned to Pc. Up to 256 different color numbers can be assigned to different colors to make up a color map. Once the assignment has been made, Pc can be specified alone to select a color for printing.

**Note**

Color numbers remain assigned even after leaving and reentering Sixel Graphics mode. At power-up, Soft Terminal Reset ([DECSTR](chapter-7-command-dictionary.md#cmd-decstr)), Select Conformance Level ([DECSCL](chapter-7-command-dictionary.md#cmd-decscl)), and Reset to Initial State ([RIS](chapter-7-command-dictionary.md#cmd-ris)), the device assigns all color numbers to black.

Upon entering Sixel Graphics mode, the device selects color 0.

Monochrome devices ignore [DECGCI](#cmd-decgci). Any subsequent sixel data is printed in black.

<a id="page-5-14"></a>

Some devices support 64 colors. Others support only 8 colors. Both color systems are given in Table 5–4 and Table 5–5. To support 64 colors, the selected grid size must provide 4 dots per sixel. Otherwise the device chooses from an 8-color palette.

Pu names the universal color coordinate system as follows:

| Value | Coordinate System |
|---|---|
| 1 | HLS (hue/lightness/saturation) |
| 2 | RGB (red/green/blue) |
| Other | Ignore sequence |

Px ; Py ; Pz together select the color coordinates in the specified system, as follows:

|  | Meaning, Range if HLS Selected | Meaning, Range if RGB Selected |
|---|---|---|
| Px | Hue angle, 0–360 | Red, 0–100 |
| Py | Lightness, 0–100 | Green, 0–100 |
| Pz | Saturation, 0–100 | Blue, 0–100 |

### HLS Color Map

Table 5–4 defines the HLS color map.

<a id="table-5-4"></a>
**Table 5–4: HLS Color Map** ([PDF page 5–14](../PPLV2PMB.PDF#page=68))

<a id="page-5-15"></a>

| HLS Range | 8-Color Map Designation For Saturation 0 and Hue 0–359 | 64-Color Map Designation |
|---|---|---|
| L = 0–24 | Black | Black |
| L = 25–49 | Black | Dim grey |
| L = 50–74 | White | Bright grey |
| L = 75–100 | White | White |

**Table 5–4 (Cont.): HLS Color Map** ([PDF page 5–15](../PPLV2PMB.PDF#page=69))

<a id="page-5-16"></a>

| HLS Range | 8-Color Map Designation For Saturation 1–100 and Hue 0–359 | 64-Color Map Designation |
|---|---|---|
| L = 0–14 | Black | Black |
| L = 86–100 | White<br>**For Lightness 15–28 and Saturation 1–100** | White |
| H = 330–29 | Blue | Medium blue |
| H = 30–89 | Blue | Violet |
| H = 90–149 | Red | Indian red |
| H = 150–209 | Green | Dark olive green |
| H = 210–269 | Green | Dark green |
| H = 270–329 | Cyan<br>**For Lightness 29–42 and Saturation 1–49** | Dark slate grey |
| H = 300–59 | Blue | Cornflower blue |
| H = 60–179 | Magenta | Salmon |
| H = 180–299 | Green<br>**For Lightness 29–42 and Saturation 50–100** | Medium sea green |
| H = 340–19 | Cyan | Navy blue |
| H = 20–59 | Blue | Dark slate blue |
| H = 60–99 | Magenta | Maroon |
| H = 100–139 | Red | Firebrick |
| H = 140–179 | Yellow | Sienna |
| H = 180–219 | Green | Medium forest green |
| H = 220–259 | Green | Forest green |
| H = 260–299 | Green | Sea green |
| H = 300–339 | Cyan | Steel blue |

**Table 5–4 (Cont.): HLS Color Map** ([PDF page 5–16](../PPLV2PMB.PDF#page=70))

<a id="page-5-17"></a>

| HLS Range | 8-Color Map Designation For Lightness 43–57 and Saturation 1–33 | 64-Color Map Designation |
|---|---|---|
| H = 360–119 | Blue | Violet blue |
| H = 120–239 | Yellow | Khaki |
| H = 240–359 | Cyan<br>**For Lightness 43–57 and Saturation 34–66** | Cadet blue |
| H = 340–19 | Cyan | Medium blue |
| H = 20–59 | Blue | Dark orchid |
| H = 60–99 | Magenta | Violet red |
| H = 100–139 | Red | Orange |
| H = 140–179 | Yellow | Gold |
| H = 180–219 | Green | Yellow green |
| H = 220–259 | Green | Lime green |
| H = 260–299 | Cyan | Medium aquamarine |
| H = 300–339 | Cyan | Sky blue |

**Table 5–4 (Cont.): HLS Color Map** ([PDF page 5–17](../PPLV2PMB.PDF#page=71))

<a id="page-5-18"></a>

| HLS Range | 8-Color Map Designation For Lightness 43–57 and Saturation 67–100 | 64-Color Map Designation |
|---|---|---|
| H = 345–14 | Blue | Blue |
| H = 15–44 | Blue | Medium slate blue |
| H = 45–74 | Magenta | Magenta |
| H = 75–104 | Magenta | Orange red |
| H = 105–134 | Red | Red |
| H = 135–164 | Red | Coral |
| H = 165–194 | Yellow | Yellow |
| H = 195–225 | Green | Medium spring green |
| H = 225–254 | Green | Green |
| H = 255–284 | Green | Spring green |
| H = 285–314 | Cyan | Cyan |
| H = 315–344 | Cyan<br>**For Lightness 58–71 and Saturation 1–49** | Slate blue |
| H = 300–59 | Cyan | Light steel blue |
| H = 60–179 | Magenta | Pink |
| H = 180–299 | Green | Pale green |

**Table 5–4 (Cont.): HLS Color Map** ([PDF page 5–18](../PPLV2PMB.PDF#page=72))

| HLS Range | 8-Color Map Designation For Lightness 58–71 and Saturation 50–100 | 64-Color Map Designation |
|---|---|---|
| H = 360–39 | Blue | Medium orchid |
| H = 40–79 | Magenta | Orchid |
| H = 80–119 | Magenta | Medium violet red |
| H = 120–159 | Yellow | Tan |
| H = 160–199 | Yellow | Goldenrod |
| H = 200–239 | Green | Green yellow |
| H = 240–279 | Cyan | Aquamarine |
| H = 280–319 | Cyan | Medium turquoise |
| H = 320–359 | Cyan<br>**For Lightness 72–85 and Saturation 1–49** | Dark turquoise |
| H = 360–119 | Magenta | Thistle |
| H = 120–239 | Yellow | Wheat |
| H = 240–359 | Cyan<br>**For Lightness 72–85 and Saturation 50–100** | Light blue |
| H = 360–119 | Magenta | Plum |
| H = 120–239 | Yellow | Medium goldenrod |
| H = 240–359 | Cyan | Turquoise |

### RGB Color Map

RGB parameters range from 0–100.

Table 5–5 shows the colors available for 8-color and 64-color devices. To transform the offset found in Table 5–5 into its RGB components, apply the following algorithm to the offset:

`C = Offset` `B1 = C mod 4` `G1 = (C - B1) mod 16` `R1 = (C - B1 - G1) mod 64`

<a id="page-5-19"></a>

`B = 25*B1` `G = 25*G1/4` `R = 25*R1/16`

Example:

C = Color 41 — Khaki

B1 = 41 mod 4 = 1 G1 = 40 mod 16 = 8 R1 = 32 mod 64 = 32

B = 25 * 1 = 25 G = 25 * 8/4 = 50 R = 25 * 32/16 = 50

*x* **mod** *y* is the remainder when *x* is divided by *y*.

**Note**

If you are writing an 8-color application, use the offsets for red, green, blue, yellow, magenta, and cyan from the 64-color table. Then, if your application is used on a 64-color device, the colors will still be as expected.

<a id="table-5-5"></a>
**Table 5–5: RGB Color Map** ([PDF page 5–19](../PPLV2PMB.PDF#page=73))

<a id="page-5-20"></a>

| Offset | 8-Color Device | 64-Color Device | Offset | 8-Color Device | 64-Color Device |
|---|---|---|---|---|---|
| 00 | Black | Black | 01 | Blue | Medium blue 1 |
| 02 | Cyan | Navy blue | 03 | Blue | Blue |
| 04 | Green | Dark green | 05 | Cyan | Dark slate grey |
| 06 | Cyan | Steel blue | 07 | Cyan | Slate blue |
| 08 | Green | Forest green | 09 | Green | Sea green |
| 10 | Cyan | Cyan | 11 | Cyan | Sky blue |
| 12 | Green | Green | 13 | Green | Spring green |

**Table 5–5 (Cont.): RGB Color Map** ([PDF page 5–20](../PPLV2PMB.PDF#page=74))

<a id="page-5-21"></a>

| Offset | 8-Color Device | 64-Color Device | Offset | 8-Color Device | 64-Color Device |
|---|---|---|---|---|---|
| 14 | Cyan | Medium aquama- rine | 15 | Cyan | Medium turquoise |
| 16 | Red | Indian red | 17 | Blue | Violet |
| 18 | Blue | Dark slate blue | 19 | Blue | Medium slate blue |
| 20 | Green | Dark olive green | 21 | Black | Dim grey |
| 22 | Blue | Cornflower blue | 23 | Cyan | Medium blue 2 |
| 24 | Green | Medium forest green | 25 | Green | Medium sea green |
| 26 | Cyan | Cadet blue | 27 | Cyan | Dark turquoise |
| 28 | Green | Medium spring green | 29 | Green | Lime green |
| 30 | Cyan | Aquamarine | 31 | Cyan | Turquoise |
| 32 | Red | Firebrick | 33 | Magenta | Maroon |
| 34 | Magenta | Magenta | 35 | Blue | Dark orchid |
| 36 | Yellow | Sienna | 37 | Magenta | Salmon |
| 38 | Blue | Violet blue | 39 | Blue | Medium orchid |
| 40 | Yellow | Yellow | 41 | Yellow | Khaki |
| 42 | White | Bright grey | 43 | Cyan | Light steel blue |
| 44 | Green | Yellow green | 45 | Green | Green yellow |
| 46 | Green | Pale green | 47 | Cyan | Light blue |
| 48 | Red | Red | 49 | Magenta | Orange red |
| 50 | Magenta | Violet red | 51 | Magenta | Orchid |
| 52 | Red | Coral | 53 | Red | Orange |
| 54 | Magenta | Medium violet red | 55 | Magenta | Plum |
| 56 | Yellow | Gold | 57 | Yellow | Tan |

**Table 5–5 (Cont.): RGB Color Map** ([PDF page 5–21](../PPLV2PMB.PDF#page=75))

| Offset | 8-Color Device | 64-Color Device | Offset | 8-Color Device | 64-Color Device |
|---|---|---|---|---|---|
| 58 | Magenta | Pink | 59 | Magenta | Thistle |
| 60 | Yellow | Goldenrod | 61 | Yellow | Medium goldenrod |
| 62 | Yellow | Wheat | 63 | White | White |

### Error Handling

If HLS is selected, and hue, lightness, or saturation is omitted, a value of 0 is assumed. If lightness or saturation is greater than 100, the sequence is ignored. If hue is greater than 360, the sequence is ignored.

If RGB is selected, and red, green, or blue is omitted, a value of 0 is assumed. If red, green, or blue is greater than 100, the sequence is ignored.

<a id="page-5-22"></a>

<a id="cmd-decgcr"></a>
## DECGCR ( $ ) — Graphics Carriage Return

Moves the graphics active horizontal position to the graphics left margin.

### Format

`$` `2/4`

### Description

DECGCR terminates a scan line. In order to optimize for throughput, the device may not print the scan line immediately. Depending on the current vertical grid size, the device may store multiple sixel lines before printing actually occurs.

Carriage Return/New Line Mode ([DECCRNLM](chapter-7-command-dictionary.md#cmd-deccrnlm)) has no effect on DECGCR.

<a id="page-5-23"></a>

<a id="cmd-decgnl"></a>
## DECGNL ( - ) — Graphics Next Line

Moves the graphics active position to the graphics left margin and down one line of sixels (six actual grid units).

### Format

`-` `2/13`

### Description

In order to optimize for throughput, the printer may not perform the physical vertical advance immediately. Depending on the current vertical grid size, the device may store multiple sixel lines before printing actually occurs.

See [Section 3.3](chapter-3-page-coordinate-system.md#s-3-3) for the interaction with the page coordinate system bounds.

<a id="page-5-24"></a>

<a id="cmd-decgra"></a>
## DECGRA ( " ) — Set Raster Attributes

Defines the pixel aspect ratio, overriding Ps1 of the protocol selector. DECGRA also defines the extent (size) of the raster. DEC PPL2 devices ignore the extent parameters.

### Format

```
" Pn1 ;   Pn2 ;     Pn3 ;    Pn4
2/2 *** 3/11 *** 3/11 *** 3/11 ***
```

### Description

This command must precede all other picture data information. Otherwise, this command is ignored.

| Parameter | Description |
|---|---|
| Pn1 | Pixel aspect ratio numerator |
| Pn2 | Pixel aspect ratio denominator |
| Pn3 | Horizontal extent |
| Pn4 | Vertical extent |

Pn1 describes the vertical size of a pixel in an arbitrary distance unit. Pn2 describes the horizontal size of a pixel in the same distance unit. For example, to define a pixel to be half as wide as it is tall, send 200 for Pn1 and 100 for Pn2.

The pixel aspect ratio times the horizontal grid size (From Ps1 or Ps3 of the protocol selector) yields the vertical grid size.

Pn3 and Pn4 define the horizontal and vertical extent, respectively, in pixels. Level 2 printers ignore these parameters. Page composition software can include these parameters for compatibility with video terminals.

### Error Handling

If Pn1 or Pn2 is greater than 32K, the value 32K is used. If Pn1 or Pn2 is 0 or omitted, the device sets it to 1.

The maximum aspect ratio supported is 1:10 or 10:1 (after reducing the ratio to the lowest possible format).

<a id="page-5-25"></a>

These maximum values may be further limited in some devices by the fallbacks table in the Programming Supplement.

Any additional parameters received are ignored.

If the Set Raster Attributes sequence is received after a sixel printable character, or another sixel control code is received, the command is ignored.

<a id="page-5-26"></a>

<a id="cmd-decgri"></a>
## DECGRI ( ! ) — Graphics Repeat Introducer

Repeats the sixel that follows the repeat introducer a specified number of times.

### Format

```
! Pn
2/1 ***
```

### Description

The device repeats the sixel that follows the repeat introducer Pn times.

The following examples illustrate repeat sequences:

- `! 1 0 ?` — repeats 10 graphics spaces

- `! 6 @` — repeats 6 patterns of top dot

### Error Handling

If the repeat count is zero or is omitted, it is treated as a repeat count of one. Values that exceed the maximum value are treated as the maximum value.

See the ''Sixel Graphics'' Column of Table 2–2 for processing of codes 0/0–2 /0 received within a DECGRI sequence. ''Ignore'' indicates that the code is ignored and the repeat sequence is processed as though the code was not received.

If a graphics control code is received within a DECGRI sequence, the repeat sequence is ignored. This includes control codes in the range 2/1–2/15, 3/10, and 3/12–3/14.

If multiple parameters are received (separated by 3/11), the device uses the first parameter and ignores the rest.

<a id="page-6-1"></a>

---

[← 4 Fonts](chapter-4-fonts.md) · [Contents](README.md) · [6 Control Characters →](chapter-6-control-characters.md)
