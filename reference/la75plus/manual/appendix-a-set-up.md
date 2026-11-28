[← 7 Reference Information](chapter-7-reference-information.md) · [Contents](README.md) · [Appendix B: Printing Control Characters →](appendix-b-printing-control-characters.md)

# Appendix A: Set-up

<a id="page-a-1"></a>

<a id="s-a-1"></a>
## A.1 Set-up Mode

Set-up mode enables you to customize the printer for your specific use. This appendix contains a full list of the choices you can make for each feature of the printer.

To change any of the features, perform the following steps:

1. Load the fanfold paper

2. Enter the Set-up mode

3. Select the feature to be changed

4. Select the value needed.

5. When all changes have been made, exit Set-up mode to store the changes in the printer's memory.

Any changes you make are stored by the printer when you exit Set-up mode.

If power is switched Off before you exit Set-up mode, the changes you made will not be stored by the printer.

<a id="s-a-1-1"></a>
### A.1.1 List of Set-up Features and Values

The value of each set-up feature is changed by moving through the list of features until the desired feature is reached, and then moving through the list of available values for that feature until the desired value is reached. The list of features and their possible values is shown in the following tables. The values marked with an "*" indicate the factory setting when shipped.

<a id="page-a-2"></a>

<a id="table-a-1"></a>
**Table A–1: Set-up Features and Values - Common Features for both Dec and IBM protocols** ([PDF page A–2](../LA75EUG1.pdf#page=96))

| Number | Feature | Value | Meaning |
|---|---|---|---|
| Generic 1 | Protocol at Power-up |  |  |
|  |  | **1** | DEC |
|  |  | **2** | IBM Proprinter |
|  |  | **3** | Port Dependent (Serial=DEC, Parallel=IBM) * |
| Generic 2 | Form Length |  |  |
|  |  | **1** | 3 inches |
|  |  | **2** | 3.5 inches |
|  |  | **3** | 4 inches |
|  |  | **4** | 5.5 inches |
|  |  | **5** | 6 inches |
|  |  | **6** | 7 inches |
|  |  | **7** | 8 inches |
|  |  | **8** | 8.5 inches |
|  |  | **9** | 11 inches (A) * |
|  |  | **10** | 11 2/3 inches (A4) |
|  |  | **11** | 12 inches |
|  |  | **12** | 14 inches |
|  |  | **13** | 15 inches |
|  |  | **14** | (1/180"): xxxx 1 |

<sup>1</sup> The 14th listed form length is given in 1/180 inches, it is the active form length; that is ,the form length prior to entering Set-up mode. As a result it is the current value when entering Set-up mode.

<a id="page-a-3"></a>

**Table A–1 (Cont.): Set-up Features and Values - Common Features for both Dec and IBM protocols** ([PDF page A–3](../LA75EUG1.pdf#page=97))

<a id="page-a-4"></a>

| Number | Feature | Value | Meaning |
|---|---|---|---|
| Generic 3 | Vertical Pitch |  |  |
|  |  | **1** | 2 lines per inch |
|  |  | **2** | 3 lines per inch |
|  |  | **3** | 4 lines per inch |
|  |  | **4** | 6 lines per inch * |
|  |  | **5** | 8 lines per inch |
|  |  | **6** | 12 lines per inch |
|  |  | **7** | 1 line per cm |
|  |  | **8** | 2 lines per cm |
|  |  | **9** | 4 lines per cm |
| Generic 4 | Automatic Advance |  |  |
|  |  | **1** | Selected |
|  |  | **2** | Not selected * |
| Generic 5 | Print Quality Control |  |  |
|  |  | **1** | Software Control * |
|  |  | **2** | Draft Locked |
|  |  | **3** | LQ Locked |
| Generic 6 | Port Selection |  |  |
|  |  | **1** | Serial port |
|  |  | **2** | Parallel port |
|  |  | **3** | Automatic |

**Table A–1 (Cont.): Set-up Features and Values - Common Features for both Dec and IBM protocols** ([PDF page A–4](../LA75EUG1.pdf#page=98))

<a id="page-a-5"></a>

| Number | Feature | Value | Meaning |
|---|---|---|---|
| Generic 7 | Baud Rate |  |  |
|  |  | **1** | 200 |
|  |  | **2** | 300 |
|  |  | **3** | 600 |
|  |  | **4** | 1200 |
|  |  | **5** | 2400 |
|  |  | **6** | 4800 * |
|  |  | **7** | 9600 |
| Generic 8 | Data Bits and Parity |  |  |
|  |  | **1** | 7-Even |
|  |  | **2** | 7-Odd |
|  |  | **3** | 7-Space |
|  |  | **4** | 7-Mark |
|  |  | **5** | 8-Even |
|  |  | **6** | 8-Odd |
|  |  | **7** | 8-None * |
| Generic 9 | Buffer Control |  |  |
|  |  | **1** | XON/XOFF * |
|  |  | **2** | DTR |

**Table A–1 (Cont.): Set-up Features and Values - Common Features for both Dec and IBM protocols** ([PDF page A–5](../LA75EUG1.pdf#page=99))

| Number | Feature | Value | Meaning |
|---|---|---|---|
| Generic 10 | Error Beep <sup>2</sup> |  |  |
|  |  | **1** | One Beep * |
|  |  | **2** | Three Beeps |
|  |  | **3** | Continuous |
|  |  | **4** | Off |
| Generic 11 | Typestyle |  |  |
|  |  | **1** | Internal * |
|  |  | **2** | Cartridge <sup>3</sup> |
| Generic 12 | Input Buffer Size <sup>4</sup> |  |  |
|  |  | **1** | 8 K * |
|  |  | **2** | 32 K - No DLL Capability |
| Generic 13 | Disconnect on Fault<sup>5</sup> |  |  |
|  |  | **1** | No action * |
|  |  | **2** | Drop DTR |

<sup>2</sup> This feature selects the beep signal when there is a "Paper out" or "Paper jam" condition. The printer always sounds one beep when BEL control code is received. <sup>3</sup> Value number 2 may be selected even if no cartridge is installed. If no cartridge is installed, typestyle is internal, but this value is not changed in NVM. <sup>4</sup> Input Buffer Size:

- If standard buffer size is selected, the resident DLL capability is limited to 32 K Bytes.

- If the input buffer size is extended, there is no down loaded character (DLL) capability.

<sup>5</sup> On any condition that makes the Fault indicator On or blinking, if this feature is set to 2, the DTR serial signal is dropped until the fault is corrected.

<a id="page-a-6"></a>

<a id="table-a-2"></a>
**Table A–2: Set-up Features and Values - Dec Protocol Features** ([PDF page A–6](../LA75EUG1.pdf#page=100))

<a id="page-a-7"></a>

| Number | Feature | Value | Meaning |
|---|---|---|---|
| DEC 1 | Horizontal Pitch |  |  |
|  |  | **1** | 5 characters per inch |
|  |  | **2** | 6 characters per inch |
|  |  | **3** | 6.6 characters per inch |
|  |  | **4** | 8.25 characters per inch |
|  |  | **5** | 8.55 characters per inch |
|  |  | **6** | 9 characters per inch |
|  |  | **7** | 10 characters per inch (80 col) * |
|  |  | **8** | 12 characters per inch |
|  |  | **9** | 13.2 characters per inch |
|  |  | **10** | 16.5 characters per inch (132<br>col) |
|  |  | **11** | 17.1 characters per inch |
|  |  | **12** | 18 characters per inch |

**Table A–2 (Cont.): Set-up Features and Values - Dec Protocol Features** ([PDF page A–7](../LA75EUG1.pdf#page=101))

<a id="page-a-8"></a>

| Number Feature Value |  |
|---|---|
| DEC 2 G0 Character Set |  |
| **1** | U.S. ASCII * |
| **2** | Great Britain |
| **3** | DEC Finland |
| **4** | France |
| **5** | DEC French Canada |
| **6** | Germany |
| **7** | Italy |
| **8** | JIS Roman |
| **9** | DEC Norway/Denmark |
| **10** | Spain |
| **11** | DEC Sweden |
| **12** | Norway/Denmark |
| **13** | DEC Dutch |
| **14** | DEC Swiss |
| **15** | DEC Portugal |
| **16** | DEC Hebrew |
| **17** | DEC Turkish |
| **18** | DEC Turkish Supplemental |
| **19** | DEC Greek Supplemental |
| **20** | DEC Supplemental |
| **21** | DEC Technical |
| **22** | Katakana |
| **23** | DEC Hebrew Supplemental |

**Table A–2 (Cont.): Set-up Features and Values - Dec Protocol Features** ([PDF page A–8](../LA75EUG1.pdf#page=102))

| Number | Feature | Value | Meaning |  |  |
|---|---|---|---|---|---|
|  |  |  | **24** | VT100 |  |
|  |  |  | **25** | W.P. Legal |  |
|  |  |  | **26** | User Preference<br>character set |  |
|  |  |  | **27** | SPECIAL <sup>1</sup> |  |
|  |  |  | **28** | *Cartridge character*<br>*sets labelled with (External)* <sup>2</sup> |  |
|  |  |  | **29** |  | . . . |

<sup>1</sup> The SPECIAL character set is reserved for future use. <sup>2</sup> The cartridge character sets are listed if a font cartridge with additional DEC character sets is installed.

<a id="page-a-9"></a>

**Table A–2 (Cont.): Set-up Features and Values - Dec Protocol Features** ([PDF page A–9](../LA75EUG1.pdf#page=103))

| Number | Feature | Value | Meaning |  |
|---|---|---|---|---|
| DEC 3 | User Pref. Character Set |  |  |  |
|  |  | **1** | DEC Supplemental * |  |
|  |  | **2** | ISO Latin 1 supp. |  |
|  |  | **3** | Katakana |  |
|  |  | **4** | ISO Hebrew supp. |  |
|  |  | **5** | DEC hebrew supp. |  |
|  |  | **6** | DEC Hebrew |  |
|  |  | **7** | DEC Technical |  |
|  |  | **8** | ISO Latin 5 supp. |  |
|  |  | **9** | ISO Latin-Greek supp. |  |
|  |  | **10** | SPECIAL 1 |  |
|  |  | **11** | *Cartridge character sets*<br>*labelled with (External)* <sup>2</sup> |  |
|  |  | **12** |  | . . . |
| DEC 4 | Printer ID |  |  |  |
|  |  | **1** | LA50 |  |
|  |  | **2** | LA120 |  |
|  |  | **3** | LA210 |  |
|  |  | **4** | Conf. Level 2 (LA75 Plus) * |  |

<sup>1</sup> The SPECIAL character set is reserved for future use. <sup>2</sup> The cartridge character sets are listed if a font cartridge with additional DEC character sets is installed.

<a id="page-a-10"></a>

**Table A–2 (Cont.): Set-up Features and Values - Dec Protocol Features** ([PDF page A–10](../LA75EUG1.pdf#page=104))

| Number | Feature | Value | Meaning |
|---|---|---|---|
| DEC 5 | Text Mode Right Margin |  |  |
|  |  | **1** | Truncate |
|  |  | **2** | Wrap * |
| DEC 6 | Auto LF on CR |  |  |
|  |  | **1** | Selected |
|  |  | **2** | Not Selected * |
| DEC 7 | Auto CR on LF |  |  |
|  |  | **1** | Selected |
|  |  | **2** | Not Selected * |
| DEC 8 | Disconnect on EOT <sup>3</sup> |  |  |
|  |  | **1** | Selected |
|  |  | **2** | Not Selected * |
| DEC 9 | Initialization Message |  |  |
|  |  | **1** | Selected |
|  |  | **2** | Not selected * |

<sup>3</sup> When Disconnect on EOT is enabled, the DTR signal on the serial port will drop for 5 seconds when the EOT control code is received. This feature is active if the serial port is active.

<a id="page-a-11"></a>

<a id="table-a-3"></a>
**Table A–3: Set-up Features and Values - IBM Protocol Features** ([PDF page A–11](../LA75EUG1.pdf#page=105))

<a id="page-a-12"></a>

| Number | Feature | Value | Meaning |
|---|---|---|---|
| X24 1 | Slashed Zero |  |  |
|  |  | **1** | Zero with slash |
|  |  | **2** | Without slash * |
| X24 2 | Auto LF on CR |  |  |
|  |  | **1** | Selected |
|  |  | **2** | Not Selected * |
| X24 3 | Auto CR on LF |  |  |
|  |  | **1** | Selected |
|  |  | **2** | Not Selected * |
| X24 4 | Active character table |  |  |
|  |  | **1** | Graphics set A * |
|  |  | **2** | Graphics set B |

**Table A–3 (Cont.): Set-up Features and Values - IBM Protocol Features** ([PDF page A–12](../LA75EUG1.pdf#page=106))

| Number | Feature | Value | Meaning |  |
|---|---|---|---|---|
| X24 5 | National character set |  |  |  |
|  |  | **1** | U.S.A (Code Page 437) * |  |
|  |  | **2** | Multilingual (Code Page 850) |  |
|  |  | **3** | Portugal (Code Page 860) |  |
|  |  | **4** | Norway (Code Page 865) |  |
|  |  | **5** | Spain (Code Page 220) |  |
|  |  | **6** | Greece (Code Page 210) |  |
|  |  | **7** | Canada-French (Code Page 863) |  |
|  |  | **8** | German GS (Code Page 190) |  |
|  |  | **9** | Turkish (Code Page 857) |  |
|  |  | **10** | *Cartridge character sets*<br>*labelled with (External)* <sup>1</sup> |  |
|  |  | **11** |  | . . . |
| X24 6 | Emphasized (Bold) |  |  |  |
|  |  | **1** | Selected |  |
|  |  | **2** | Not Selected * |  |
| X24 7 | Character Height |  |  |  |
|  |  | **1** | Single * |  |
|  |  | **2** | Double |  |

<sup>1</sup> The cartridge character sets are listed if a font cartridge with additional IBM character sets is installed.

<a id="page-a-13"></a>

**Table A–3 (Cont.): Set-up Features and Values - IBM Protocol Features** ([PDF page A–13](../LA75EUG1.pdf#page=107))

| Number | Feature | Value | Meaning |
|---|---|---|---|
| X24 8 | Horizontal Pitch |  |  |
|  |  | **1** | 5 Characters per inch |
|  |  | **2** | 6 Characters per inch |
|  |  | **3** | 8.55 Characters per inch |
|  |  | **4** | 10 Characters per inch * |
|  |  | **5** | 12 Characters per inch |
|  |  | **6** | 17.1 Characters per inch |
|  |  | **7** | Proportional |
|  |  | **8** | Prop. Enlarged |
| X24 9 | Alternate Graphic Mode |  |  |
|  |  | **1** | Not Selected* |
|  |  | **2** | Selected |

<a id="table-a-4"></a>
**Table A–4: Set-up Features and Values - Factory Setting** ([PDF page A–13](../LA75EUG1.pdf#page=107))

<a id="page-b-1"></a>

| Number | Feature | Value | Meaning |
|---|---|---|---|
| 99 | Factory Setting |  |  |
|  |  | **1** | No |
|  | If the value 2 Yes is selected when exiting Set-up mode, all features are set with their factory setting indicated with the * symbol. | **2** | Yes |

---

[← 7 Reference Information](chapter-7-reference-information.md) · [Contents](README.md) · [Appendix B: Printing Control Characters →](appendix-b-printing-control-characters.md)
