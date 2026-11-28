[← 5 Sixel Graphics](chapter-5-sixel-graphics.md) · [Contents](README.md) · [7 Command Dictionary →](chapter-7-command-dictionary.md)

# 6 Control Characters

<a id="page-6-1"></a>

This chapter discusses the following topics:

- Control characters, [Section 6.1](#s-6-1)

- C0 control characters, [Section 6.2](#s-6-2)

- C1 control characters, [Section 6.3](#s-6-3)

<a id="s-6-1"></a>
## 6.1 Control Characters

Control characters generally are not printed but instead perform a control function or action. An exception is when Control Representation Mode ([CRM](chapter-7-command-dictionary.md#cmd-crm)) is set. See the description of CRM in [Chapter 7](chapter-7-command-dictionary.md).

The three types of control characters are:

- C0 control characters (0/0–1/15)

- C1 control characters (8/0–9/15, or 7-bit equivalents)

- Special characters (2/0, 7/15, 10/0, 15/15)

See [Section 2.4](chapter-2-character-processing.md#s-2-4) for more information about processing special characters. See Table 2–2 for the interaction of all these control characters with escape sequences, control sequences, and control strings.

<a id="s-6-2"></a>
## 6.2 C0 Control Characters

With the exception of Escape (ESC), Cancel (CAN), and Substitute (SUB), C0 control characters do not affect escape sequences, control sequences, or control strings. See Table 2–2 for further information.

**ACK (0/6) Acknowledge** (ACK) is ignored. The use of ACK for communications flow control in serial devices is not part of DEC PPL2.

<a id="page-6-2"></a>

**BEL (0/7) Bell** (BEL) causes the device to sound a bell or buzzer. See the Programming Supplement to determine the availability of BEL in a particular device.

**BS (0/8) Backspace** (BS) moves the active horizontal position back one Horizontal Advance Increment (see [Section 3.2.1](chapter-3-page-coordinate-system.md#s-3-2-1)). However, if the Right Margin Flag is set (the right margin has been exceeded), BS is ignored. See [Section 3.3.1](chapter-3-page-coordinate-system.md#s-3-3-1), [Section 3.3.2](chapter-3-page-coordinate-system.md#s-3-3-2), and Table 3–3 for the interaction of BS with other margins.

**CAN (1/8) Cancel** (CAN) is ignored unless received in an escape sequence, control sequence, or control string, where it aborts the sequence or string in progress. See also Table 2–2.

**CR (0/13) Carriage Return** (CR) sets the active horizontal position to the Left Margin Position. If Carriage Return/New Line Mode ([DECCRNLM](chapter-7-command-dictionary.md#cmd-deccrnlm)) is set, the device also moves down one Vertical Advance Increment (VAI). See [Section 3.2.1](chapter-3-page-coordinate-system.md#s-3-2-1). See [Section 3.3](chapter-3-page-coordinate-system.md#s-3-3) for the interaction with the coordinate system bounds.

CR clears the Right Margin Flag. See [Section 3.3.2](chapter-3-page-coordinate-system.md#s-3-3-2) for further information.

**DC1 (1/1) (XON) Device Control 1** (DC1) is ignored. The use of DC1 for communications flow control in serial devices is not part of DEC PPL2.

**DC2 (1/2) Device Control 2** (DC2) is ignored.

**DC3 (1/3) (XOFF) Device Control 3** (DC3) is ignored. The use of DC3 for communications flow control in serial devices is not part of DEC PPL2.

**DC4 (1/4) Device Control 4** (DC4) is ignored.

**DLE (1/0) Data Link Escape** (DLE) is ignored.

**EM (1/9) End of Medium** (EM) is ignored.

<a id="page-6-3"></a>

**ENQ (0/5) Enquiry** (ENQ) is ignored. The use of ENQ at the communications level in serial devices is not part of DEC PPL2.

**EOT (0/4) End of Transmission** (EOT) is ignored. The use of EOT at the communications level in serial devices is not part of DEC PPL2.

**ESC (1/11) Escape** (ESC) introduces an escape sequence. An ESC control character received in an escape sequence, control sequence, or control string aborts that sequence and begins a new escape sequence. See also Table 2–2.

**ETB (1/7) End of Transmission Block** (ETB) is ignored.

**ETX (0/3) End of Text** (ETX) is ignored. The use of ETX for communications flow control in serial devices is not part of DEC PPL2.

**FF (0/12) Form Feed** (FF) indicates the end of the current page and beginning of the new page. Subsequent output is printed on the new page. The FF sets the active vertical position to the Top Margin Line. FF does not modify the active horizontal position. FF resets the PLU/PLD count. See [Section 3.3](chapter-3-page-coordinate-system.md#s-3-3) for the interaction with the coordinate system bounds.

**FS (1/12) File Separator** (FS) is ignored.

**GS (1/13) Group Separator** (GS) is ignored.

**HT (0/9) Horizontal Tab** (HT) moves the active position to the next horizontal tab stop on the same line. If no tab stop exists to the right of the active horizontal position and within the right margin, HT moves to the right margin and sets the Right Margin Flag. See [Section 3.3.2](chapter-3-page-coordinate-system.md#s-3-3-2) for further information.

**LF (0/10) Line Feed** (LF) moves the active vertical position down one Vertical Advance Increment (VAI). See [Section 3.2.1](chapter-3-page-coordinate-system.md#s-3-2-1). If Line Feed/New Line Mode ([LNM](chapter-7-command-dictionary.md#cmd-lnm)) is set, the active horizontal position moves to the Left Margin Position. LF resets the

<a id="page-6-4"></a>

PLU/PLD count. See [Section 3.3](chapter-3-page-coordinate-system.md#s-3-3) for the interaction with the coordinate system bounds.

**NAK (1/5) Negative Acknowledge** (NAK) is ignored.

**NUL (0/0) Null** (NUL) is ignored. The use of NUL for communications flow control in serial devices is not part of DEC PPL2.

**RS (1/14) Record Separator** (RS) is ignored.

**SI (0/15) Shift In** (SI), also named **Locking Shift Zero** (LS0), invokes character set G0 as the GL character set.

**SO (0/14) Shift Out** (SO), also named **Locking Shift One** (LS1), invokes character set G1 as the GL character set.

**SOH (0/1) Start of Header** (SOH) is ignored.

**STX (0/2) Start of Text** (STX) is ignored.

**SUB (1/10) Substitute** (SUB) in an escape or control sequence aborts the sequence in progress. SUB in a control string generally aborts the string in progress. See Table 2–2 for exceptions.

SUB in printable text causes the error character (a reverse question mark) to be printed.

**SYN (1/6) Synchronous Idle** (SYN) is ignored.

**US (1/15) Unit Separator** (US) is ignored.

**VT (0/11) Vertical Tab** (VT) moves the active position to the next vertical tab stop on the current page. If no tab exists between the active position and the bottom

<a id="page-6-5"></a>

margin, VT moves to the bottom margin. VT resets the PLU/PLD count. See [Section 3.3](chapter-3-page-coordinate-system.md#s-3-3) for the interaction with the coordinate system bounds.

<a id="s-6-3"></a>
## 6.3 C1 Control Characters

All C1 control characters abort any escape sequence, control sequence, or control string in progress. Refer to Table 2–2 for more information.

C1 control characters can be represented by a 7-bit equivalent escape sequence. Refer to Table 2–1.

**APC (9/15) Application Program Command** (APC) introduces an application program command control string. APC control strings are ignored. See Section 2.5.3.2.

**BPH (8/2) Break Permitted Here** (BPH) aborts any escape sequence, control sequence, or control string in progress. BPH is otherwise ignored.

**CCH (9/4) Cancel Character** (CCH) aborts any escape sequence, control sequence, or control string in progress. CCH is otherwise ignored.

**CSI (9/11) Control Sequence Introducer** (CSI) introduces a control sequence. A CSI control character received in an escape sequence, control sequence, or control string aborts that sequence and begins a new control sequence.

**DCS (9/0) Device Control String** (DCS) introduces a device control string. A DCS control character received in an escape sequence, control sequence, or control string aborts that sequence and begins a new device control string.

**EPA (9/7) End of Protected Area** (EPA) aborts any escape sequence, control sequence, or control string in progress. EPA is otherwise ignored.

**ESA (8/7) End of Selected Area** (ESA) aborts any escape sequence, control sequence, or control string in progress. ESA is otherwise ignored.

**HTJ (8/9) Horizontal Tab with Justification** (HTJ) aborts any escape sequence,

<a id="page-6-6"></a>

**HTS (8/8) Horizontal Tab Set** (HTS) sets a horizontal tab stop at the active horizontal position. No change occurs if that position is already a tab stop. If the number of stored horizontal tabs is already at a maximum, the printer discards the highest tab stop (farthest to the right). If the new tab stop is the farthest to the right, it is discarded.

**IND (8/4) Index** (IND) moves the active vertical position down one Vertical Advance Increment. See [Section 3.2.1](chapter-3-page-coordinate-system.md#s-3-2-1). IND resets the PLU/PLD count. See [Section 3.3](chapter-3-page-coordinate-system.md#s-3-3) for the interaction with the coordinate system bounds.

**MW (9/5) Message Waiting** (MW) aborts any escape sequence, control sequence, or control string in progress. MW is otherwise ignored.

**NBH (8/3) No Break Here** (NBH) aborts any escape sequence, control sequence, or control string in progress. NBH is otherwise ignored.

**NEL (8/5) Next Line** (NEL) sets the active horizontal position to the Line Home Position and moves the active vertical position down one Vertical Advance Increment (VAI). See [Section 3.2.1](chapter-3-page-coordinate-system.md#s-3-2-1). NEL clears the Right Margin Flag and resets the PLU/PLD count. See [Section 3.3](chapter-3-page-coordinate-system.md#s-3-3) for the interaction with the coordinate system bounds.

**OSC (9/13) Operating System Command** (OSC) introduces an Operating System Command control string. OSC control strings are ignored. See Section 2.5.3.2.

**PLD (8/11) Partial Line Down** (PLD) moves the active vertical position downward by 1/12 inch. See [Section 3.5](chapter-3-page-coordinate-system.md#s-3-5) for further information.

**PLU (8/12) Partial Line Up** (PLU) moves the active vertical position upward by 1/12 inch. See [Section 3.5](chapter-3-page-coordinate-system.md#s-3-5) for further information.

**PM (9/14) Privacy Message** (PM) introduces a privacy message control string. PM control strings are ignored. See Section 2.5.3.2 for further information.

<a id="page-6-7"></a>

**PU1 (9/1) Private Use 1** (PU1) aborts any escape sequence, control sequence, or control string in progress. PU1 is otherwise ignored.

**PU2 (9/2) Private Use 2** (PU2) aborts any escape sequence, control sequence, or control string in progress. PU2 is otherwise ignored.

**RI (8/13) Reverse Index** (RI) aborts any escape sequence, control sequence, or control string in progress. RI is otherwise ignored.

**SCI (8/3) Single Character Introducer** (SCI) aborts any escape sequence, control sequence, or control string in progress. SCI is otherwise ignored.

**SOS (8/3) Start of String** (SOS) aborts any escape sequence, control sequence, or control string in progress. SOS is otherwise ignored.

**SPA (9/6) Start of Protected Area** (SPA) aborts any escape sequence, control sequence, or control string in progress. SPA is otherwise ignored.

**SS2 (8/14) Single Shift 2** (SS2) temporarily invokes character set G2 into GL to print one character. See also [Section 2.5.4](chapter-2-character-processing.md#s-2-5-4).

**SS3 (8/15) Single Shift 3** (SS3) temporarily invokes character set G3 into GL to print one character. See also [Section 2.5.4](chapter-2-character-processing.md#s-2-5-4).

**SSA (8/6) Start of Selected Area** (SSA) aborts any escape sequence, control sequence, or control string in progress. SSA is otherwise ignored.

**ST (9/12) String Terminator** (ST) indicates the end of a control string. See [Section 2.5.3](chapter-2-character-processing.md#s-2-5-3) for further information.

**STS (9/3) Set Transmit State** (STS) aborts any escape sequence, control sequence, or control string in progress. STS is otherwise ignored.

<a id="page-6-8"></a>

**VTS (8/10) Vertical Tab Set** (VTS) sets a vertical tab stop at the active vertical position. No change occurs if that position is already a vertical tab stop.

If the number of stored vertical tabs is already at a maximum, the printer discards the highest tab stop (farthest down on the page). If the new tab stop is the farthest down, it is discarded.

**8/0, 8/1, and 9/9** These positions in the 8-bit code table are reserved for future use. They abort any escape sequence, control sequence, or any control string in progress. They are otherwise ignored.

<a id="page-7-1"></a>

---

[← 5 Sixel Graphics](chapter-5-sixel-graphics.md) · [Contents](README.md) · [7 Command Dictionary →](chapter-7-command-dictionary.md)
