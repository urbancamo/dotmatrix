[← 6 Control Characters](chapter-6-control-characters.md) · [Contents](README.md) · [Appendix A: Character Sets →](appendix-a-character-sets.md)

# 7 Command Dictionary

<a id="page-7-1"></a>

This chapter describes each command in detail, organized as follows:

Format Description Side Effects Error Handling Notes to Software

If no side effects, error handling, or software information exists for a command, no special side effects or error handling need to be considered.

The command dictionary also includes information on where commands should be generated (**Source**) and for which type of device they are intended (**Destination**).

- Command sources include Symbiont and Application. See [Section 1.3](chapter-1-protocol-concepts.md#s-1-3) for more information on Symbiont and Application sources.

- Command destinations include levels 1, 2, and 3. Level 3 commands can be used only on a level 3 device. Level 1 or 2 commands can also be used on a level 3 device.

- Certain commands are referred to as **deprecated**. These commands are included only for backwards compatibility and are not recommended for new software.

- Commands that are labeled **Extension** are considered extensions to the protocol and may not be available on every device.

- Commands labeled **Exception** have a special use. For example, they may be used in debugging programs or they may be device-specific.

See [Chapter 1](chapter-1-protocol-concepts.md) for more information on printer levels.

<a id="page-7-2"></a>

Some sequences are sent from the device to the host. In this case, the device is the source and the application or symbiont is the destination.

**Notes**

See the Programming Supplement to determine which extensions and exceptions are supported by a particular device.

Information on side effects and error handling is included here for completeness and clarification. However, error handling may vary from device to device. Do not depend on side effects or error handling conditions.

Most devices have a user **setup** feature, often performed using keyswitches on the front panel, which allows the user to customize the device. In some cases the setup values interact in various ways with the commands in this chapter. See the Programming Supplement for more information.

The following command summaries are provided for your convenience:

- Table 7–1, Commands Listed by Function

- Table 7–9, ESC Sequences Sorted by Final Character

- Table 7–10, Control Sequences Sorted by Final Character

- Table 7–11, DCS Strings Sorted by Final Character

Table 7–1 provides a short summary of commands, grouped by function.

<a id="table-7-1"></a>
**Table 7–1: Commands Listed by Function** ([PDF page 7–2](../PPLV2PMB.PDF#page=90))

<a id="page-7-3"></a>

| Sheet Size and Margins |  |
|---|---|
| [DECHPWA](#cmd-dechpwa) | Set Page Width Alignment |
| [DECSLPP](#cmd-decslpp) | Set Lines per Physical Page |
| [DECSLRM](#cmd-decslrm) | Set Left and Right Margins |
| [DECSTBM](#cmd-decstbm) | Set Top and Bottom Margins |

**Table 7–1 (Cont.): Commands Listed by Function** ([PDF page 7–3](../PPLV2PMB.PDF#page=91))

<a id="page-7-4"></a>

| Explicit Cursor Movement |  |
|---|---|
| [HPA](#cmd-hpa) | Horizontal Position Absolute |
| [HPR](#cmd-hpr) | Horizontal Position Relative |
| [VPA](#cmd-vpa) | Vertical Position Absolute |
| [VPR](#cmd-vpr) | Vertical Position Relative |
| **Type Size and Spacing, Managing Implicit Cursor Motion** |  |
| [DECAWM](#cmd-decawm) | Autowrap Mode |
| [DECCRNLM](#cmd-deccrnlm) | Carriage Return/New Line Mode |
| [DECSHORP](#cmd-decshorp) | Set Horizontal Pitch |
| [DECVERP](#cmd-decverp) | Set Vertical Pitch |
| [LNM](#cmd-lnm) | Line Feed/New Line Mode |
| **Font Management and Attribute Selection** |  |
| [SGR](#cmd-sgr) | Select Graphic Rendition - *Selecting Fonts* |
| [SGR](#cmd-sgr) | Select Graphic Rendition - *Selecting Attributes* |
| [DECDLD](#cmd-decdld) | Download Font |
| **Tabs** |  |
| [DECCAHT](#cmd-deccaht) | Clear All Horizontal Tabs |
| [DECCAVT](#cmd-deccavt) | Clear All Vertical Tabs |
| [DECHTS](#cmd-dechts) | Horizontal Tab Set |
| [DECSHTS](#cmd-decshts) | Set Horizontal Tab Stops |
| [DECSVTS](#cmd-decsvts) | Set Vertical Tab Stops |
| [DECVTS](#cmd-decvts) | Vertical Tab Set |
| [TBC](#cmd-tbc) | Tab Clear |

**Table 7–1 (Cont.): Commands Listed by Function** ([PDF page 7–4](../PPLV2PMB.PDF#page=92))

<a id="page-7-5"></a>

| Character Set Selection |  |
|---|---|
| [ASCEF](#cmd-ascef) | Announce Subset of Code Extension Facilities |
| [DECAUPSS](#cmd-decaupss) | Assign User Preference Supplemental Set |
| [LS*/LS*R/SS](#cmd-ls-ls-r-ss)* | Locking and Single Shifts |
| [SCS](#cmd-scs) | Select Character Set |
| **Reports** |  |
| [DA](#cmd-da) | Device Attributes |
| [DAR](#cmd-dar) | Device Attributes Report |
| [DA2](#cmd-da2) | Secondary Device Attributes |
| [DA2R](#cmd-da2r) | Secondary Device Attributes Report |
| [DECFSR](#cmd-decfsr) | Font Status Report |
| [DECRFS](#cmd-decrfs) | Request Font Status |
| [DSR](#cmd-dsr) | Device Status Request |
| [DSR](#cmd-dsr) | Device Status Report |
| **Explicit Resets** |  |
| [DECSCL](#cmd-decscl) | Select Conformance Level |
| [DECSTR](#cmd-decstr) | Soft Terminal Reset |
| [RIS](#cmd-ris) | Reset to Initial State |
| **Emulations** |  |
| [DECIPEM](#cmd-decipem) | IBM Proprinter Emulation Mode |
| [ROCS](#cmd-rocs) | Return from Other Coding System |
| [SOCS](#cmd-socs) | Select Other Coding System |

**Table 7–1 (Cont.): Commands Listed by Function** ([PDF page 7–5](../PPLV2PMB.PDF#page=93))

<a id="page-7-6"></a>

| Miscellaneous |  |
|---|---|
| [CRM](#cmd-crm) | Control Representation Mode |
| [DECASFC](#cmd-decasfc) | Automatic Sheet Feeder Control |
| [DECSBCA](#cmd-decsbca) | Select Bar Code Attributes |
| [DECBAR](#cmd-decbar) | Start or Stop Bar Codes |
| [DECDEN](#cmd-decden) | Density Selection |
| [DECAC1](#cmd-decac1) | Accept C1 Control Codes |
| [DECTC1](#cmd-dectc1) | Truncate C1 Control Codes |
| [DECUPM](#cmd-decupm) | Unidirectional Print Mode |

<a id="cmd-ascef"></a>
## ASCEF — Announce Subset of Code Extension Facilities

Indicates which subset of code extension facilities or what level of ISO 4873 is used for subsequent exchanges of information. These three control functions are macros that incorporate the effects of Select Character Set ([SCS](#cmd-scs)) and Locking Shift (LS) commands.

**Source:** Application **Destination:** Levels 1, 2, 3

### Format

```
ESC SP L      ISO 4873, level 1.
1/11 2/0 4/12
ESC SP M      ISO 4873, level 2.
1/11 2/0 4/13
ESC SP N      ISO 4873, level 3.
1/11 2/0 4/14
```

### Description

Level 1 and level 2 result in the following settings:

- ASCII designated into G0 and invoked into GL

- ISO Latin-1 Supplemental designated into G1 and invoked into GR

Level 3 results in the following settings:

- ASCII designated into G0 and invoked into GL

Refer to [Section 2.2.1](chapter-2-character-processing.md#s-2-2-1) for more information on invoking and designating character sets.

**Note**

The levels referred to here are ISO 4873 standard levels. They have no relationship to the Digital ANSI-Compliant Printing Protocol levels described in [Section 1.1](chapter-1-protocol-concepts.md#s-1-1).

<a id="page-7-7"></a>

<a id="cmd-crm"></a>
## CRM — Control Representation Mode

Enters or exits a mode in which the device prints a graphic token for each byte. In this mode, the device does not act upon most control characters.

**Source:** Application, Symbiont **Destination:** Exception — use at any level

for debugging software

### Format

```
CSI  3   h        Set Control Representation mode.
9/11 3/3 6/8
CSI  3   l        Reset Control Representation mode.
9/11 3/3 6/12
```

### Description

**Note**

For any details on the CRM output for a particular device, refer to the *Digital ANSI-Compliant Printing Protocol Level 2 Programming Supplement*.

When Control Representation mode is set, the device does not act on control or special characters, with the following exceptions:

- Line Feed (LF) is printed as **<LF>**, then executes a Carriage Return/Line Feed.

- Form Feed (FF) is printed as **<FF>**, then executes a Form Feed.

- The Control Representation Mode reset command is printed as **<CSI>** 3 l, then executes an exit from CRM.

Autowrap mode is in effect while CRM is set. On exiting CRM, Autowrap mode is restored to its previous state.

All Select Graphic Rendition ([SGR](#cmd-sgr)) attributes are turned off while CRM is set. On exiting CRM, SGR attributes are restored to their previous state.

Control Representation mode does not affect imaging of printable characters.

<a id="page-7-8"></a>

Control and special characters are imaged in bold, using the appropriate two-or three-letter acronym from [Chapter 6](chapter-6-control-characters.md), in angle brackets. For example, **<FF>**.

Those characters that have no acronym are printed in hexadecimal. For example, 8/0 is imaged as **<X80>**. Some control characters may be intercepted by the communication interface and may not be available for CRM. See the Programming Supplement for the interaction with setup or the front panel, if any.

### Notes to Software

Use CRM only when debugging software. CRM in some devices may reset states or variables other than those mentioned above.

CRM may be set by alternate methods at the physical device. In such cases, the CRM reset command does not disable CRM. Also, the manually invoked CRM may cause a power-up reset of the device.

<a id="page-7-9"></a>

<a id="cmd-da"></a>
## DA — Device Attributes

Requests the device product identification.

**Source:** Symbiont **Destination:** Levels 1, 2, 3

### Format

```
CSI  Ps  c               Ps (if present) must equal 0.
9/11 *** 6/3
```

### Description

The device responds to the DA command by sending a Device Attributes Report ([DAR](#cmd-dar)).

There are two types of Device Attributes Reports: **generic** and **alias**. The generic [DAR](#cmd-dar) reports the protocol level of the device. The alias DAR is used to mimic an older printer for compatibility.

See also [DAR](#cmd-dar) in this chapter. See the Programming Supplement for a list of alias responses (if any) and for configuration information.

### Error Handling

If Ps is present and has a value other than 0, the device ignores the command.

### Notes to Software

Use DA (generic response) for normal symbiont inquiries and forward compatibility. Use DA (alias response) for backwards compatibility with older devices.

It is recommended that you send this command with no parameter. Although the DEC PPL2 parsing rules allow a parameter in any control sequence, this command is traditionally sent without one.

<a id="page-7-10"></a>

<a id="cmd-dar"></a>
## DAR (generic response) — Device Attributes Report

Response to a symbiont request for a Device Attributes ([DA](#cmd-da)) report.

**Source:** Device **Destination:** Symbiont

### Format

```
ESC [ ?   Ps1  ;   Ps2  ;    . . . ;   Psn  c
1/11 5/11 3/15 *** 3/11 *** 3/11 . . . 3/11 *** 6/3
```

### Description

The device sends this command when set to the generic response. The device may be set to use the alias response. See DAR (alias response) in this chapter. See the Programming Supplement for configuration information.

Ps1 = 72

Ps2–Ps*n* describe the implemented extensions to DEC PPL2. See [Chapter 1](chapter-1-protocol-concepts.md) for an explanation of extensions.

Table 7–2 contains a list of possible extensions. See the Programming Supplement for the extensions supported by a particular device.

<a id="table-7-2"></a>
**Table 7–2: Extension Parameters for Generic Primary [DA](#cmd-da) Response** ([PDF page 7–10](../PPLV2PMB.PDF#page=98))

<a id="page-7-11"></a>

| Parameter |  | Minimum Level | Protocol Extension |
|---|---|---|---|
| 3/1 | 1 | 1 | Color |
| 3/4 | 4 | 1 | Sixel Graphics |
| 3/5 | 5 | 1 | Katakana character set |
| 3/6 | 6 | 1 | Sheet feeder |
| 3/7 | 7 | 2 | Dynamically redefinable character sets (Downloaded fonts, [DECDLD](#cmd-decdld)) |

**Table 7–2 (Cont.): Extension Parameters for Generic Primary [DA](#cmd-da) Response** ([PDF page 7–11](../PPLV2PMB.PDF#page=99))

| Parameter |  | Minimum Level | Protocol Extension |
|---|---|---|---|
| 3/1 3/2 | 12 | 1 | Hebrew character sets |
| 3/2 3/3 | 23 | 2 | Metric line-spacing parameters |
| 3/2 3/4 | 24 | 2 | Greek character sets |
| 3/2 3/5 | 25 | 2 | Cyrillic character sets |
| 3/2 3/6 | 26 | 2 | Turkish character sets |
| The response depends on the configuration. |  |  |  |

The reply to the [DA](#cmd-da) request is sent to the host only after all preceding data (except [DSR](#cmd-dsr)) has been processed. This provides host software with a mechanism for synchronization.

### Notes to Software

Ps1 indicates the highest conformance level supported by the device.

Level 3 devices support level 2 control functions, so software written for level 2 devices should accept the level 3 response (Ps1 = 73). For forward compatibility, all software should accept all higher Ps1 responses, even those above level 3, up to and including 79.

It is recommended that all new software use the device set to generic response.

When values are not returned, they are left out of the response entirely (that is, there are not any blanks indicated by semicolons). However, software should always accept blank parameters.

The device sends parameters in ascending order. However, software should accept the parameters in any order.

<a id="page-7-12"></a>

<a id="cmd-dar-2"></a>
## DAR (alias response) — Device Attributes Report

Response to a symbiont request for a Device Attributes ([DA](#cmd-da)) Report.

See the Programming Supplement for the list of alias responses supported by the device.

**Source:** Device **Destination:** Symbiont

### Format

```
ESC [ ?   Ps1  ;   Ps2  ;    . . . ;   Psn  c
1/11 5/11 3/15 *** 3/11 *** 3/11 . . . 3/11 *** 6/3
```

### Description

The device sends this sequence when set to the alias response. The device may be set to use the generic response. See the Programming Supplement for configuration information and for the alias responses supported by the device.

The reply to the [DA](#cmd-da) request is sent to the host only after all preceding data (except [DSR](#cmd-dsr)) has been processed. This provides host software with a mechanism for synchronization.

<a id="page-7-13"></a>

<a id="cmd-da2"></a>
## DA2 — Secondary Device Attributes

Requests a Secondary Device Attributes Report ([DA2R](#cmd-da2r)). DA2R contains device-and version-specific product information.

**Source:** Symbiont **Destination:** Levels 1, 2, 3

### Format

```
CSI  >   Ps  c           Ps (if present) must equal 0.
```

`9/11 3/14 *** 6/3`

### Description

The device responds to the DA2 request by sending a Secondary Device Attributes Report ([DA2R](#cmd-da2r)).

### Error Handling

If Ps is present and has a value other than 0, the device ignores the command.

### Notes to Software

This command should be used only by diagnostic programs or specialized symbionts.

Use [DA](#cmd-da) (generic response) for normal symbiont inquiries and forward compatibility. Use DA (alias response) for backwards compatibility with older devices.

<a id="page-7-14"></a>

<a id="cmd-da2r"></a>
## DA2R — Secondary Device Attributes Report

Response to a request for a Secondary Device Attributes Report.

**Source:** Device **Destination:** Symbiont

### Format

```
ESC [ >   Ps1  ;   Ps2  c
1/11 5/11 3/14 *** 3/11 *** 6/3
```

### Description

The selective parameters are as follows:

| Ps | Meaning |
|---|---|
| Ps1 | A device-specific value indicating the model of the device. See the Programming Supplement. |
| Ps2 | Firmware revision level times 10. V1.0 would be encoded as 10, and V1.1 would be encoded as 11. |

Additional selective parameters may be present in the report, indicating minor revision levels or device-specific hardware options. Refer to the Programming Supplement for more information.

<a id="page-7-15"></a>

<a id="cmd-decac1"></a>
## DECAC1 — Accept C1 Control Characters

Instructs the device to accept 8-bit C1 control characters.

**Source:** Symbiont **Destination:** Level 2, 3

### Format

```
ESC  SP 7
```

`1/11 2/0 3/7`

### Description

For all subsequent characters, the device processes 2-character sequences as shown in the ''7-Bit Equivalent Sequence'' column and 8-Bit C1 control characters as shown in the ''8-Bit Column/Row'' column of Table 2–1.

This sequence is processed in sequence with all other data. Therefore, it is recommended that software send this sequence before all other commands to prevent confusion.

If the device is set to 7 data bits through a setup feature or the front panel, this sequence is ignored.

See also Truncate C1 Control Characters ([DECTC1](#cmd-dectc1)) in this chapter.

<a id="page-7-16"></a>

<a id="cmd-decasfc"></a>
## DECASFC — Automatic Sheet Feeder Control

Selects the specified paper tray position and performs a conditional Sheet Feed on a multiple-tray printer. On devices with only one input tray, DECASFC performs a conditional Sheet Feed.

**Source:** Symbiont **Destination:** Levels 1, 2, 3 Extension

### Format

```
CSI Ps !   v
9/11 *** 2/1 7/6
```

### Description

Selective parameters for DECASFC are as follows:

| Ps | Action |
|---|---|
| 0 | No tray position change. |
| 1 | Tray position 1. |
| 2 | Tray position 2. |
| 3 | Tray position 3. |
| *n* | Tray position *n*. |
| 99 | Manual feed. |

This command causes a conditional Sheet Feed, even when the tray requested is already selected. The device feeds subsequent sheets from the indicated tray position. See the Programming Supplement for further information on input trays.

### Side Effects

The device performs a conditional Sheet Feed for any valid Ps, whether or not the device recognizes it.

### Error Handling

If an unsupported parameter is received, it is treated as Ps = 0.

See the Programming Supplement for error handling when the physical sheet

<a id="page-7-17"></a>

<a id="cmd-decaupss"></a>
## DECAUPSS — Assign User Preference Supplemental Set

Assigns a particular character set to the User Preference Supplemental set. This becomes the character set designated by the final character of the User Preference Supplemental character set when used in a Select Character Set ([SCS](#cmd-scs)) sequence.

**Source:** Symbiont **Destination:** Levels 1, 2, 3

### Format

```
DCS  Ps  !   u    D . . . D ST
9/0 ***  2/1 7/5  * . . . * 9/12
```

### Description

Ps indicates whether the User Preference Supplemental set is a 94-character or a 96-character set:

| Ps | Meaning |
|---|---|
| 0 | 94-character set. |
| 1 | 96-character set. |

*D . . . D* is a string containing the intermediate and final characters of the designating sequence used explicitly to select the User Preference Supplemental character set. See [SCS](#cmd-scs) in this chapter for a list of intermediate and final characters.

To assign DEC Supplemental as the User Preference Supplemental character set, use the following DECAUPSS command:

`DCS 0 ! u %5 ST`

To assign ISO Latin-1 Supplemental as the User Preference Supplemental set, use the following DECAUPSS command:

`DCS 1 ! u A ST`

To use the User Preference Supplemental set, see User Preference under [SCS](#cmd-scs).

<a id="page-7-18"></a>

The supported character sets are shown in Table 7–3:

<a id="table-7-3"></a>
**Table 7–3: User Preference Supplemental Character Sets** ([PDF page 7–18](../PPLV2PMB.PDF#page=106))

| Character Set | Ps |
|---|---|
| DEC Supplemental | 0 |
| ISO Latin-1 Supplemental | 1 |
| DEC 8-Bit Hebrew Supplemental | 0 |
| ISO Latin-Hebrew Supplemental | 1 |
| DEC Technical | 0 |
| ISO Latin-Greek Supplemental | 1 |
| DEC Greek Supplemental | 0 |

### Error Handling

If Ps is an unsupported value, the command is ignored.

If Ps does not match the available character sets for a particular device, refer to the *Digital ANSI-Compliant Printing Protocol Level 2 Programming Supplement* for any additional information.

If the character set is not available when an imaging function is attempted, the device follows the action taken on a character set fault. See [Section 4.4.3](chapter-4-fonts.md#s-4-4-3) for more information on character set faults.

<a id="page-7-19"></a>

<a id="cmd-decawm"></a>
## DECAWM — Autowrap Mode

Instructs the device whether to execute an automatic Carriage Return/Line Feed when the active position exceeds the right margin.

**Source:** Application **Destination:** Level 2

### Format

```
CSI  ?    7  h       Set Autowrap mode.
9/11 3/15 3/7 6/8
CSI  ?    7  l       Reset Autowrap mode.
9/11 3/15 3/7 6/12
```

### Description

When DECAWM is set and the active position is beyond the right margin, printable characters that follow are printed on the next line beginning at the left margin. When DECAWM is reset, all printable characters received beyond the right margin are ignored (truncated). See [Section 3.3.2](chapter-3-page-coordinate-system.md#s-3-3-2) for more details about actions at the right margin.

The device always autowraps when Control Representation mode is set.

### Side Effects

Setting Autowrap mode may cause the device to generate extra line feeds which may, in turn, cause a wrap to the next page.

<a id="page-7-20"></a>

<a id="cmd-decbar"></a>
## DECBAR — Start or Stop Bar Codes

Enables and disables bar code printing defined by the last Select Bar Code Attributes ([DECSBCA](#cmd-decsbca)) sequence.

Some devices do not support bar codes. See the Programming Supplement.

**Source:** Application **Destination:** Level 2, 3 Exception

### Format

```
ESC %  SP  0      Start bar code.
1/11 2/5 2/0 3/0
ESC %  @          Stop bar code.
1/11 2/5 4/0
```

### Description

Bar code attributes are defined by the last Select Bar Code Attributes ([DECSBCA](#cmd-decsbca)) sequence, which is used to select the bar code encoding system (bar code style). For the list of bar code styles provided by a particular printer, refer to the *Digital ANSI-Compliant Printing Protocol Level 2 Programming Supplement*.

If human-readable characters are selected, the Start code, the Stop code, and the Center code (if any) as well as all bar code characters have human-readable characters printed beneath the bar code. See the Programming Supplement for details on human-readable character attributes.

While bar code imaging is enabled, any printable character not considered part of the selected bar code system is ignored. All control characters are also ignored, except the following:

- Escape (ESC) — abort bar code sequence, enter regular text mode, and process the ESC

- Cancel (CAN) — abort bar code sequence, enter regular text mode, and process the CAN

- Substitute (SUB) — abort bar code sequence, enter regular text mode, and process the SUB

For any details on how a particular device processes control codes while bar code imaging is enabled, refer to the Programming Supplement.

<a id="page-7-21"></a>

Only 7-bit characters are processed. If an 8-bit character is received, the printer strips the eighth bit and processes the character as a 7-bit character.

The Start Bar Code command is coded similar to the Select Other Coding System ([SOCS](#cmd-socs)) command. The Stop Bar Code command is coded the same as the Return from Other Coding System ([ROCS](#cmd-rocs)) command. However, the bar code commands function as described here, not as described under SOCS and ROCS.

### Error Handling

Bar codes that extend beyond the margins are truncated, regardless of the setting of Autowrap mode.

### Notes to Software

To print a bar code of an arbitrary height, repeat the bar code start, data, and stop on consecutive lines, as follows:

`ESC # SP 0 barcode_data ESC # @` `ESC # SP 0 barcode_data ESC # @` `ESC # SP 0 barcode_data ESC # @` `ESC # SP 0 barcode_data ESC # @` `ESC # SP 0 barcode_data ESC # @`

For any information on a particular device's capability for using the [DECSBCA](#cmd-decsbca) command to set bar code height, refer to the *Digital ANSI-Compliant Printing Protocol Level 2 Programming Supplement*.

To print human-readable characters, send a new [DECSBCA](#cmd-decsbca) command before the last line of bar codes.

<a id="page-7-22"></a>

<a id="cmd-deccaht"></a>
## DECCAHT — Clear All Horizontal Tabs

Clears horizontal tab stops.

**Source:** Application **Destination:** Level 2 (deprecated command)

### Format

```
ESC 2
```

`1/11 3/2`

### Description

See Tab Clear ([TBC](#cmd-tbc)) with Ps = 2.

### Notes to Software

This command is included for backwards compatibility with older devices. Conforming software should not use this command.

<a id="page-7-23"></a>

<a id="cmd-deccavt"></a>
## DECCAVT — Clear All Vertical Tabs

Clears vertical tab stops.

**Source:** Application **Destination:** Level 2 (deprecated command)

### Format

```
ESC  4
```

`1/11 3/4`

### Description

See Tab Clear ([TBC](#cmd-tbc)) with Ps = 4.

### Notes to Software

This command is included for backwards compatibility with older devices. Conforming software should not use this command.

<a id="page-7-24"></a>

<a id="cmd-deccrnlm"></a>
## DECCRNLM — Carriage Return /New Line Mode

Instructs the device whether to perform a Line Feed (LF) upon receipt of a Carriage Return (CR).

**Source:** Symbiont **Destination:** Levels 2, 3

### Format

```
CSI ? 4   0  h        Set — CR acts as New Line.
```

`9/11 3/15 3/4 3/0 6/8`

```
CSI ? 4   0  l        Reset — CR acts as Carriage Return.
```

`9/11 3/15 3/4 3/0 6/12`

### Description

If DECCRNLM is set and a CR is received, the active position advances to the left margin of the next line. If DECCRNLM is reset and a CR is received, the active position returns to the left margin of the current line.

See [Section 2.5.2.3](chapter-2-character-processing.md#s-2-5-2-3) for information about parsing this command with multiple parameters.

### Notes to Software

Symbionts developed by Digital handle record terminators without using Carriage Return/New Line Mode. This command is available for third-party symbionts.

<a id="page-7-25"></a>

<a id="cmd-decden"></a>
## DECDEN — Density Selection

Selects print density.

**Source:** Application **Destination:** Level 2

### Format

```
CSI  Ps   "   z
9/11 ***  2/2 7/10
```

### Description

The selective parameters for DECDEN are as follows:

| Ps | Selection |
|---|---|
| 0 | Selects draft print density (highest speed). |
| 1 | Selects draft print density (highest speed). |
| 2 | Selects letter-quality print density (highest quality). |
| 3 | Selects memo print density. |
| 4 | Selects near letter-quality print density. |

Not all densities may be present in all devices. See the Programming Supplement for the densities available in a particular device, fallbacks for those that are not available, and interaction with front panel or setup, if any.

### Error Handling

All other parameter values are ignored.

<a id="page-7-26"></a>

<a id="cmd-decdld"></a>
## DECDLD — Download Font

Loads a font file description into the device, which can be subsequently designated and invoked as a resident character set or typestyle. Some devices do not support downloaded fonts. See the Programming Supplement.

**Source:** Application **Destination:** Level 2 Extension

### Format

```
DCS Pfn ; Pcn ; Pe ; Pcmw ; Pss ; Pu ; Pcmh ; Pcss ; Psgr { D . . . D ST
9/0 Parameter String . . .                 7/11 * . . . * 9/12
```

### Description

Use DECDLD to download font buffers from the host. The DECDLD command contains a sequence of binary data in sixel format which defines the glyphs of the font file. Using the DECDLD control string, you can downline load one or more characters of a specified 94-character or 96-character font file with a specified dot pattern.

`D . . . D` also contains the designating intermediate and final characters for the character set being downloaded. These are in the form I2 I3 F, identical to the format used by Select Character Set ([SCS](#cmd-scs)).

Once the font file has been loaded, you may designate it to any of the four G-sets (G0, G1, G2, or G3) and invoke it into either GL or GR using the sequences for designating and invoking character sets listed in this chapter. See also [SCS](#cmd-scs), Locking and Single Shifts ([LS*/LS*R/SS](#cmd-ls-ls-r-ss)*), and Assign User Preference Supplemental Set ([DECAUPSS](#cmd-decaupss)) in this chapter.

Every downloaded font must be assigned a Select Graphic Rendition ([SGR](#cmd-sgr)) number. The device uses the SGR number to identify the typestyle of the downloaded font. You may include an SGR number in the download sequence or allow the device to use the default typestyle, which is the same as the built-in fonts.

Once the font is downloaded and has an assigned typestyle ([SGR](#cmd-sgr) number) and a character set designator, the device enters it into the Font Dictionary. See [Section 4.4.1](chapter-4-fonts.md#s-4-4-1) for more information. Font selection occurs according to the character set, typestyle, and density currently in use.

<a id="page-7-27"></a>

The device deletes downline loaded fonts whenever there is a change in protocol or when the device is powered down.

**Note**

Different devices have different inherent dot sizes and print densities. Because DECDLD addresses individual dots of the device, it is considered device dependent. Level 3 devices do not support DECDLD. It is available only on certain level 2 devices.

### Parameters

The DECDLD command is a device control string consisting of a protocol selector followed by string data. The protocol selector is terminated by the final character ({).

The selective parameters within the protocol selector control the operation of the font load function.

The selective parameters for [DECDEN](#cmd-decden) are shown in Table 7–4:

<a id="table-7-4"></a>
**Table 7–4: DECDLD Selective Parameters** ([PDF page 7–27](../PPLV2PMB.PDF#page=115))

<a id="page-7-28"></a>

|  | Parameter | Description |
|---|---|---|
| Pfn | Font Number | Specifies the particular font buffer to be loaded. The device supports up to three, numbered 1–3. See the Programming Supplement for the exact number supported. |
| Pcn | First Character in Set to Load | Selects the first character in the font buffer to be loaded. This parameter interacts with Character Set Size (PCSS). See Pcss in this table for more information. |

**Table 7–4 (Cont.): DECDLD Selective Parameters** ([PDF page 7–28](../PPLV2PMB.PDF#page=116))

|  | Parameter | Description |  |
|---|---|---|---|
| Pe | Erase Control | Controls which characters are erased before loading takes place:<br>A parameter value of 1 permits the changing of one or more characters in the specified font without affecting remaining characters of that font. Characters that have been erased from the buffer and not redefined are represented by the error character (reverse question mark) when printed. | 0 — Erase all characters in the specified font buffer. 1 — Erase only the characters that are loaded. 2 — Erase all characters in all font buffers. |
| Pcmw<sup>1</sup> | Character Cell Matrix Width | Defines the limit of the character cell matrix width, in dots, of the font being loaded. Legal values for this parameter depend on the Font Usage parameter (Pu). See the Programming Supplement for supported parameter values. |  |
| Pss | Font Set Size | Density of downloaded font file.<br>See the Programming Supplement for supported parameters. | 0 — default to draft density<br>1 — draft density<br>2 — near letter quality density<br>3 — letter quality |

<sup>1</sup> The device associates this parameter with the selected download buffer number. Subsequent downloads into the same buffer with a different value for this parameter result in the erasure of the entire buffer before the download.

<a id="page-7-29"></a>

**Table 7–4 (Cont.): DECDLD Selective Parameters** ([PDF page 7–29](../PPLV2PMB.PDF#page=117))

|  | Parameter | Description |  |
|---|---|---|---|
| Pu<sup>1</sup> | Font Usage | Defines the loaded font as either a text font or a full cell font. Full cell fonts can individually address all dots in a cell; text fonts may not be able to address all dots individually.<br>In general, standard text character boxes are designed to be printed in one pass of the printhead, and are big enough for 10-point Roman text characters with accents and descenders. Full text character cells are designed to connect vertically when printed at 6 lines/inch. Supported values of this parameter are: | 1 — Text 2 — Full Cell |
| Pcmh<sup>1</sup> | Character Cell Matrix Height | Defines the limit of the character cell matrix height in dots of the font being loaded. Supported values of this parameter are given in the Programming Supplement. |  |

<sup>1</sup> The device associates this parameter with the selected download buffer number. Subsequent downloads into the same buffer with a different value for this parameter result in the erasure of the entire buffer before the download.

<a id="page-7-30"></a>

**Table 7–4 (Cont.): DECDLD Selective Parameters** ([PDF page 7–30](../PPLV2PMB.PDF#page=118))

| Parameter | Description |  |  |
|---|---|---|---|
| Pcss<sup>1</sup> Character Set | Controls the size of the associated character set and |  |  |
| Size | modifies the interpretation of the Pcn parameter. The value of the parameter indicates the size of the character set associated with the downloaded font:<br>0 — 94-character set<br>1 — 96-character set<br>A parameter value of 1 permits the loading of the 2/0 and 7/15 characters in the font, and requires that the 96-character designating escape sequences be used to designate the font (see Select Character Size—[SCS](#cmd-scs)). Interaction between Pcn and Pcss:<br>**Pcn**<br>0<br>1<br>2–94<br>>94<br>0–95<br>>95 | **Pcss** 0 (94) 0 (94) 0 (94) 0 (94) 1 (96) 1 (96) | **Start Loading at:** 2/1<br>2/1<br>2/2–7/14 Ignore sequence 2/0–7/15 Ignore sequence |
| Psgr<sup>1</sup> Select Graphic | Assigns an [SGR](#cmd-sgr) number to the downloaded font file. This |  |  |
| Rendition ([SGR](#cmd-sgr)) | allows you to associate a typestyle with the downloaded |  |  |
| Number | font. If the [SGR](#cmd-sgr) number assigned is 10, the downloaded font overrides the built-in font. See [Section 4.4.1](chapter-4-fonts.md#s-4-4-1) for a complete explanation of precedence rules. For maximum flexibility, use SGR numbers 11, 12, and 13 for download buffers 1, 2, and 3 respectively. This minimizes conflicts with built-in and cartridge fonts. |  |  |

<sup>1</sup> The device associates this parameter with the selected download buffer number. Subsequent downloads into the same buffer with a different value for this parameter result in the erasure of the entire buffer before the download.

<a id="page-7-31"></a>

### D . . . D

The data string (D . . . D) represents the actual font load data. The syntax of `D . . . D` is as follows:

`Dscs glyph_data_1 ; glyph_data_2 ; . . . ; glyph_data_n ST`

**Dscs — Character Set Designator**

Dscs defines the intermediate and final characters of the Select Character Set ([SCS](#cmd-scs)) sequence used to designate the loaded font as an active character set.

final character (Dscs = I2I3F). See Select Character Set ([SCS](#cmd-scs)) in this Dscs is a set of zero, one, or two intermediate characters, followed by a

chapter for a description of the designating command. See Table 7–7 for a list of character set designators.

The designating sequence may be either a replacement for a built-in set, such as the ASCII character set, or the downloaded character set designator from Table 7–7.

For example:

- If Dscs = `B`, the loaded font is defined as the ASCII character set.

- If Dscs = `SP @`, the loaded font is defined as the downloaded character set. This is the recommended value for user-defined character sets.

  **Font_data_n — Sixel Bit Patterns**

  There is one *font_data* bit pattern string for each downloaded character. Strings are separated by the semicolon character ; (3/11). Each individual sixel bit pattern string consists of a sequence of sixel characters that defines one horizontal scan of a character pattern and is terminated by a slash character / (2/15).

  Character codes 0/8—0/13 may be included in the data strings. These codes are ignored and do not affect the interpretation of the data.

  The binary data is encoded in sixels. The application software adds an offset of 3FH to the binary data to form a printable character between ? (3/15) and ~ (7/15).

  The bits are represented as a vertical, 1x6 dot matrix, with the least significant bit at the top. A set bit (one) specifies a printed dot.

<a id="page-7-32"></a>

  **Note**

The DECDLD data string uses the sixel data format, but not the control functions, defined in [Chapter 5](chapter-5-sixel-graphics.md).

To load the dot pattern for an individual character in a font (one *font_data_ n* pattern), send a sequence of sixel characters, with each sixel specifying one vertical column of six dots. After loading each sixel character, the font pattern scan advances horizontally by one dot.

Terminate each horizontal scan (except for the last horizontal scan of the bit pattern) with a scan terminator / (2/15). Terminate the last horizontal scan of the bit pattern with a bit pattern terminator ; (3/11).

The scan terminator character / (2/15) advances the font pattern scan to the next lower row of six vertical dots. If the height of a loaded character (as defined in Pcmh) is not a multiple of six, the device ignores the high-order bits of the sixel values on the last row of the *font_data_n* pattern.

Any dots of a loaded character that are not specified are set to zero.

**Example of font_data_n**

The following illustration shows the mapping of sixels onto an 8x10 dot character cell. The character represented is a backslash, extending from the top left-hand portion of the cell to the lower right-hand corner. The right-hand side of the illustration shows the hexadecimal representation of the bitmap data before and after adjusting for the sixel protocol, as well as the resulting ASCII representation.

The rows of numbers on the top and bottom relate to the order in which sixel values are sent to the device.

<a id="page-7-33"></a>

```
                                       Bitmap data: +3F = Bytes to send:
        1  2   3  4   5  6   7   8       1   2  3   4   5  6   7  8
      _________________________________
   b0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |  6   C  18 30  20  0   0  0
   b1 | 1 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | +3F +3F +3F +3F +3F +3F +3F +3F
   b2 | 1 | 1 | 0 | 0 | 0 | 0 | 0 | 0 | --- --- --- --- --- --- --- ---
   b3 | 0 | 1 | 1 | 0 | 0 | 0 | 0 | 0 |  45 4B  57 6F  5F 3F  3F 3F
   b4 | 0 | 0 | 1 | 1 | 0 | 0 | 0 | 0 |  E   K  W   o   _  ?   ?  ?
   b5 | 0 | 0 | 0 | 1 | 1 | 0 | 0 | 0 | 2F
      |___|___|___|___|___|___|___|___| /
   b0 | 0 | 0 | 0 | 0 | 1 | 1 | 0 | 0 |  0   0  0   0   1  3   6  C
   b1 | 0 | 0 | 0 | 0 | 0 | 1 | 1 | 0 | +3F +3F +3F +3F +3F +3F +3F +3F
   b2 | 0 | 0 | 0 | 0 | 0 | 0 | 1 | 1 | --- --- --- --- --- --- --- ---
   b3 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 1 |  3F 3F  3F 3F  40 42  45 4B
      |___|___|___|___|___|___|___|___|  ?   ?  ?   ?   @  B   E  K
        9  10  11 12  13 14  15  16
                                         9  10  11 12  13 14  15 16
   DCS 1 ; 92 ; 0 ; 8 ; 0 ; 2 ; 10 ; 0 ; 10 { EKWo_???/????@BEK ; ST
```

**Note**

This example is for illustrative purposes only. Use the character matrix size given in the Programming Supplement.

**ST — String Terminator**

The data string (D . . . D) is terminated by ST (9/12).

### Error Handling

If Pfn or Pu is zero or is omitted, the device assumes a value of 1. If Psgr is zero or is omitted, the device assumes a value of 10. If Pcss or Pe is omitted, the device assumes a value of 0.

The following conditions cause the device to ignore the entire download sequence:

- Pfn (font number) greater than 3

- Pe (erase) greater than 2

- Pcn (first character in set) greater than 95

- Pcmw (character matrix width) unrecognized (see the Programming Supplement for recognized values)

- Pcmh (character matrix height) unrecognized (see the Programming

<a id="page-7-34"></a>

- Pcss (character set size) greater than 1

- Pu (font usage) greater than 2

- Psgr—Select Graphic Rendition ([SGR](#cmd-sgr)) assignment greater than 0 and less than 10

- Psgr—Select Graphic Rendition ([SGR](#cmd-sgr)) assignment greater than 19

- Dscs—Select Character Set ([SCS](#cmd-scs)) designator = > (User Preference designator)

Any change to Pcmw, Pu, Pcmh, Pcss, Psgr, or Dscs for a particular buffer since the last DECDLD sequence for that buffer results in the erasure of the entire set and causes a new font load to begin.

If the input buffer becomes full because of memory restrictions, the device deletes the partially loaded font and discards the rest of the download sequence.

<a id="page-7-35"></a>

<a id="cmd-decfsr"></a>
## DECFSR — Font Status Report

Reports the status of the installed cartridge fonts. Response to Request Font Status ([DECRFS](#cmd-decrfs)) command.

**Source:** Device **Destination:** Symbiont

### Format

```
ESC  P   3   "  {    D . . . D ESC \
1/11 5/0 3/3 2/2 7/11 * . . . * 1/11 5/12
```

### Description

Ps = 3 indicates that *D . . . D* contains a brief status report of the cartridge fonts. The device always sends one report with Ps = 3.

D . . . D is formatted as follows:

```
typestyle ( intended horiz. pitch ; SGR parameter ) ;    CR  LF . . .
****     2/8 ****               3/11 ****        2/9 3/11 0/13 0/10
```

This information is stored in the cartridge font file.

### Example

`ESC P 3 " { COURIER(12;17); CR LF` `GOTHIC(12;18); CR LF` `ORATOR(10;19)CR LF` `ESC \`

All cartridge fonts may be printed at any of the horizontal pitch selections. Therefore, the intended pitch information within the font status report only identifies the pitch that is recommended by the font designer.

If no cartridge is installed, the device returns a null report, as follows:

`ESC P 3 " { ESC \`

Software should ignore any data that the device sends between the right parenthesis and the semicolon (;). This convention allows for future expansion of the reporting mechanism.

<a id="page-7-36"></a>

<a id="cmd-dechpwa"></a>
## DECHPWA — Set Page Width Alignment

Sets the origin and the width of the physical sheet beginning with the current line. This command is intended to provide alignment of the physical sheet to the device mechanism.

**Source:** Symbiont **Destination:** Level 2 Exception

### Format

```
CSI Pn1 ;   Pn2  "   s
9/11 *** 3/11 *** 2/2 7/3
```

### Description

The numeric parameters are as follows:

| Pn | Meaning |
|---|---|
| Pn1 | Position of the origin (left edge of paper) measured in 1/12 in. increments from the leftmost printable position for the device. Beginning with the current line, Pn1 changes the horizontal origin of the entire coordinate system. |
| Pn2 | Width of paper in 1/12 in. increments. The device never allows printing beyond this point.<br>This parameter is relative to Pn1. For example, if Pn1 = 12 and Pn2 = 102, the device assumes the left edge of the paper is 1 in. in from the left edge of the printable area, the paper is 8 ½ in. wide, and the right edge of the paper is 9 ½ in. from the left edge of the printable area. |

The maximum sheet size is the width of the printable area. The minimum sheet size that can be specified by this command is ½ in. For any other minimum sheet size value for a particular device, refer to the Programming Supplement.

<a id="page-7-37"></a>

### Side Effects

The device sets the left margin to the new origin described by Pn1, and sets the right margin to the new right edge of the physical sheet, rounded down to the next even multiple of the current Horizontal Advance Increment (HAI).

The device moves the active position so that its position relative to the left reference does not change. If the new active position is greater than the new right margin, the device sets the Right Margin Flag. See [Section 3.3.2](chapter-3-page-coordinate-system.md#s-3-3-2).

### Error Handling

If Pn1 is omitted, Pn1 is set to 0. If Pn2 is omitted, Pn2 is set to the width of the printable area.

If Pn1 is greater than printable area width minus ½ in., the device sets Pn1 to the printable area width minus ½ in.

If Pn1 plus Pn2 are greater than the printable area width, the device sets Pn2 to the printable area width minus Pn1.

If Pn2 is less than ½ in., the device sets Pn2 to ½ in.

### Notes to Software

DECHPWA should only be used on a new page, and the parameters should match the size and location of the paper. This command is intended to align the paper relative to the platen. It should not be used for arbitrary origin placement. Send Set Left and Right Margins ([DECSLRM](#cmd-decslrm)) to position the logical page image within the physical sheet size and location defined by DECHPWA.

<a id="page-7-38"></a>

<a id="cmd-dechts"></a>
## DECHTS — Horizontal Tab Set

Executes Horizontal Tab Set (HTS).

**Source:** Application **Destination:** Level 2 (deprecated command)

### Format

```
ESC 1
```

`1/11 3/1`

### Description

See HTS in [Chapter 6](chapter-6-control-characters.md).

### Notes to Software

This command is included for backwards compatibility with older devices. Conforming software should not use this command.

<a id="page-7-39"></a>

<a id="cmd-decipem"></a>
## DECIPEM — Enter IBM Proprinter Emulation Mode

Executes Select Other Coding System ([SOCS](#cmd-socs)), enabling IBM Proprinter Emulation mode.

**Source:** Symbiont **Destination:** Levels 2, 3 Exception (deprecated command)

### Format

```
CSI  ?   5   8  h
```

`9/11 3/15 3/5 3/8 6/8`

### Description

See [SOCS](#cmd-socs) with final character = (3/13).

Some devices do not support IBM Proprinter Emulation mode. See the Programming Supplement for a list of protocols supported in a particular device.

### Notes to Software

This command is provided for backwards compatibility with older devices. Conforming software should use [SOCS](#cmd-socs) instead.

<a id="page-7-40"></a>

<a id="cmd-decipem-2"></a>
## DECIPEM — Return from IBM Proprinter Emulation Mode

If received during IBM Proprinter Emulation mode, executes Return from Other Coding System ([ROCS](#cmd-rocs)), returning to DEC mode and disabling all IBM Proprinter Emulation mode escape sequences.

**Source:** Symbiont **Destination:** Levels 2, 3 Exception (deprecated command)

### Format

```
ESC [ ?   5   8   l
```

`1/11 5/11 3/15 3/5 3/8 6/12`

### Description

See [ROCS](#cmd-rocs). This command always executes ROCS when received during IBM Proprinter Emulation mode, regardless of the command used to enter IBM Proprinter Emulation mode.

This command must be coded exactly as delineated above.

Some devices do not support IBM Proprinter Emulation mode. See the Programming Supplement for a list of protocols supported in a particular device.

This command returns to DEC mode only if sent during IBM Proprinter Emulation mode.

### Notes to Software

This command is provided for backwards compatibility with older devices. Conforming software should use [ROCS](#cmd-rocs) instead.

<a id="page-7-41"></a>

<a id="cmd-decrfs"></a>
## DECRFS — Request Font Status

Requests a font cartridge report. Response is Font Status Report ([DECFSR](#cmd-decfsr)).

**Source:** Symbiont **Destination:** Levels 2, 3

### Format

```
CSI  Ps   "   {
9/11 ***  2/2 7/11
```

### Description

The selective parameters for DECRFS are as follows:

| Ps | Meaning |
|---|---|
| 0 | Requests a default report (same as 3). |
| 3 | Requests a brief status report of all cartridge typestyles in the device. |

The host sends this command to request a status report of the cartridge fonts available for printing.

### Error Handling

If Ps is any value other than 0 or 3, the device ignores this command.

<a id="page-7-42"></a>

<a id="cmd-decsbca"></a>
## DECSBCA — Select Bar Code Attributes

Selects the bar code encoding system (bar code style) size, pitch, and other attributes for subsequent bar code characters, and selects or deselects human-readable characters. Some devices do not support bar codes. See the Programming Supplement.

**Source:** Application **Destination:** Level 2, 3 Exception

### Format

```
CSI Ps1 ;  Pn2  ;    . . . ;   Ps9  '   q
9/11 *** 3/11 *** 3/11 . . . 3/11 *** 2/7 7/1
```

### Description

Ps1 selects the type of bar code encoding:

| Ps1 | Bar Code Encoding |
|---|---|
| 0 | Code 3 of 9 (default value). |
| 2 | Code 3 of 9. |
| n | Other encoding system (bar code style). For the list of bar code styles and selective parameters for a particular device, refer to the Programming Supplement. |

Pn2 sets the width of the narrow bars and spaces in units of decipoints. Some devices accept only specific values for Pn2. See the Programming Supplement for supported values. If 0 is selected for Pn2, the default for the device is selected. This value may vary among devices.

Pn3 sets the width of the quiet zone in decipoints. Some devices ignore this parameter and use a fixed-width quiet zone. See the Programming Supplement. However, you should always include Pn3 to ensure that your software will be accepted on future devices.

Pn4 sets the width of the wide bars and wide spaces in decipoints. Most devices accept only specific values for Pn4. See the Programming Supplement for supported values. If 0 is selected for Pn4, the default for the device is selected. This value may vary among devices.

<a id="page-7-43"></a>

Pn5 sets the inter-character gap in decipoints. Most devices accept only specific values for Pn5. See the Programming Supplement for supported values. If 0 is selected for Pn5, the default for the device is selected. This value may vary among devices.

Pn6 sets the height of the bars in decipoints. Some devices ignore this parameter and use a fixed-height bar. See the Programming Supplement. However, you should always include Pn6 to ensure that your software will be accepted on future devices.

Pn7 defines the control character encoding character. If the device does not support control characters, Pn7 is ignored. See the Programming Supplement. If you do not need control character support, send a zero (0) for Ps7.

Ps8 sets the orientation for the bar codes. In some devices, the printed bar code cannot be rotated. See the Programming Supplement.

| Ps8 | Orientation |
|---|---|
| 0 | Default for the device. |
| 1 | Horizontal (portrait). |
| 2 | Vertical (landscape). |
| Ps9 sets the human-readable character option. |  |
| **Ps9** | **Human Readable Characters** |
| 0, 1 | None. |
| 2 | Current font. |

### Error Handling

Unsupported values for Ps1, Pn2, Pn4, and Pn5 cause the entire sequence to be ignored.

Unsupported values for Pn3, Pn6, Pn7, and Ps8 are ignored. They cause no change to the current value.

Unsupported values for Ps9 are treated as 1.

<a id="page-7-44"></a>

<a id="cmd-decscl"></a>
## DECSCL — Select Conformance Level

Performs a reset to protocol defaults and a conditional Sheet Feed. The name ''Select Conformance Level'' exists for historical reasons.

**Source:** Symbiont **Destination:** Levels 1, 2, 3

### Format

```
CSI Ps "   p
9/11 *** 2/2 7/0
```

### Description

The selective parameters for DECSCL are as follows:

| Ps | Meaning |
|---|---|
| 0 | Treated as 72. |
| 71 | Reset to DEC PPL1 defaults. |
| 72 | Reset to DEC PPL2 defaults. |

The device resets all variables listed in the Initial State Values table in the Programming Supplement to the factory defaults. This is a different reset than Soft Terminal Reset ([DECSTR](#cmd-decstr)) or Reset to Initial State ([RIS](#cmd-ris)).

At present, all DEC defaults are the same, regardless of level. Therefore, all recognized Ps values have the same effect. Future devices may implement different default lists. Therefore, software should use the appropriate level of reset.

### Side Effects

The device performs a conditional Sheet Feed regardless of the value of Ps.

### Error Handling

If Ps is an unsupported value, the device ignores the command, except for the side effect mentioned above.

<a id="page-7-45"></a>

<a id="cmd-decshorp"></a>
## DECSHORP — Set Horizontal Pitch

Selects character spacing for monospaced fonts.

**Source:** Application **Destination:** Levels 1, 2, 3

### Format

```
CSI  Ps   w
9/11 ***  7/7
```

### Description

The DECSHORP command determines the number of characters/inch (pitch) that the device uses. This establishes the Horizontal Advance Increment (HAI).

The selective parameters for DECSHORP are as follows:

<a id="page-7-46"></a>

| Ps | HAI | Pitch |
|---|---|---|
| 0 | 720 centipoints | 10 characters/inch |
| 1 | 720 centipoints | 10 characters/inch |
| 2 | 600 centipoints | 12 characters/inch |
| 3 | 545 centipoints | 13.2 characters/inch |
| 4 | 436 centipoints | 16.5 characters/inch |
| 5 | 1440 centipoints | 5 characters/inch |
| 6 | 1200 centipoints | 6 characters/inch |
| 7 | 1090 centipoints | 6.6 characters/inch |
| 8 | 872 centipoints | 8.25 characters/inch |
| 9 | 480 centipoints | 15 characters/inch |
| 11 | 420 centipoints | Approximately 17.1 characters/inch or, more accurately, 14/240 in. |
| 12 | 840 centipoints | Approximately 8.55 characters/inch or, more accurately, 28/240 in. |
| 13 | 400 centipoints | 18 characters/inch |
| 14 | 800 centipoints | 9 characters/inch |
| 15 | 720 centipoints | 10 characters/inch |

There may be device limitations on pitch based on resolution restrictions. If fallbacks are used, however, the resulting characters are the same size or smaller than those requested. See the discussion of horizontal resolution in the Programming Supplement for the actual supported pitches.

### Side Effects

Execution of DECSHORP produces the following side effects:

- Sets the Left and Right Margin Positions to the edges of the physical sheet. See [Section 3.4](chapter-3-page-coordinate-system.md#s-3-4).

- Clears the Right Margin Flag.

- Adjusts horizontal tab stops (multiplies each tab location by the ratio of the new Horizontal Advance Increment over the old HAI). For example, if a horizontal tab stop is set at column 12 with a horizontal pitch of 12 characters/inch, the tab stop stored is 1 inch from the origin. But if a DECSHORP command changes the pitch to 6 characters/inch, the tab stop moves to 2 inches from the origin in order to retain 12 characters between the origin and the tab stop.

- If the active horizontal position is not a multiple of the new HAI, it is adjusted rightward to the next multiple of HAI.

### Error Handling

All other parameter values cause this command to be ignored except for the bounds and Right Margin Flag resets described under Side Effects. A parameter that is valid but unsupported in a particular device results in a fallback. See the discussion of horizontal resolution in the Programming Supplement for a list of supported pitches.

<a id="page-7-47"></a>

<a id="cmd-decshts"></a>
## DECSHTS — Set Horizontal Tab Stops

Adds one or more tab stops to the horizontal tab table.

**Source:** Application **Destination:** Level 2

### Format

```
CSI  Pn   ;    . . . ;  Pn   u
9/11 ***  3/11 . . . 3/11 *** 7/5
```

### Description

Pn is the column number on which to set the tab stop.

Each Pn parameter is a selected horizontal tab stop. A maximum of 16 tab stops can be selected in one command. The device can receive Pn values in any order; it sorts them and places them into the tab table.

The device sets tab stops relative to the origin and not to the left margin. Changing the left margin does not change the position of tab stops. Changing the pitch with the Set Horizontal Pitch ([DECSHORP](#cmd-decshorp)) command modifies tab positions to keep the number of columns between tab stops constant.

The device allows at least one tab per eight columns along the widest paper supported at the smallest built-in monospaced pitch. See the Programming Supplement for the exact number.

Tab stops can be set outside the current margins; however, the device does not use tabs outside the margins.

### Error Handling

If the device receives more than 16 tab stops in one sequence, it sets the first 16 and ignores the rest. If the same tab stop is sent more than once, the device sets the tab stop once. The device ignores a sequence sent without tab stop parameters.

When the number of new tab settings exceeds the maximum, the device discards the tab stops with the highest values.

<a id="page-7-48"></a>

<a id="cmd-decslpp"></a>
## DECSLPP — Set Lines per Physical Page

Defines the logical page length. See [Section 3.4](chapter-3-page-coordinate-system.md#s-3-4) for more information.

**Source:** Application **Destination:** Levels 1, 2

### Format

```
CSI Pn t
9/11 *** 7/4
```

### Description

This command sets the page length to the physical distance that corresponds to Pn units (lines at the current vertical pitch). Once page length is set, changing the size of the units does not change the page length.

If Pn = 0, the device enters **no forms mode**. This mode emulates the use of roll paper (paper with no perforations). In no forms mode there is no top margin. The device is therefore required to change the processing of certain commands and activities that are normally based on the top margin.

No forms mode has the following effects:

- Form Feed (FF), Vertical Position Absolute ([VPA](#cmd-vpa)), and Vertical Tab (VT) commands are processed as Line Feed (LF) characters.

- Vertical Position Relative ([VPR](#cmd-vpr)) is processed up to 255 lines.

- Top and bottom margins are ignored.

- The FF button on the front panel (if any) is processed as a Line Feed (if fanfold paper is in use) or as an Eject (if single sheets are in use).

- No vertical active position adjustment occurs on the receipt of Select Vertical Pitch ([DECVERP](#cmd-decverp)).

Table 7–5 lists the parameter values for a small selection of page lengths as a function of vertical pitch.

<a id="page-7-49"></a>

<a id="table-7-5"></a>
**Table 7–5: Page Length Parameters** ([PDF page 7–49](../PPLV2PMB.PDF#page=137))

|  |  |  |  |  |  |  |  |
|---|---|---|---|---|---|---|---|
|  |  |  |  | **Lines per Inch** |  |  |  |
| **Length in** |  |  |  |  |  |  |  |
| **Inches** | **2** | **3** | **4** | **Lines per Page** | **6** | **8** | **12** |

11.0/3 N/A 11 N/A 22 N/A 44

8.5/2 N/A N/A 17 N/A 34 51 8.5 17 N/A 34 51 68 102

11.0 22 33 44 66 88 132 14.0 28 42 56 84 112 168 21.0 42 63 84 126 168 252

Where N/A is indicated, the length is not selectable while the indicated vertical pitch is in effect. If it is selected using another vertical pitch and a subsequent pitch change occurs, page lengths of a nonintegral number of lines may result. Page wrap occurs after the last whole line.

The page length limits the range of possible settings for the Set Top and Bottom Margins ([DECSTBM](#cmd-decstbm)) command.

### Side Effects

The device resets the top margin to 1 and the bottom margin to the page length.

See also the discussion of no forms mode, above.

### Error Handling

If the Pn parameter is greater than the physical sheet length, the device sets the logical page length to the physical sheet length. See also [Section 3.4](chapter-3-page-coordinate-system.md#s-3-4).

### Notes to Software

Use DECSLPP only at the top of a new page.

<a id="page-7-50"></a>

<a id="cmd-decslrm"></a>
## DECSLRM — Set Left and Right Margins

Sets the horizontal margins.

**Source:** Application **Destination:** Levels 2, 3

### Format

```
CSI Pn1 ;  Pn2  s
9/11 *** 3/11 *** 7/3
```

### Description

Pn1 is a decimal value that specifies the left margin position.

| Pn1 | Meaning |
|---|---|
| 0 | Leave margin unchanged. |
| *n* | Set left margin to *n* columns. |
| Pn2 is a decimal value that specifies the right margin position. |  |
| **Pn2** | **Meaning** |
| 0 | Leave margin unchanged. |
| *n* | Set right margin to *n* columns. |

The left margin is an imaginary line running down the left-hand side of the leftmost column. The right margin is an imaginary line running down the right-hand side of the rightmost column. Since the active position is an imaginary line running down the *left* of the character cell, it is possible to set the left margin and the right margin on the same column. The result is one column per line.

The device sets the margins relative to the page origin, as set by Horizontal Page Width Alignment ([DECHPWA](#cmd-dechpwa)). Changing the page origin causes the margins to be reset.

Changing right and left margins does not affect horizontal tab stops. The active position is affected only if it is outside the new margins. See Error Handling.

<a id="page-7-51"></a>

Select Horizontal Pitch ([DECSHORP](#cmd-decshorp)) affects margin settings. See DECSHORP. [DECHPWA](#cmd-dechpwa) affects the positions of the left and right margins in relation to the paper edge. See DECHPWA.

### Error Handling

If the active position is less than the new left margin, the device sets the active position to the new left margin.

If the active position is greater than the new right margin, the device sets the Right Margin Flag. See [Section 3.3.2](chapter-3-page-coordinate-system.md#s-3-3-2).

If Pn2 is to the right of the right edge of the physical sheet, the device sets Pn2 to the right edge of the physical sheet. See also [Section 3.4](chapter-3-page-coordinate-system.md#s-3-4).

If Pn1 is greater than Pn2, or Pn1 is to the right of the right edge of the physical sheet, the device ignores the command.

For any additional information on any minimum distance between vertical margins for a particular device, refer to the *Digital ANSI-Compliant Printing Protocol Level 2 Programming Supplement*.

### Notes to Software

Margins can be changed or reset as a side effect of other actions.

DECSLRM should be used only on a new page.

<a id="page-7-52"></a>

<a id="cmd-decstbm"></a>
## DECSTBM — Set Top and Bottom Margins

Sets the vertical margins.

**Source:** Application **Destination:** Levels 2, 3

### Format

```
CSI Pn1 ;   Pn2  r
9/11 *** 3/11 *** 7/2
```

### Description

Pn1 is a decimal value that specifies the top margin position.

| Pn1 | Meaning |
|---|---|
| 0 | Leave margin unchanged. |
| *n* | Set top margin to *n* lines. |

Pn2 is a decimal value that specifies the bottom margin position.

| Pn2 | Meaning |
|---|---|
| 0 | Leave margin unchanged. |
| *n* | Set bottom margin to *n* lines. |

The device images only within the top and bottom margins, with the following exceptions:

- Partial Line Down (PLD) may print part of a character below the bottom margin.

- Partial Line Up (PLU) may print part of a character above the top margin.

- If the margins are less than one character height apart, text may exceed the bottom margin.

Changing the top and bottom margins does not affect vertical tab stops. The active position is affected only if it is outside the new margins. See Error Handling.

Set Lines per Physical Page ([DECSLPP](#cmd-decslpp)) affects margin settings.

<a id="page-7-53"></a>

After the top and bottom margins are set, if the vertical pitch is changed (Set Vertical Pitch—[DECVERP](#cmd-decverp)), the physical positions of the top and bottom margins are not cleared but may change by a small amount so that they are still on grid. See DECVERP.

See [Section 3.5](chapter-3-page-coordinate-system.md#s-3-5) for a description of the interactions between PLU and PLD and the top and bottom margins.

### Error Handling

If the active position is above the new top margin, the device sets the active position to the new top margin.

If the active position is below the new bottom margin, the device performs a Form Feed (FF).

If Pn2 is greater than the logical page length, the device sets the bottom margin to the bottom of the logical page.

If Pn1 is greater than Pn2, or Pn1 is greater than the logical page length, the device ignores the command.

For additional information on any minimum distance between vertical margins for a particular device, refer to the Programming Supplement.

### Notes to Software

Margins can be changed or reset as a side effect of other actions.

DECSTBM should be used only on a new page.

<a id="page-7-54"></a>

<a id="cmd-decstr"></a>
## DECSTR — Soft Terminal Reset

Resets the device to the initial state values. Also returns to DEC PPL2 regardless of the power-up protocol selected.

**Source:** Application, Symbiont **Destination:** Levels 1, 2, 3

### Format

```
CSI ! p
```

`9/11 2/1 7/0`

### Description

The device sets all the initial state values listed in the Programming Supplement to the conditions in the ''DECSTR'' column of the Initial State Values table.

The device does not run self-test, change the current communication settings, or clear the input buffer.

### Side Effects

The device performs a conditional Form Feed. See [Section 3.8](chapter-3-page-coordinate-system.md#s-3-8).

See Select Other Coding System ([SOCS](#cmd-socs)) when an alternate protocol is in use.

<a id="page-7-55"></a>

<a id="cmd-decsvts"></a>
## DECSVTS — Set Vertical Tab Stops

Adds one or more tab stops to the vertical tab table.

**Source:** Application **Destination:** Level 2

### Format

```
CSI  Pn   ;    . . . ;   Pn   v
9/11 ***  3/11 . . . 3/11 *** 7/6
```

### Description

Pn is the line number on which to set the tab stop. Each Pn parameter is a selected vertical tab stop. A maximum of 16 tab stops can be selected in one command. The device can receive Pn parameters in any order; it sorts them and places them into the tab table.

The device sets tab stops relative to the page origin, not to the top margin. Changing the top margin does not change the position of tab stops. Changing the pitch with Set Vertical Pitch ([DECVERP](#cmd-decverp)) modifies tab positions to keep the number of lines between tab stops constant.

The device allows at least one tab per line along the longest paper supported at the smallest line spacing. See the Programming Supplement for maximum values.

Tab stops can be set outside the current margins; however, the device does not use tab stops beyond the bottom margin.

### Error Handling

If the device receives more than 16 tab stops, it sets the first 16 and ignores the rest. If the same tab stop is sent more than once, the device sets the tab stop once. The device ignores a command sent without tab stop parameters.

<a id="page-7-56"></a>

<a id="cmd-dectc1"></a>
## DECTC1 — Truncate C1 Control Characters

Instructs the device to truncate the high-order bit of 8-bit C1 control characters.

**Source:** Symbiont **Destination:** Level 2, 3

### Format

```
ESC SP 6
```

`1/11 2/0 3/6`

### Description

For all subsequent characters, the device processes received 2-character sequences as shown in the ''7-Bit Equivalent Sequence'' column of Table 2–1. If 8-bit C1 control characters are received, it drops the eighth bit and processes the character as a C0 character.

This sequence is processed in sequence with all other data. Therefore, it is recommended that software send this sequence before all other commands to prevent confusion.

See also Accept C1 Control Characters ([DECAC1](#cmd-decac1)) in this chapter.

<a id="page-7-57"></a>

<a id="cmd-decupm"></a>
## DECUPM — Unidirectional Print Mode

Designates the direction of printhead motion.

**Source:** Application **Destination:** Levels 1, 2

### Format

```
CSI  ?   4   1  h      Set: selects unidirectional printing.
```

`9/11 3/15 3/4 3/1 6/8`

```
CSI ?    4   1  l      Reset: selects bidirectional printing.
```

`9/11 3/15 3/4 3/1 6/12`

### Description

Either unidirectional printing or bidirectional printing can be selected.

With DECUPM set, printing occurs only when the printhead is moving from left to right. This provides more accurate horizontal positioning on some devices. With DECUPM reset, the device prints from right to left as well as from left to right. This optimizes printing speed.

The device always prints sixel graphics and some text attributes in unidirectional print mode, regardless of the setting of DECUPM.

See [Section 2.5.2.3](chapter-2-character-processing.md#s-2-5-2-3) for details about parsing this command with multiple parameters.

<a id="page-7-58"></a>

<a id="cmd-decverp"></a>
## DECVERP — Set Vertical Pitch

Selects line spacing.

**Source:** Application **Destination:** Levels 1, 2<sup>1</sup>

<sup>1</sup> Metric line spacing parameters are an extension to the protocol.

### Format

```
CSI Ps z
9/11 *** 7/10
```

### Description

The DECVERP command determines the number of lines/inch (pitch) that the device uses. This establishes the Vertical Advance Increment (VAI). Changing the vertical pitch changes the white space between lines, not the size of the character. If the number of lines/inch is increased, the amount of white space between the lines is decreased.

The selective parameter values for DECVERP are as follows:

<a id="page-7-59"></a>

| Ps |  | VAI |  | Pitch |  |
|---|---|---|---|---|---|
| 0 |  | 1200 centipoints |  | 6 lines/inch |  |
| 1 |  | 1200 centipoints |  | 6 lines/inch |  |
| 2 |  | 900 centipoints |  | 8 lines/inch |  |
| 3 |  | 600 centipoints |  | 12 lines/inch |  |
| 4 |  | 3600 centipoints |  | 2 lines/inch |  |
| 5 |  | 2400 centipoints |  | 3 lines/inch |  |
| 6 |  | 1800 centipoints |  | 4 lines/inch |  |
| 10 |  | Same as Ps = 1 |  |  |  |
| 11 |  | Same as Ps = 1 |  |  |  |
| 12 | **Ps** 13 14 15 16 21<sup>1</sup> 22<sup>1</sup> 23<sup>1</sup> 31<sup>1</sup> 32<sup>1</sup> 33<sup>1</sup> | Same as Ps = 2 | **VAI**<br>Same as Ps = 3 Same as Ps = 4 Same as Ps = 5 Same as Ps = 6 Same as Ps = 21 Same as Ps = 22 Same as Ps = 23 |  | **Pitch**<br>4 lines/centimeter 2 lines/centimeter 1 line/centimeter |

<sup>1</sup> Metric line spacing parameters are an extension to the protocol and may not be supported in all devices. See the Programming Supplement.

There may be device limitations on pitch based on resolution restrictions. These usually affect only the metric line spacing parameters. See the discussion of resolution in the Programming Supplement for supported pitches.

The exact vertical pitch produced for parameters 11–16 is device dependent. The result is defined as lines/page on the printable area defined for portrait printing on A-sized paper for that device. Although this is always defined as a given vertical pitch on level 2 devices, it can vary on certain level 3 devices.

### Side Effects

DECVERP does not change the active position. However, before processing the next vertical motion command, the active line advances a minimum amount to be on the new line grid.

Unlike the action of Set Horizontal Pitch ([DECSHORP](#cmd-decshorp)) on the horizontal margins, top and bottom margins are not cleared, but are advanced to be on grid using the same algorithm described for the active position.

**Note**

Application software should not depend on this functionality. Application software should always select new top and bottom margins after changing the vertical pitch.

<a id="page-7-60"></a>

Vertical tab stops are adjusted in order to retain a constant number of lines between vertical tabs. For example, if a vertical tab stop is set at 12 lines with a vertical pitch of 6 lines/inch, the tab stop stored is 2 inches from the origin. But if a DECVERP command changes the pitch to 12 lines/inch, the tab stop moves to 1 inch from the origin in order to retain 12 lines between the origin and the tab stop.

The DECVERP command does not change the page length.

### Error Handling

If the vertical pitch is set greater than the page length, the device images one line/page. See [Section 3.3.4](chapter-3-page-coordinate-system.md#s-3-3-4).

If Ps is invalid, the command is ignored.

<a id="page-7-61"></a>

<a id="cmd-decvts"></a>
## DECVTS — Vertical Tab Set

Executes Vertical Tab Set (VTS).

**Source:** Application **Destination:** Level 2 (deprecated command)

### Format

```
ESC  3
1/11 3/3
```

### Description

See VTS in [Chapter 6](chapter-6-control-characters.md).

### Notes to Software

This command is included for backwards compatibility with older devices. Conforming software should not use this command.

<a id="page-7-62"></a>

<a id="cmd-dsr"></a>
## DSR — Device Status Request

Requests error status.

**Source:** Symbiont **Destination:** Levels 1, 2, 3

### Format

```
CSI Ps n
9/11 *** 6/14
```

### Description

In response to a DSR command, the device sends a single brief or extended status report. If you enable unsolicited reports, the device sends additional reports whenever any reportable status condition changes state or an error event occurs.

The device processes the DSR request immediately upon receipt, asyn-chronously to the rest of the data stream. This allows the device to respond to the request when an error has halted the printing process and the input buffer is full.

The selective parameters for the Device Status Request command are as follows:

| Ps | Selection |
|---|---|
| 0 or 5 | Sends an extended status report. |
| ?1 | Disables all unsolicited status reports. |
| ?2 | Enables brief unsolicited status reports, sends extended status report. |
| ?3 | Enables extended unsolicited status reports, sends extended status report. |

The host sends the Device Status Request command to request a status report of detected errors. There are two types of reports: extended and brief. The brief report sends a simple ''error'' or ''no error'' indication. The extended report sends this indication as well as a list of more specific error codes.

The number of DSR requests the device can process is limited only by the transmission time of each report.

<a id="page-7-63"></a>

### Error Handling

If Ps has a value other than those shown, the device ignores the entire command. is not necessary to parse multiple parameters. If multiple parameters are received, it is acceptable for the device not to recognize the command.

### Notes to Software

Do not use multiple parameters when sending DSR.

<a id="page-7-64"></a>

<a id="cmd-dsr-2"></a>
## DSR — Device Status Report

Reports error status. The device sends this report:

- In response to certain error conditions (if unsolicited reports are enabled)

- In response to a Device Status Request (DSR) with Ps = 0, 5, ?2, or ?3

**Source:** Device **Destination:** Symbiont

### Brief Report Format

```
ESC [  Ps  n
1/11 5/11 *** 6/14
```

### Extended Report Format

Brief report followed by:

```
ESC [ Pn1 ;    Pn2 ;     . . . ;  Pnn  n
1/11 5/11 *** 3/11 *** 3/11 . . . 3/11 *** 6/14
```

### Brief Report Description

The brief report parameters are as follows:

| Ps | Meaning |
|---|---|
| 0 | No errors. |
| 3 | Error. |

### Extended Report Description

Each Pn value is an error code of up to three digits. The error codes are listed in the Programming Supplement.

Each error code is classified as a **state** (the error is cleared internally when the error condition is corrected) or an **event** (the error is cleared internally when the error condition is reported). These classifications are listed in the Programming Supplement.

<a id="page-7-65"></a>

### Notes

If unsolicited reports are enabled, errors are reported as they occur.

If no errors occurred, the device returns a generic ''no error'' code. The extended ''no error'' indication varies depending on the configuration, for example, the presence or absence of a sheet feeder.

If an **event error** occurs when unsolicited reports are disabled, the event is stored, then is reported and cleared on the next request. If a **state error** occurs when unsolicited reports are disabled, an error report is generated on the next request only if the error condition still exists — for example, the cover is open or the device is off line.

If unsolicited reports are enabled and an event occurs that normally causes the device to go off line, the device transmits a report before going off line.

The device sends parameters in ascending order, except for the ''First Report Since Initialization'' parameter (if any), which is always sent first. However, software should accept the parameters in any order.

<a id="page-7-66"></a>

<a id="cmd-hpa"></a>
## HPA — Horizontal Position Absolute

Moves to a new active horizontal position. Motion occurs either to the right or to the left.

**Source:** Application **Destination:** Levels 2, 3

### Format

```
CSI Pn `
9/11 *** 6/0
```

### Description

Select Pn as follows:

| Pn | Meaning |
|---|---|
| 0 | Interpreted as 1. |
| *n* | Position to move to. |
| The device sets the active horizontal position to column Pn. |  |

See [Section 3.3](chapter-3-page-coordinate-system.md#s-3-3) for interactions with the coordinate system bounds.

When lining attributes are invoked by Select Graphic Rendition ([SGR](#cmd-sgr)), HPA underlines, double underlines, overlines, or strikes through from the current position to the target position.

### Side Effects

The device clears the Right Margin Flag if the HPA command causes the active position to move to the left of the right margin.

### Error Handling

If Pn is to the left of the Left Margin Position, the device sets the horizontal position to the Left Margin Position.

If Pn is to the right of the Right Margin Position, the device sets the horizontal position equal to the Right Margin Position and sets the Right Margin Flag. See [Section 3.3.2](chapter-3-page-coordinate-system.md#s-3-3-2) for more information.

<a id="page-7-67"></a>

<a id="cmd-hpr"></a>
## HPR — Horizontal Position Relative

Moves the active position to the right a specified number of columns.

**Source:** Application **Destination:** Levels 2, 3

### Format

```
CSI  Pn   a
9/11 ***  6/1
```

### Description

Select Pn as follows:

| Pn | Meaning |
|---|---|
| 0 | Interpreted as 1. |
| *n* | Number of characters. |

When lining attributes are invoked by Select Graphic Rendition ([SGR](#cmd-sgr)), HPR underlines, double underlines, overlines, or strikes through text from the current position to the target position.

### Error Handling

If the resulting position would be to the right of the Right Margin Position, the device sets the horizontal position equal to the Right Margin Position and sets the Right Margin Flag. See [Section 3.3.2](chapter-3-page-coordinate-system.md#s-3-3-2) for more information.

When the Right Margin Flag is set, the command is ignored.

<a id="page-7-68"></a>

<a id="cmd-lnm"></a>
## LNM — Line Feed/New Line Mode

Instructs the device whether to perform a Carriage Return (CR) upon receipt of a Line Feed (LF).

**Source:** Symbiont **Destination:** Levels 2, 3

### Format

```
CSI 2 0  h            Set — LF acts as New Line.
```

`9/11 3/2 3/0 6/8`

```
CSI 2 0  l            Reset — LF acts as Line Feed.
```

`9/11 3/2 3/0 6/12`

### Description

If LNM is set and a Line Feed is received, the active position advances to the left margin of the next line. If LNM is reset and a Line Feed is received, the active position advances to the same horizontal position on the next line.

See [Section 2.5.2.3](chapter-2-character-processing.md#s-2-5-2-3) for details about parsing this command with multiple parameters.

<a id="page-7-69"></a>

<a id="cmd-ls-ls-r-ss"></a>
## LS*/LS*R/SS* — Locking and Single Shifts

These sequences invoke the G0–G3 character sets into GL or GR.

**Source:** Application **Destination:** Levels 1, 2, 3

### Format

The locking shift and single shift sequences are as follows:

<a id="page-7-70"></a>

| Name | Mnemonic | Sequence | Function |
|---|---|---|---|
| Single Shift 2 | SS2 | ESC N 1/11 4/14 | Temporarily invokes character set G2 into GL to print one character. |
| Single Shift 3 | SS3 | ESC O 1/11 4/15 | Temporarily invokes character set G3 into GL to print one character. |
| Shift Out | SO | SO 0/14 | See Locking Shift 1. |
| Shift In | SI | SI 0/15 | See Locking Shift 0. |
| Locking Shift | LS0 | SI | G0 becomes the active GL character |
| 0 |  | 0/15 | set. |
| Locking Shift | LS1 | SO | G1 becomes the active GL character |
| 1 |  | 0/14 | set. |
| Locking Shift | LS2 | ESC n | G2 becomes the active GL character |
| 2 |  | 1/11 6/14 | set. |
| Locking Shift | LS3 | ESC o | G3 becomes the active GL character |
| 3 |  | 1/11 6/15 | set. |
| Locking Shift | LS1R | ESC ~ | G1 becomes the active GR |
| 1 Right |  | 1/11 7/14 | character set. |
| Locking Shift | LS2R | ESC } | G2 becomes the active GR |
| 2 Right |  | 1/11 7/13 | character set. |
| Locking Shift | LS3R | ESC \| | G3 becomes the active GR |
| 3 Right |  | 1/11 7/12 | character set. |
| There is no LS0R. |  |  |  |

### Description

See [Section 2.2.1](chapter-2-character-processing.md#s-2-2-1) for more information on designating and invoking character sets.

The effect of a single shift (SS2 or SS3) continues only for the first printable GL character that follows the single shift sequence. See [Section 2.5.4](chapter-2-character-processing.md#s-2-5-4) for special processing of intervening characters.

The effect of a locking shift (LS0, LS1, LS2, LS3, LS1R, LS2R, or LS3R) continues indefinitely; that is, until another locking shift changes the effect, or until reset or power down.

<a id="page-7-71"></a>

<a id="cmd-ris"></a>
## RIS — Reset to Initial State

Executes Soft Terminal Reset ([DECSTR](#cmd-decstr)).

**Source:** Symbiont **Destination:** Levels 1, 2, 3

### Format

```
ESC  c
1/11 6/3
```

### Description

See [DECSTR](#cmd-decstr).

### Notes to Software

This command is included for backwards compatibility with older devices. Conforming software should not use this command.

ESC c is reserved for other uses in some emulation modes.

<a id="page-7-72"></a>

<a id="cmd-rocs"></a>
## ROCS — Return from Other Coding System

Returns to DEC PPL2 from an alternate protocol emulation mode.

**Source:** Symbiont **Destination:** Levels 2, 3 Exception

### Format

```
ESC %  @
1/11 2/5 4/0
```

### Description

This command causes the device to return to DEC PPL2. If switching protocols, the device also returns to power-up defaults. See the Initial State Values table in the Programming Supplement. Defaults are not applied if this command is received while already in DEC PPL2.

### Restrictions

If received during an emulation binary transmission mode, the command is processed as binary data and does not return the device to DEC PPL2.

Immediately after receiving the exit command, the device may still be in an emulation mode processing buffered data. Asynchronous processing (such as Device Status Report—[DSR](#cmd-dsr)) may not function properly. In order to compensate for this restriction, send a Device Attributes ([DA](#cmd-da)) request command after sending the ROCS command. The reply to the DA indicates that the device has entered DEC mode and is ready to accept DEC PPL2 commands.

While in an emulation mode, ROCS must be coded exactly as delineated above.

Some devices do not support emulation modes. See the Programming Supplement for a list of supported protocols.

### Notes to Software

Since ROCS does not reset the device unless received in an emulation protocol, symbionts wishing to return the device to a known state between jobs should follow ROCS with Select Conformance Level ([DECSCL](#cmd-decscl)).

<a id="page-7-73"></a>

<a id="cmd-scs"></a>
## SCS — Select Character Set

Designates a graphic character set into G0, G1, G2, or G3.

**Source:** Application **Destination:** Levels 1, 2, 3

### Format

```
ESC  I1  I2 . . . In F
1/11 (See Description)
```

### Description

I1 is an intermediate character selected from Table 7–6.

<a id="table-7-6"></a>
**Table 7–6: SCS Intermediate Characters** ([PDF page 7–73](../PPLV2PMB.PDF#page=161))

| I1 Character |  | Code | Invoke into Gset |
|---|---|---|---|
|   |  |  |  |
| **94-Character Sets** |  |  |  |
| ( | Left parenthesis | 2/8 | G0 |
| ) | Right parenthesis | 2/9 | G1 |
| * | Asterisk | 2/10 | G2 |
| + | Plus sign | 2/11 | G3 |
| **96-Character Sets** | Minus sign | 2/13 | G1 |
| . | Period | 2/14 | G2 |
| / | Slash | 2/15 | G3 |

Table 7–7 lists the character set designating characters. See [Appendix A](appendix-a-character-sets.md) for a description of the character sets. These character sets are selected using the identifier as F or I2 F in the SCS sequence. If the font file is a downline loaded font or cartridge font, use the designator provided with the font file.

<a id="page-7-74"></a>

<a id="table-7-7"></a>
**Table 7–7: SCS Intermediate (I2) and Final Characters** ([PDF page 7–74](../PPLV2PMB.PDF#page=162))

| Character Set | I2 F Designator Characters | Code |
|---|---|---|
| **94-Character Sets** |  |  |
| British | A | 4/1 |
| ASCII | B | 4/2 |
| DEC Dutch | 4 | 3/4 |
| DEC Finnish | 5 | 3/5 |
| French | R | 5/2 |
| DEC French-Canadian | 9 | 3/9 |
| German | K | 4/11 |
| DEC Hebrew Supplemental | "4 | 2/2, 3/4 |
| DEC 7-Bit Hebrew | %= | 2/5, 3/13 |
| ISO Italian | Y | 5/9 |
| Legal | %4 | 2/5, 3/4 |
| JIS Katakana | I | 4/9 |
| JIS Roman | J | 4/10 |
| DEC Norwegian/Danish | 6 | 3/6 |
| ISO Spanish | Z | 5/10 |
| DEC Swedish | 7 | 3/7 |
| DEC Swiss | = | 3/13 |
| Norwegian/Danish | ` | 6/0 |
| DEC Supplemental | %5 | 2/5, 3/5 |
| DEC Technical | > | 3/14 |
| DEC Special Graphics | 0 | 3/0 |
| DEC Portuguese | %6 | 2/5, 3/6 |
| DEC 7-Bit Turkish | %2 | 2/5, 3/2 |
| DEC 8-Bit Turkish Supplemental | %0 | 2/5, 3/0 |
| DEC Greek Supplemental | "? | 2/2, 3/15 |
| User Preference Supplemental | <<sup>1</sup> | 3/12 |

<sup>1</sup> For compatibility with older devices, set the User Preference Supplemental character set to the DEC Supplemental character set. This is a 94-character set.

<a id="page-7-75"></a>

**Table 7–7 (Cont.): SCS Intermediate (I2) and Final Characters** ([PDF page 7–75](../PPLV2PMB.PDF#page=163))

| Character Set | I2 F Designator Characters | Code |
|---|---|---|
| Downloaded character set | SP @<sup>2</sup> | 2/0, 4/0 |
| **96-Character Sets** |  |  |
| ISO Latin-1 Supplemental | A | 4/1 |
| ISO Latin-2 Supplemental | B | 4/2 |
| ISO Latin-Greek Supplemental | F | 4/6 |
| ISO Latin-Hebrew Supplemental | H | 4/8 |
| ISO Latin-Cyrillic Supplemental | L | 4/12 |
| ISO Latin-5 Supplemental | M | 4/13 |
| User Preference Supplemental | <<sup>1</sup> | 3/12 |
| Downloaded character set | SP @<sup>2</sup> | 2/0, 4/0 |

<sup>1</sup> For compatibility with older devices, set the User Preference Supplemental character set to the DEC Supplemental character set. This is a 94-character set. <sup>2</sup> This designator is recommended for use with downloaded character sets that are not described by any of the above designators, or by any international standard. Whether you use this or any other designator to select a downloaded font, it must match the designator assigned to the downloaded font file by the Select Character Set (Dscs) parameter of the Download Font ([DECDLD](#cmd-decdld)) control string. See DECDLD.

The SCS sequences in Table 7–8 select Digital character sets as fallbacks, if the requested set is not present. Since Digital reserves the right to redefine these sequences in the future to conform to ISO standards, it is recommended that conforming software not use these sequences but instead use the Digital escape sequences in Table 7–7 to select these sets.

<a id="table-7-8"></a>
**Table 7–8: SCS Final Characters for Fallback Character Sets** ([PDF page 7–75](../PPLV2PMB.PDF#page=163))

<a id="page-7-76"></a>

| Character Set | F Designator Character | Code |
|---|---|---|
| Fall back to DEC Finnish | C | 4/3 |
| Fall back to DEC French Canadian | Q | 8/1 |
| Fall back to DEC Norwegian/Danish | E | 4/5 |
| Fall back to DEC Swedish | H | 4/8 |

### Error Handling

Do not invoke a 96-character set into GL. This is considered an error condition.

A 94-character downloaded character set can only be selected using 94-character set selection sequences. If a 96-character set selection sequence is used, it selects the corresponding 96-character set. If no 96-character set with that designator is available, a character set fault results. The converse is also true. See [Section 4.4.3](chapter-4-fonts.md#s-4-4-3) for more information.

<a id="page-7-77"></a>

<a id="cmd-sgr"></a>
## SGR — Select Graphic Rendition - Selecting Attributes

Selects printing attributes, including lining functions, superscript and subscript functions, and emphasis functions. Also selects text color.

**Source:** Application **Destination:** Levels 1, 2, 3<sup>1</sup>

<sup>1</sup> Color parameters are an extension to the protocol.

### Format

```
CSI  Ps ;    . . . ;   Ps m          Selects standard attributes.
9/11 *** 3/11 . . . 3/11 *** 6/13
```

### Description

Select an attribute using standard SGR parameters as follows:

| Ps | Action |
|---|---|
| 0 | Turn off all attributes, standard and private. |
| 1 | Turn on bold. |
| 3 | Turn on slant. |
| 4 | Turn on underline, turn off double underline. |
| 9 | Turn on strike-through. |
| 21 | Turn on double underline, turn off underline. |
| 22 | Turn off bold. |
| 23 | Turn off slant. |
| 24 | Turn off underline and double underline. |
| 29 | Turn off strike-through. |
| 30<sup>1</sup> | Print text in black. |
| 31<sup>1</sup> | Print text in red. |
| 32<sup>1</sup> | Print text in green. |
| 33<sup>1</sup> | Print text in yellow. |
| 34<sup>1</sup> | Print text in blue. |

<sup>1</sup> Color text parameters are an extension to the protocol and may not be supported in all devices. See the Programming Supplement.

<a id="page-7-78"></a>

| Ps | Action |
|---|---|
| 35<sup>1</sup> | Print text in magenta. |
| 36<sup>1</sup> | Print text in cyan. |
| 37<sup>1</sup> | Print text in ''white'' (transparent, no printing). |
| 39<sup>1</sup> | Print text in default color (black). |
| 53 | Turn on overline. |
| 55 | Turn off overline. |

<sup>1</sup> Color text parameters are an extension to the protocol and may not be supported in all devices. See the Programming Supplement.

Select an attribute using Digital private SGR parameters as follows:

| Ps | Action |
|---|---|
| ?0 | Turn off all private attributes (deprecated parameter). |
| ?4 | Turn on superscript, turn off subscript. |
| ?5 | Turn on subscript, turn off superscript. |
| ?6 | Turn on overline (deprecated parameter). |
| ?24 | Turn off superscript and subscript. |
| ?26 | Turn off overline (deprecated parameter). |

### Notes to Software

The parameter ?0 is provided for backwards compatibility with older devices. Conforming software should not use this parameter. Use parameter 0 instead.

The parameters ?6 and ?26 are provided for backwards compatibility with older devices. Conforming software should not use these parameters. Use parameters 53 and 55 instead.

### Using SGR to Select Character Attributes

You can send more than one parameter at a time, separated with semicolons. Do not mix standard and private parameters in one command. See Section 2.5.2.2 for more information.

The device uses the selected attribute across line and page boundaries.

<a id="page-7-79"></a>

### Lining Attributes

Underline, double underline, overline, and strike-through attributes affect all printable characters in the data stream, as well as:

- Space (SP)

- Horizontal Position Relative ([HPR](#cmd-hpr))

- Horizontal Position Absolute ([HPA](#cmd-hpa))

Tabs are not affected.

Legal documents often use the strike-through attribute to indicate words deleted from a previous version of the document. The device draws a line through the marked characters, in the same manner as underline.

All lining attributes are contiguous relative to the baseline of the entire line, even when used on superscript or subscript text. This applies to SGR superscript and subscript only, not to Partial Line Up (PLU) or Partial Line Down (PLD). Do not use lining attributes with PLU and PLD. The result may differ depending on the device.

Some devices do not perform lining attributes on **full cell** characters. A full cell character is one that is too large to be printed in one pass of the printhead.

### Superscript and Subscript Attributes

If superscript or subscript is requested, the device generates half-height characters algorithmically. The device aligns the top of the superscript character with the top of the normal character cell and the bottom of the subscript character with the bottom of the normal (not full) character cell.

Line feed distance and active position are not affected by superscript or subscript.

Superscripts and subscripts cannot be nested.

### Emphasis Attributes

If bold printing is selected, the device uses an algorithm to produce darker characters. Lining attributes that are selected in conjunction with bold are printed at the normal weight — only the characters are emphasized.

When slant printing is selected, the characters are algorithmically slanted. See the Programming Supplement for more information about built-in algorithmic transformations and the slant algorithm.

<a id="page-7-80"></a>

Wrapping algorithms apply to the unmodified character. Characters that have only the modified part extending outside the margins do not wrap.

Some devices do not slant full cell characters.

<a id="page-7-81"></a>

<a id="cmd-sgr-2"></a>
## SGR — Select Graphic Rendition - Selecting Fonts

Selects a typestyle for printing.

**Source:** Application **Destination:** Level 2, 3

### Format

```
CSI  Ps m
```

`9/11 *** 6/13`

### Description

Select a typestyle using SGR parameters as follows:

| Ps | Selection |
|---|---|
| 10–19 | Select typestyle as predefined, using precedence order given in [Section 4.4.1](chapter-4-fonts.md#s-4-4-1). |

Each cartridge typestyle and downloaded font file has a preassigned SGR number. See the Programming Supplement for the initial state values of SGR parameters.

The select font command can be used anywhere in the data stream. The selected typestyle remains in effect until either of the following occurs:

- The device receives another select font command (SGR 10–19).

- The device is reset or powered down.

A change in character set may result in a temporary change in font. See [Section 4.4.3](chapter-4-fonts.md#s-4-4-3) for more information on character set faults.

<a id="page-7-82"></a>

<a id="cmd-socs"></a>
## SOCS — Select Other Coding System

Selects an alternate protocol.

**Source:** Symbiont **Destination:** Levels 2, 3 Exception

### Format

```
ESC %   =             Select IBM Proprinter Emulation mode.
1/11 2/5 3/13
```

### Description

Subsequent data is coded according to the selected protocol.

When in an alternate coding system, the device ignores all DEC PPL2 sequences except the following:

| Coding | Sequence |
|---|---|
| ESC % @ | Return from Other Coding System ([ROCS](#cmd-rocs)) |
| ESC [ ! p | Soft Terminal Reset ([DECSTR](#cmd-decstr)) |
| ESC [ ? 5 8 l | IBM Proprinter Emulation Mode ([DECIPEM](#cmd-decipem)) reset only if in IBM Proprinter Emulation mode (deprecated function) |

These commands must be coded exactly as delineated above. DEC PPL2 rules regarding extra parameters may not apply. Do not use the 8-bit form of Control Sequence Introducer (CSI) in place of ESC [.

This command causes a reset of the selected emulation mode to its initial conditions. See the emulation mode specification for a list of the initial conditions.

When in emulation mode, the device does not save [DSR](#cmd-dsr) events for later reporting after returning to DEC mode.

Some devices do not support any emulation modes. See the Programming Supplement for a list of supported protocols.

<a id="page-7-83"></a>

<a id="cmd-tbc"></a>
## TBC — Tab Clear

Clears one or all horizontal or vertical tab stops.

**Source:** Application **Destination:** Levels 1, 2

### Format

```
CSI  Ps   ;    . . . ;   Ps   g
9/11 ***  3/11 . . . 3/11 *** 6/7
```

### Description

Select Ps as follows:

| Ps | Action |
|---|---|
| 0 | Clears one horizontal tab at active column. |
| 1 | Clears one vertical tab at active line. |
| 2 | Clears all horizontal tabs. |
| 3 | Clears all horizontal tabs. |
| 4 | Clears all vertical tabs. |

See also Horizontal Tab (HT) and Vertical Tab (VT) in [Chapter 6](chapter-6-control-characters.md).

### Error Handling

Unrecognized parameters are ignored.

If the absolute position is not on an even line grid, this command with a parameter of 1 clears a tab stop on the next even line grid in the forward direction.

<a id="page-7-84"></a>

<a id="cmd-vpa"></a>
## VPA — Vertical Position Absolute

Moves to a new active vertical position. The horizontal position is unchanged. The new position must be below the current position.

**Source:** Application **Destination:** Levels 2, 3

### Format

```
CSI Pn d
```

`9/11 *** 6/4`

### Description

Select Pn as follows:

| Pn | Meaning |
|---|---|
| 0 | Interpreted as 1. |
| *n* | Position to move to. |
| Set the active vertical position to line Pn. |  |

In no forms mode, VPA acts like a Line Feed, regardless of the value of Pn. See Set Lines per Physical Page ([DECSLPP](#cmd-decslpp)).

### Side Effects

VPA resets the PLU/PLD flag.

### Error Handling

See [Section 3.3](chapter-3-page-coordinate-system.md#s-3-3) for interactions with the coordinate system bounds.

<a id="page-7-85"></a>

<a id="cmd-vpr"></a>
## VPR — Vertical Position Relative

Moves the active vertical position down by the specified number of lines. The horizontal position does not change.

**Source:** Application **Destination:** Levels 2, 3

### Format

```
CSI  Pn e
```

`9/11 *** 6/5`

### Description

Select the VPR parameter as follows:

| Pn | Meaning |
|---|---|
| 0 | Interpreted as 1. |
| *n* | Number of lines. |

### Side Effects

In no forms mode, VPR is limited to 255 lines. See Set Lines per Physical Page ([DECSLPP](#cmd-decslpp)).

VPR resets the PLU/PLD count.

### Error Handling

See [Section 3.3](chapter-3-page-coordinate-system.md#s-3-3) for interactions with the coordinate system bounds.

<a id="page-7-86"></a>

## Command Summary

This section contains commands grouped alphabetically by their final characters.

- Table 7–9 lists ESC sequences.

- Table 7–10 lists control sequences.

- Table 7–11 lists DCS strings.

<a id="table-7-9"></a>
**Table 7–9: ESC Sequences Sorted by Final Character** ([PDF page 7–86](../PPLV2PMB.PDF#page=174))

<a id="page-7-87"></a>

|  |  |  |
|---|---|---|
| **Coding** | **Mnemonic** | **Name** |
| ESC I1 A | [SCS](#cmd-scs) | Select British or ISO Latin-1 Supplemental character set |
| ESC I1 B | [SCS](#cmd-scs) | Select ASCII character set |
| ESC I1 B | [SCS](#cmd-scs) | Select ISO Latin-2 Supplemental character set |
| ESC c | [RIS](#cmd-ris) | Reset to Initial State |
| ESC I1 C | [SCS](#cmd-scs) | Fall back to DEC Finnish character set |
| ESC I1 E | [SCS](#cmd-scs) | Fall back to DEC Norwegian/Danish character set |
| ESC I1 F | [SCS](#cmd-scs) | Select ISO Latin-Greek Supplemental character set |
| ESC SP F | S7C1T | Transmit C1 characters as ESC Fe<br>This sequence is ignored in all digital printers, and is not documented in this manual. |
| ESC SP G | S8C1T | Transmit C1 characters as C1<br>This sequence is ignored in all digital printers, and is not documented in this manual. |
| ESC I1 H | [SCS](#cmd-scs) | Select ISO Latin-Hebrew Supplemental or fall back to DEC Swedish character set |
| ESC I1 I | [SCS](#cmd-scs) | Select JIS Katakana character set |
| ESC I1 J | [SCS](#cmd-scs) | Select JIS Roman character set |
| ESC I1 K | [SCS](#cmd-scs) | Select German character set |
| ESC I1 L | [SCS](#cmd-scs) | Select ISO Latin-Cyrillic Supplemental character set |
| ESC SP L | [ASCEF](#cmd-ascef) | Announce ISO 4873 level 1 Subset of Code Extension Facilities |
| ESC I1 M | [SCS](#cmd-scs) | Select ISO Latin-5 Supplemental character set |
| ESC SP M | [ASCEF](#cmd-ascef) | Announce ISO 4873 level 2 Subset of Code Extension Facilities |

**Table 7–9 (Cont.): ESC Sequences Sorted by Final Character** ([PDF page 7–87](../PPLV2PMB.PDF#page=175))

<a id="page-7-88"></a>

|  |  |  |
|---|---|---|
| **Coding** | **Mnemonic** | **Name** |
| ESC n | LS2<br>(Listed under LS* /LS*R/SS*) | Locking Shift 2 |
| ESC SP N | [ASCEF](#cmd-ascef) | Announce ISO 4873 level 3 Subset of Code Extension Facilities |
| ESC o | LS3<br>(Listed under LS* /LS*R/SS*) | Locking Shift 3 |
| ESC O | SS3<br>(Listed under LS* /LS*R/SS*) | Single Shift 3 |
| ESC I1 Q | [SCS](#cmd-scs) | Fall back to DEC French-Canadian character set |
| ESC I1 R | [SCS](#cmd-scs) | Select French character set |
| ESC I1 Y | [SCS](#cmd-scs) | Select ISO Italian character set |
| ESC I1 Z | [SCS](#cmd-scs) | Select ISO Spanish character set |
| ESC I1 0 | [SCS](#cmd-scs) | Select DEC Special Graphics character set |
| ESC I1 % 0 | [SCS](#cmd-scs) | Select DEC 8-Bit Turkish Supplemental character set |
| ESC % SP 0 | [DECBAR](#cmd-decbar) | Start Bar Codes |
| ESC 1 | [DECHTS](#cmd-dechts) | Horizontal Tab Set |
| ESC 2 | [DECCAHT](#cmd-deccaht) | Clear All Horizontal Tabs |
| ESC I1 % 2 | [SCS](#cmd-scs) | Select DEC 7-Bit Turkish character set |
| ESC 3 | [DECVTS](#cmd-decvts) | Vertical Tab Set |
| ESC 4 | [DECCAVT](#cmd-deccavt) | Clear All Vertical Tabs |
| ESC I1 4 | [SCS](#cmd-scs) | Select DEC Dutch character set |
| ESC I1 " 4 | [SCS](#cmd-scs) | Select DEC Hebrew Supplemental character set |
| ESC I1 % 4 | [SCS](#cmd-scs) | Select Legal character set |
| ESC I1 5 | [SCS](#cmd-scs) | Select DEC Finnish character set |
| ESC I1 % 5 | [SCS](#cmd-scs) | Select DEC Supplemental character set |
| ESC SP 6 | [DECTC1](#cmd-dectc1) | Process C1 as C0 |
| ESC I1 6 | [SCS](#cmd-scs) | Select DEC Norwegian/Danish character set |
| ESC I1 % 6 | [SCS](#cmd-scs) | Select DEC Portuguese character set |
| ESC SP 7 | [DECAC1](#cmd-decac1) | Process C1 as C1 |

**Table 7–9 (Cont.): ESC Sequences Sorted by Final Character** ([PDF page 7–88](../PPLV2PMB.PDF#page=176))

|  |  |  |
|---|---|---|
| **Coding** | **Mnemonic** | **Name** |
| ESC I1 7 | [SCS](#cmd-scs) | Select DEC Swedish character set |
| ESC I1 9 | [SCS](#cmd-scs) | Select DEC French-Canadian character set |
| ESC I1 < | [SCS](#cmd-scs) | Select User Preference Supplemental character set |
| ESC % = | [SOCS](#cmd-socs) | Select IBM Proprinter Emulation mode. |
| ESC I1 = | [SCS](#cmd-scs) | Select DEC Swiss character set |
| ESC I1 % = | [SCS](#cmd-scs) | Select DEC 7-Bit Hebrew character set |
| ESC I1 > | [SCS](#cmd-scs) | Select DEC Technical character set |
| ESC I1 " ? | [SCS](#cmd-scs) | Select DEC Greek Supplemental character set |
| ESC % @ | [ROCS](#cmd-rocs) | Return from Other Coding System |
| ESC % @ | [DECBAR](#cmd-decbar) | Stop Bar Codes |
| ESC I1 ` | [SCS](#cmd-scs) | Select Norwegian/Danish character set |
| ESC \| | LS3R (Listed under LS* /LS*R/SS*) | Locking Shift 3 Right |
| ESC } | LS2R (Listed under LS* /LS*R/SS*) | Locking Shift 2 Right |
| ESC ~ | LS1R (Listed under LS* /LS*R/SS*) | Locking Shift 1 Right |

<a id="table-7-10"></a>
**Table 7–10: Control Sequences Sorted by Final Character** ([PDF page 7–88](../PPLV2PMB.PDF#page=176))

<a id="page-7-89"></a>

|  |  |  |
|---|---|---|
| **Coding** | **Mnemonic** | **Name** |
| CSI Ps c | [DA](#cmd-da) | Device Attributes |
| ESC [ ? Ps1 ; Ps2 ; . . . ; Psn c | [DAR](#cmd-dar) | Device Attributes Report |
| CSI > Ps c | [DA2](#cmd-da2) | Secondary Device Attributes |
| ESC [ > Ps1 ; Ps2 c | [DA2R](#cmd-da2r) | Secondary Device Attributes Report |
| CSI Pn d | [VPA](#cmd-vpa) | Vertical Position Absolute |
| CSI Pn e | VPR | Vertical Position Relative |
| CSI Ps ; . . . ; Ps g | [TBC](#cmd-tbc) | Tab Clear |

**Table 7–10 (Cont.): Control Sequences Sorted by Final Character** ([PDF page 7–89](../PPLV2PMB.PDF#page=177))

<a id="page-7-90"></a>

|  |  |  |
|---|---|---|
| **Coding** | **Mnemonic** | **Name** |
| CSI 3 h | [CRM](#cmd-crm) | Control Representation Mode (set) |
| CSI 20 h | [LNM](#cmd-lnm) | Line Feed/New Line Mode (set) |
| CSI ? 7 h | [DECAWM](#cmd-decawm) | Autowrap Mode (set) |
| CSI ? 40 h | [DECCRNLM](#cmd-deccrnlm) | Carriage Return/New Line Mode (set) |
| CSI ? 41 h | [DECUPM](#cmd-decupm) | Unidirectional Print Mode (set) |
| CSI ? 58 h | [DECIPEM](#cmd-decipem) | IBM Proprinter Emulation Mode (set) |
| CSI 3 l | [CRM](#cmd-crm) | Control Representation Mode (reset) |
| CSI 20 l | [LNM](#cmd-lnm) | Line Feed/New Line Mode (reset) |
| CSI ? 7 l | [DECAWM](#cmd-decawm) | Autowrap mode (reset) |
| CSI ? 40 l | [DECCRNLM](#cmd-deccrnlm) | Carriage Return /New Line Mode (reset) |
| CSI ? 41 l | [DECUPM](#cmd-decupm) | Unidirectional Print Mode (reset) |
| ESC [ ? 58 l | [DECIPEM](#cmd-decipem) | IBM Proprinter Emulation Mode (reset) |
| CSI Ps ; . . . ; Ps m | [SGR](#cmd-sgr) | Select Graphic Rendition |
| CSI Ps n | [DSR](#cmd-dsr) | Device Status Request |
| ESC [ Ps n | [DSR](#cmd-dsr) | Device Status Report |
| CSI Ps1 " p | [DECSCL](#cmd-decscl) | Select Conformance Level |
| CSI Pn ! p | [DECSTR](#cmd-decstr) | Soft Terminal Reset |
| CSI Ps1 ; Pn2 ; . . . ; Ps9 `'` q | [DECSBCA](#cmd-decsbca) | Select Bar Code Attributes |
| CSI Pn1 ; Pn2 r | [DECSTBM](#cmd-decstbm) | Set Top and Bottom Margins |
| CSI Pn1 ; Pn2 " s | [DECHPWA](#cmd-dechpwa) | Set Page Width Alignment |
| CSI Pn1 ; Pn2 s | [DECSLRM](#cmd-decslrm) | Set Left and Right Margins |
| CSI Pn t | [DECSLPP](#cmd-decslpp) | Set Lines per Physical Page |
| CSI Pn ; . . . ; Pn u | [DECSHTS](#cmd-decshts) | Set Horizontal Tab Stops |
| CSI Pn ; . . . ; Pn v | [DECSVTS](#cmd-decsvts) | Set Vertical Tab Stops |
| CSI Ps ! v | [DECASFC](#cmd-decasfc) | Automatic Sheet Feeder Control |
| CSI Ps w | [DECSHORP](#cmd-decshorp) | Set Horizontal Pitch |
| CSI Ps " z | [DECDEN](#cmd-decden) | Density Selection |
| CSI Ps z | [DECVERP](#cmd-decverp) | Set Vertical Pitch |
| CSI Pn ` | [HPA](#cmd-hpa) | Horizontal Position Absolute |

**Table 7–10 (Cont.): Control Sequences Sorted by Final Character** ([PDF page 7–90](../PPLV2PMB.PDF#page=178))

|  |  |  |
|---|---|---|
| **Coding** | **Mnemonic** | **Name** |
| CSI Ps " { | [DECRFS](#cmd-decrfs) | Request Font Status |

<a id="table-7-11"></a>
**Table 7–11: DCS Strings Sorted by Final Character** ([PDF page 7–90](../PPLV2PMB.PDF#page=178))

<a id="page-a-20"></a>

|  |  |  |
|---|---|---|
| **Coding** | **Mnemonic** | **Name** |
| DCS Ps ! u D . . . D ST | [DECAUPSS](#cmd-decaupss) | Assign User Preference Supplemental set |
| DCS Pfn ; Pcn ; Pe ; Pcmw ; Pss ; Pu ; Pcmh | [DECDLD](#cmd-decdld) | Download font |
| ; Pcss ; Psgr { D . . . D ST |  |  |
| ESC P 3 " { D . . . D ST | [DECFSR](#cmd-decfsr) | Cartridge Font Status Report |

---

[← 6 Control Characters](chapter-6-control-characters.md) · [Contents](README.md) · [Appendix A: Character Sets →](appendix-a-character-sets.md)
