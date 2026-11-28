[← 2 Character Processing](chapter-2-character-processing.md) · [Contents](README.md) · [4 Fonts →](chapter-4-fonts.md)

# 3 Page Coordinate System

<a id="page-3-1"></a>

This chapter covers the following topics:

- Coordinate system models, [Section 3.1](#s-3-1)

- Active position, positioning controls, and advance increments, [Section 3.2](#s-3-2)

- Coordinate system bounds, [Section 3.3](#s-3-3)

- Mapping the logical page onto the physical sheet , [Section 3.4](#s-3-4)

- Partial line motion (PLU and PLD), [Section 3.5](#s-3-5)

- Positioning controls and partial line motion, [Section 3.6](#s-3-6)

- Tabs, [Section 3.7](#s-3-7)

- Conditional Form Feed, [Section 3.8](#s-3-8)

- Conditional Sheet Feed, [Section 3.9](#s-3-9)

The **page coordinate system** is a rectangular array of addressable positions specified by a positive X-coordinate and a positive Y-coordinate. The positive X direction is to the right, the positive Y direction is down.

The page coordinate system defines the **logical page**. The **physical sheet** (that is, the sheet of paper) is described by the actual paper size and orientation. These factors also determine certain aspects of the logical page. See [Section 3.4](#s-3-4) for more details.

<a id="s-3-1"></a>
## 3.1 Coordinate System Models

There are two coordinate system models: The **character cell model** and the **point model**.

- In the character cell model, a position covers an entire character. Therefore, the whole character is the smallest addressable unit.

- In the point model, a position is a dimensionless location, and the unit of

<a id="page-3-2"></a>

<a id="s-3-1-1"></a>
### 3.1.1 Character Cell Model

The character cell model specifies the coordinates of a character cell position as the line and character number, starting with character 1 of line 1. This is a simple model used for monospaced presentation. The character cell model is not used for proportionally spaced characters.

The monospaced character cells of the character cell model are placed on a **grid**, which is defined by the current character and line spacing. Changes in character or line spacing result in changes in the currently selected grid size. Whenever the grid size changes, the device adjusts the coordinates of certain key reference points (such as margins or active position) so that they always fall on even grid boundaries.

The **character box** is the size of the character as stored in the font. In level 2 printers, the software can vary the width of the character box (by changing the width of the current character spacing, which in turn scales the character size), but it cannot vary the height of the character box.

The **character cell** is the distance from one character to another. The host software can vary this distance by changing the height of the current line spacing and the width of the current character spacing.

In level 2 printers, the width of the character cell is always the same as the width of the character box, but the host software can set the height of the character cell larger than, equal to, or smaller than the height of the character box of a font being used.

<a id="s-3-1-2"></a>
### 3.1.2 Point Model

In the point model, the coordinates of a position are specified in units of decipoints (exactly 1/720 in.), centipoints (exactly 1/7200 in.), or device-dependent pixels (the smallest addressable dot on the device).

<a id="s-3-1-3"></a>
### 3.1.3 Conformance to Models

Level 2 devices support only the character cell model. Point addressing is not supported.

<a id="s-3-1-4"></a>
### 3.1.4 Origin and Extent

The page coordinate system origin is at (1,1), not (0,0). All values in the coordinate system are referenced to the origin.

The exact placement of the origin with respect to the physical sheet depends on the imaging capabilities of the printer. For example, the device may place the first line of text lower on single sheets than on fanfold paper. In some devices

<a id="page-3-3"></a>

the Horizontal Page Width Alignment ([DECHPWA](chapter-7-command-dictionary.md#cmd-dechpwa)) command. This allows the user to vary the position of the paper horizontally within the paper-handling mechanism.

<a id="s-3-2"></a>
## 3.2 Positioning and Movement

The **active horizontal position** and the **active vertical position** together represent the position on the logical page where the next character is printed. After each character is printed, the active position is updated. In addition, there are several control functions that can change the active position. The control functions are listed in Table 3–1.

<a id="s-3-2-1"></a>
### 3.2.1 Advance Increments

After each character is printed, the active horizontal position is updated according to the current **Horizontal Advance Increment** (HAI). After each line is printed, the active vertical position is updated according to the current **Vertical Advance Increment** (VAI). The values of HAI and VAI can be changed by control functions. In level 2 devices, HAI and VAI are always of fixed width, that is, they do not automatically change based upon the character being printed or the font in use.

**3.2.1.1 HAI**

Fixed horizontal motion does not vary from character to character or font to font. The HAI is explicitly defined by Set Horizontal Pitch ([DECSHORP](chapter-7-command-dictionary.md#cmd-decshorp)).

When an HAI is in use that has a different width from the stored character box of the currently selected font, the device modifies the width of the character box to obtain the desired pitch.

**3.2.1.2 VAI**

Fixed vertical motion does not vary from font to font. The VAI is explicitly defined by Set Vertical Pitch ([DECVERP](chapter-7-command-dictionary.md#cmd-decverp)). When a VAI is in use that is shorter than the character box, the device overlaps the character boxes. When a VAI is in use that is taller than the character box, the device adds more white space between lines.

<a id="s-3-2-2"></a>
### 3.2.2 Positioning Control Functions

The control functions that change the active position are listed in Table 3–1.

In general, **Absolute** positioning requires no knowledge of the active position to correctly specify a new position. **Relative** positioning requires knowledge of the active position to execute correctly.

<a id="page-3-4"></a>

<a id="table-3-1"></a>
**Table 3–1: Positioning Controls and Commands** ([PDF page 3–4](../PPLV2PMB.PDF#page=40))

| Control Function | Type | Motion |
|---|---|---|
| Autowrap | Relative | Vertical, Horizontal |
| Backspace (BS) | Relative | Horizontal |
| Carriage Return (CR) | Absolute | Vertical<sup>1</sup>, Horizontal |
| Graphics Carriage Return | Absolute | Horizontal |
| ([DECGCR](chapter-5-sixel-graphics.md#cmd-decgcr)) |  |  |
| Graphics Next Line ([DECGNL](chapter-5-sixel-graphics.md#cmd-decgnl)) | Relative | Vertical, Horizontal |
| Form Feed (FF) | Absolute | Vertical |
| Horizontal Position Absolute | Absolute | Horizontal |
| ([HPA](chapter-7-command-dictionary.md#cmd-hpa)) |  |  |
| Horizontal Position Relative | Relative | Horizontal |
| ([HPR](chapter-7-command-dictionary.md#cmd-hpr)) |  |  |
| Horizontal Tab (HT) | Absolute | Horizontal |
| Index (IND) | Relative | Vertical |
| Line Feed (LF) | Relative | Vertical, Horizontal<sup>2</sup> |
| Next Line (NEL) | Relative | Vertical, Horizontal |
| Partial Line Down (PLD) | Relative | Vertical |
| Partial Line Up (PLU) | Relative | Vertical |
| Vertical Position Absolute ([VPA](chapter-7-command-dictionary.md#cmd-vpa)) | Absolute | Vertical |
| Vertical Position Relative ([VPR](chapter-7-command-dictionary.md#cmd-vpr)) | Relative | Vertical |
| Vertical Tab (VT) | Absolute | Vertical |

<sup>1</sup> Performs vertical motion only if Carriage Return/New Line Mode ([DECCRNLM](chapter-7-command-dictionary.md#cmd-deccrnlm)) is set. <sup>2</sup> Performs horizontal motion only if Line Feed/New Line Mode ([LNM](chapter-7-command-dictionary.md#cmd-lnm)) is set.

**Note**

Other sequences or actions can set or modify the active position as a side effect.

The units for many control functions are defined as **lines** or **columns**. A line is defined as one VAI. Therefore, [VPR](chapter-7-command-dictionary.md#cmd-vpr) with a parameter value of 3 would modify the active vertical position by (3 * VAI). A column is defined as one

<a id="page-3-5"></a>

HAI. Therefore, [HPR](chapter-7-command-dictionary.md#cmd-hpr) with a parameter value of 5 would modify the active horizontal position by (5 * HAI).

<a id="s-3-3"></a>
## 3.3 Bounds

Before imaging a character, the device determines if the active position is legal, by testing to see if the character cell to be imaged is within the page coordinate system bounds.

The page coordinate system bounds are also known as **limit bounds** or **margins**.

A limit bound constrains the movement of the active position. The limit bounds are:

- Top Margin Line

- Bottom Margin Line

- Left Margin Position

- Right Margin Position

Figure 3–1 illustrates the relationship of limit bounds to the page coordinate system.

<a id="page-3-6"></a>

<a id="figure-3-1"></a>
**Figure 3–1: Bounds in the Page Coordinate System** ([PDF page 3–6](../PPLV2PMB.PDF#page=42))

- Top Margin Line

![Figure 3–1: Bounds in the Page Coordinate System](images/page-042-1.png)

Left Margin Position

Platen

Bottom Margin Line

Limit Bounds Physical Sheet, Logical Page Maximum Physical Sheet for Device

MLO−006625

<a id="s-3-3-1"></a>
### 3.3.1 Left Margin Position

The horizontal positioning control functions are constrained to keep the active position to the right of the Left Margin Position. If a control function attempts to move the active horizontal position to the left of the Left Margin Position, or attempts to set the Left Margin Position to the right of the active position, the active horizontal position is set to the Left Margin Position.

<a id="s-3-3-2"></a>
### 3.3.2 Right Margin Position

The horizontal positioning control functions are constrained to allow text to be printed only to the left of the Right Margin Position.

If a right margin violation occurs, the printer enters a state indicated in this document by a flag called the **Right Margin Flag** (RMF).

<a id="page-3-7"></a>

The Right Margin Flag is set under the following conditions:

- A horizontal positioning control function attempts to exceed the right margin.

- An attempt is made to image a character beyond the right margin.

If text is received when the RMF is set and autowrap is enabled, the RMF is cleared, autowrap occurs, and the text is printed from the Left Margin Position on the next line. If the RMF is set and autowrap is disabled, the device ignores printable data and enters an error state. Use an absolute horizontal positioning command (for example, Carriage Return) to return the active position to a point where characters can be imaged.

If a character is imaged that exactly fills the last position on a line, the device does not set the Right Margin Flag. Instead, the active horizontal position advances to the first value that exceeds the Right Margin Position. The character cell is entirely outside the Right Margin Position (column 81 when the right margin is set at 80).

- If a Backspace (BS) is received, the active position moves backward to allow overstrike of the last character.

- If autowrap is off and more graphic characters or Space (SP) are received, the device ignores the character and sets the Right Margin Flag.

- If autowrap is on and more graphic characters or SP are received, autowrap occurs and the text is printed from the Left Margin Position on the next line.

<a id="s-3-3-3"></a>
### 3.3.3 Top Margin Line

The vertical positioning control functions are constrained to keep the active position below or equal to the Top Margin Line. The only exception is Partial Line Up (PLU).

If a vertical positioning command attempts to move the active vertical position above the Top Margin Line or an attempt is made to set the Top Margin Line below the current active position, the device sets the active vertical position to the Top Margin Line.

PLU can set the active vertical position above the Top Margin Line. This allows superscripts on the first line. See [Section 3.5](#s-3-5).

Form Feed (FF), whether **explicit** (caused by receipt of an FF control character) or **implicit** (caused by a wrap from the previous page or a conditional FF, for example) sets the active position to the Top Margin Line.

<a id="page-3-8"></a>

<a id="s-3-3-4"></a>
### 3.3.4 Bottom Margin Line

The vertical relative and absolute positioning control functions are constrained to keep the active position above or equal to the Bottom Margin Line.

If a Vertical Position Absolute ([VPA](chapter-7-command-dictionary.md#cmd-vpa)) or Vertical Position Relative ([VPR](chapter-7-command-dictionary.md#cmd-vpr)) positioning command attempts to move the active position below the Bottom Margin Line, the device sets the active vertical position to the Bottom Margin Line.

If any other vertical positioning command attempts to move the active position below the Bottom Margin Line or an attempt is made to set the Bottom Margin Line above the current active position, the device performs a Form Feed.

Partial Line Down (PLD) can set the active position below the Bottom Margin Line. This allows subscripts on the bottom line. See [Section 3.5](#s-3-5).

Whenever a character box exceeds the bottom margin, the device executes a Form Feed before it images the character.

If, however, the Top Margin Line and the Bottom Margin Line are less than one character box apart, the device images one line that extends over the bottom margin, then wraps as usual.

<a id="s-3-4"></a>
## 3.4 Mapping Logical Page to Physical Sheet

Software can define the logical page length using Set Lines per Physical Page ([DECSLPP](chapter-7-command-dictionary.md#cmd-decslpp)). The logical page size so defined is the basis for the page coordinate system described in this chapter.

The **physical sheet size** is determined by one or all of the following input mechanisms (depending on the device capabilities and the input mechanism selected):

- Horizontal Page Width Alignment ([DECHPWA](chapter-7-command-dictionary.md#cmd-dechpwa))

- Page length user setup input

- Page width user setup input — same as width component of [DECHPWA](chapter-7-command-dictionary.md#cmd-dechpwa)

- Initial state values (see the Programming Supplement).

If the paper that you insert into the machine does not match the physical sheet size, the alignment of the physical sheet onto the paper is device dependent. For example, if fanfold paper is installed that does not match the user setup page length selection, the device prints over the perforation. If the paper is narrower than the setup width selection, the device usually prints off the paper onto the platen.

<a id="page-3-9"></a>

The **logical page length** is determined by Set Lines per Physical Page ([DECSLPP](chapter-7-command-dictionary.md#cmd-decslpp)). There is no input mechanism for the logical page width, which is therefore always the same as the physical sheet width.

The logical page size is constrained to be less than or equal to the physical sheet size on the device.

<a id="s-3-5"></a>
## 3.5 Partial Line Motion (PLU and PLD)

Partial Line Up (PLU) and Partial Line Down (PLD) provide simple superscript and subscript capability by applying a vertical offset of 1/12 in. to the current font. The device counts current outstanding unmatched PLU and PLD sequences to determine the amount of motion for subsequent corresponding PLD and PLU sequences.

The count is maintained for up to 255 unmatched PLU and PLD sequences.

One PLU level is allowed beyond the top margin, and one PLD level is allowed below the bottom margin.

The control functions and activities that reset the PLU/PLD count are listed in Table 3–2.

<a id="s-3-6"></a>
## 3.6 Side Effects of Positioning Controls

Table 3–2 summarizes the vertical positioning controls and commands and their effect on the PLU/PLD count.

<a id="table-3-2"></a>
**Table 3–2: Side Effects of Vertical Positioning Controls** ([PDF page 3–9](../PPLV2PMB.PDF#page=45))

<a id="page-3-10"></a>

| Vertical Motion | PLU/PLD Count |
|---|---|
| Next Line (NEL) | Reset |
| Line Feed (LF) | Reset |
| Graphics New Line ([DECGNL](chapter-5-sixel-graphics.md#cmd-decgnl)) | Reset |
| Form Feed (FF) | Reset |
| Vertical Position Absolute ([VPA](chapter-7-command-dictionary.md#cmd-vpa)) | Reset |
| Vertical Position Relative ([VPR](chapter-7-command-dictionary.md#cmd-vpr)) | Reset |
| Index (IND) | Reset |
| Partial Line Down (PLD) | Modified |
| Partial Line Up (PLU) | Modified |

**Table 3–2 (Cont.): Side Effects of Vertical Positioning Controls** ([PDF page 3–10](../PPLV2PMB.PDF#page=46))

| Vertical Motion | PLU/PLD Count |
|---|---|
| Vertical Tab (VT) | Reset |
| Autowrap | Reset |
| Conditional Form Feed | Reset |
| Set Top and Bottom Margins | Reset |
| ([DECSTBM](chapter-7-command-dictionary.md#cmd-decstbm)) |  |

For the horizontal components of Next Line (NEL) and Line Feed (LF) when Line Feed New Line Mode ([LNM](chapter-7-command-dictionary.md#cmd-lnm)) is set, see Carriage Return (CR) in Table 3–3.

Table 3–3 summarizes the horizontal positioning controls and commands and their effect on the Right Margin Flag (RMF).

<a id="table-3-3"></a>
**Table 3–3: Side Effects of Horizontal Positioning Controls** ([PDF page 3–10](../PPLV2PMB.PDF#page=46))

| Horizontal Motion | Right Margin Flag |
|---|---|
| Backspace (BS) | Unchanged |
| Carriage Return (CR) | Cleared |
| Horizontal Position Absolute | Cleared<sup>1</sup> |
| ([HPA](chapter-7-command-dictionary.md#cmd-hpa)) |  |
| Horizontal Position Relative | Unchanged<sup>1</sup> |
| ([HPR](chapter-7-command-dictionary.md#cmd-hpr)) |  |
| Horizontal Tab (HT) | Unchanged<sup>1</sup> |

<sup>1</sup> If the resulting active position is to the right of the right margin, the RMF is then set.

For the vertical component of CR when [DECCRNLM](chapter-7-command-dictionary.md#cmd-deccrnlm) is set, see LF in Table 3–2.

<a id="s-3-7"></a>
## 3.7 Tabs

Tab stops are stored relative to the origin. If the origin is moved for any reason, for example, with Horizontal Page Width Alignment ([DECHPWA](chapter-7-command-dictionary.md#cmd-dechpwa)), the tabs are moved relative to the paper, but remain unchanged with respect to the page coordinate system. Stored coordinate values remain the same.

<a id="page-3-11"></a>

A Vertical Tab (VT) control function causes the active position to advance to the next tab stop, even if the motion is less than the current line size. This can occur due to the action of Partial Line Up (PLU) or Partial Line Down (PLD). The only exception occurs when there is a bottom margin violation.

Changes in horizontal pitch can affect print positions set by tab characters. Refer to the description of Set Horizontal Pitch ([DECSHORP](chapter-7-command-dictionary.md#cmd-decshorp)) in [Chapter 7](chapter-7-command-dictionary.md).

<a id="s-3-8"></a>
## 3.8 Conditional Form Feed

A number of control functions, such as Soft Terminal Reset ([DECSTR](chapter-7-command-dictionary.md#cmd-decstr)), implicitly ''complete'' a current page in process. This action is referred to as a **conditional Form Feed**. A conditional Form Feed causes a Form Feed (FF) if there has been a marking operation on the current page, or if the current active position is not line 1, column 1. Marking operations consist of printable characters or graphics. A page is considered marked by a printable character even when the graphic character has a blank glyph. In this context Space (SP) acts like a printable character.

<a id="s-3-9"></a>
## 3.9 Conditional Sheet Feed

A number of control functions, such as Select Conformance Level ([DECSCL](chapter-7-command-dictionary.md#cmd-decscl)), implicitly ''complete'' a current sheet in process. This action is referred to as a **conditional Sheet Feed** and is used to control the output on duplex page printers. On level 2 devices a conditional Sheet Feed is processed as a conditional Form Feed.

<a id="page-4-1"></a>

---

[← 2 Character Processing](chapter-2-character-processing.md) · [Contents](README.md) · [4 Fonts →](chapter-4-fonts.md)
