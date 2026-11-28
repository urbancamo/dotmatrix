[← 1 Protocol Concepts](chapter-1-protocol-concepts.md) · [Contents](README.md) · [3 Page Coordinate System →](chapter-3-page-coordinate-system.md)

# 2 Character Processing

<a id="page-2-1"></a>

In the Digital ANSI-Compliant Printing Protocol, text and control information is represented by **coded characters**. Coded characters consist of a series of binary digits or **bits**. Older devices use 7 bits to encode each character. Newer devices use 8 bits, which provide more characters. The newer devices can also use 7-bit characters. This chapter describes how coded characters are processed.

The following topics are covered in this chapter:

- Coded characters, [Section 2.1](#s-2-1)

- Printable characters, [Section 2.2](#s-2-2)

- Control characters, [Section 2.3](#s-2-3)

- Special characters, [Section 2.4](#s-2-4)

- Control functions, [Section 2.5](#s-2-5)

The American National Standards Institute (ANSI) and the International Organization for Standardization (ISO) specify standards for character encoding. This protocol is compatible with the following ANSI , JIS, and ISO standards:

ANSI X3.4-1986 American National Standard Code for Information

Interchange (ASCII)

ANSI X3.32-1973 Graphic Representation of the Control Characters of

the American National Standard Code for Information Interchange

ANSI X3.64-1979 Additional Controls for Use with the American National

Standard Code for Information Interchange

JIS X 0201-1976 Japanese Industrial Standard Katakana character set ISO 646:1983 Information processing — ISO 7-bit coded character set for

information interchange

<a id="page-2-2"></a>

ISO 2022:1986 Information processing — ISO 7-bit and 8-bit coded

character sets — Code extension techniques

ISO 4873:1986 Information processing — ISO 8-bit code for information

interchange — Structure and rules for implementation

ISO 6429:1988 Information processing — Control functions for 7-bit and

8-bit coded character sets

ISO 8859 Information processing — 8-bit, single-byte coded graphic

character sets — See individual ISO character sets in [Appendix A](appendix-a-character-sets.md).

ISO 8859-8:1988 Information processing — 8-bit, single-byte coded graphic

character sets — Part 8: Latin-Hebrew Alphabet

ISO/IEC DIS 10538 Information technology — Control functions for text

communication

<a id="s-2-1"></a>
## 2.1 Coded Characters

Character processing is described in terms of the standard 8-bit coded character set that is divided into the following categories of coded characters:

- A set of 32 control characters called the C0 control set (0/0–1/15, inclusive).

- A set of 94 graphic characters called the GL (Graphics Left) graphics set (2/1–7/14, inclusive).

- A set of 32 control characters called the C1 control set (8/0–9/15, inclusive).

- A set of 94 graphic characters called the GR (Graphics Right) graphics set (10/1–15/14, inclusive).

- A set of special characters outside of these categories: 2/0, 7/15, 10/0, and 15/15.

<a id="page-2-3"></a>

Figure 2–1 and Figure 2–2 illustrate the Standard 8-Bit Code Table, using ASCII as the GL character set and DEC Supplemental as the GR character set. The Standard 8-Bit Code Table shows the character allocated to each position in the standard 8-bit coded character set.

In an 8-bit environment, the low-order 7 bits determine whether the character is printable or is a control character. The eighth bit of the character specifies the following active character sets:

| Eighth Bit | Active Character Set |
|---|---|
| 0 | GL or C0 |
| 1 | GR or C1 |

In some environments, only 7 bits are used to encode characters, using the standard 7-bit coded character set. The standard 7-bit set includes only the C0 and GL character sets and special characters 2/0 and 7/15. Figure 2–1, alone, is an example of the Standard 7-Bit Code Table.

<a id="page-2-4"></a>

<a id="figure-2-1"></a>
**Figure 2–1: Standard 8-Bit Code Table (Left Half)** ([PDF page 2–4](../PPLV2PMB.PDF#page=22))

**Standard Left**

![Figure 2–1: Standard 8-Bit Code Table (Left Half)](images/page-022-1.png)

<a id="page-2-5"></a>

<a id="figure-2-2"></a>
**Figure 2–2: Standard 8-Bit Code Table (Right Half)** ([PDF page 2–5](../PPLV2PMB.PDF#page=23))

**Standard Right**

![Figure 2–2: Standard 8-Bit Code Table (Right Half)](images/page-023-1.png)

<a id="page-2-6"></a>

<a id="s-2-2"></a>
## 2.2 Printable Characters

The characters in GL in a 7-bit environment and the characters in GL and GR in an 8-bit environment are interpreted as printable characters whenever they are not part of a control function.

Both a font and a graphic character set must be specified to print a character. The graphic character set specifies what character (for example, a capital letter A) is printed. Each set is an ordered group of 94 or 96 characters, and is described by the code table for that graphic character set.

The font specifies the size, style, and design used to print the character. For example, a Courier 10-point font describes the type family (Courier) and size (10 point) of the character.

See [Appendix A](appendix-a-character-sets.md) for the code tables of the character sets supported by DEC PPL2 devices. See [Chapter 4](chapter-4-fonts.md) for more information on fonts.

<a id="s-2-2-1"></a>
### 2.2.1 Selecting Graphic Character Sets

Several graphic character sets reside in the device. Additional sets may be downline loaded or provided by font cartridges. See the Programming Supplement to determine whether cartridges or downline loading are available in a particular device. A graphic character set need not be selected every time the device is used; default character sets can be used. ASCII, DEC Supplemental, DEC Technical, and DEC Special Graphics are examples of graphic character sets.

Graphic character sets are selected for printing as follows:

1. Designate the set as one of the logical G0, G1, G2, or G3 sets.

2. Map (invoke) one of the G-sets into the graphic left (GL) or graphic right

(GR) logical set. (In a 7-bit environment, only the GL set is available.)

Figure 2–3 shows the process of designating and invoking character sets. The Select Character Set ([SCS](chapter-7-command-dictionary.md#cmd-scs)) command designates the graphic character set (see [Chapter 7](chapter-7-command-dictionary.md)). The Locking Shift and Single Shift commands map the logical sets into the GL or GR set. See Locking and Single Shifts ([LS*/LS*R/SS](chapter-7-command-dictionary.md#cmd-ls-ls-r-ss)*) in [Chapter 7](chapter-7-command-dictionary.md).

In addition, the User Preference logical character set provides an extra level of indirection. This allows any one of several different character sets to be selected using the same designating command. See Assign User Preference Supplemental Set ([DECAUPSS](chapter-7-command-dictionary.md#cmd-decaupss)) in [Chapter 7](chapter-7-command-dictionary.md) for more information on the User Preference character set.

<a id="page-2-7"></a>

<a id="figure-2-3"></a>
**Figure 2–3: Designating and Invoking Character Sets** ([PDF page 2–7](../PPLV2PMB.PDF#page=25))

1 LS0

![Figure 2–3: Designating and Invoking Character Sets](images/page-025-1.png)

Invoking 3 SS2

"Invoking" Sequences 5 SS3

Locking Shift, 1 2 3 4 5 6 7 or LS3 Single Shift, 6 LS2R or Announcers

- or

  G0 G1 G2 G3 Announcer Sequences

![Figure on page 2–7](images/page-025-2.png)

"Designating"

Sequences

([SCS](chapter-7-command-dictionary.md#cmd-scs))

or Announcers

Selecting

[DECAUPSS](chapter-7-command-dictionary.md#cmd-decaupss)

- Preference

- MLO-003976

<a id="s-2-2-2"></a>
### 2.2.2 Line Terminators

In order to minimize print operations, optimize print quality, and optimize print speed, the device may buffer information. In this case, the device does not perform a print operation until a **line terminator** has been received. See the Programming Supplement for more information.

<a id="page-2-8"></a>

<a id="s-2-3"></a>
## 2.3 Control Characters

The characters in C0 in a 7-bit environment and the characters in C0 and C1 in an 8-bit environment are interpreted as control characters. They are processed as described in [Chapter 6](chapter-6-control-characters.md).

All C1 control characters abort an incomplete escape sequence, control sequence, or control string.

In a 7-bit environment, C1 control characters in the range 8/0–9/15 can be accessed by using an equivalent 2-character escape sequence with a final character in the range 4/0–5/15. For example, the escape sequence ESC K (1/11 4/11) is equivalent to the 8-bit control character PLD (8/11). Another example is CSI, which may be encoded as ESC [ (1/11 5/11) or as CSI (9/11). Table 2–1 provides these equivalent sequences.

<a id="table-2-1"></a>
**Table 2–1: 7-Bit and 8-Bit Control Character Equivalence** ([PDF page 2–8](../PPLV2PMB.PDF#page=26))

<a id="page-2-9"></a>

| 8-Bit Column/Row | Mnemonic | 7-Bit Equivalent Sequence |  |
|---|---|---|---|
| 8/0 | Reserved | ESC @ | 1/11 4/0 |
| 8/1 | Reserved | ESC A | 1/11 4/1 |
| 8/2 | BPH | ESC B | 1/11 4/2 |
| 8/3 | NBH | ESC C | 1/11 4/3 |
| 8/4 | IND | ESC D | 1/11 4/4 |
| 8/5 | NEL | ESC E | 1/11 4/5 |
| 8/6 | SSA | ESC F | 1/11 4/6 |
| 8/7 | ESA | ESC G | 1/11 4/7 |
| 8/8 | HTS | ESC H | 1/11 4/8 |
| 8/9 | HTJ | ESC I | 1/11 4/9 |
| 8/10 | VTS | ESC J | 1/11 4/10 |
| 8/11 | PLD | ESC K | 1/11 4/11 |
| 8/12 | PLU | ESC L | 1/11 4/12 |
| 8/13 | RI | ESC M | 1/11 4/13 |
| 8/14 | SS2 | ESC N | 1/11 4/14 |
| 8/15 | SS3 | ESC O | 1/11 4/15 |
| 9/0 | DCS | ESC P | 1/11 5/0 |

**Table 2–1 (Cont.): 7-Bit and 8-Bit Control Character Equivalence** ([PDF page 2–9](../PPLV2PMB.PDF#page=27))

| 8-Bit Column/Row | Mnemonic | 7-Bit Equivalent Sequence |  |
|---|---|---|---|
| 9/1 | PU1 | ESC Q | 1/11 5/1 |
| 9/2 | PU2 | ESC R | 1/11 5/2 |
| 9/3 | STS | ESC S | 1/11 5/3 |
| 9/4 | CCH | ESC T | 1/11 5/4 |
| 9/5 | MW | ESC U | 1/11 5/5 |
| 9/6 | SPA | ESC V | 1/11 5/6 |
| 9/7 | EPA | ESC W | 1/11 5/7 |
| 9/8 | SOS | ESC X | 1/11 5/8 |
| 9/9 | Reserved | ESC Y | 1/11 5/9 |
| 9/10 | SCI | ESC Z | 1/11 5/10 |
| 9/11 | CSI | ESC [ | 1/11 5/11 |
| 9/12 | ST | ESC \ | 1/11 5/12 |
| 9/13 | OSC | ESC ] | 1/11 5/13 |
| 9/14 | PM | ESC ^ | 1/11 5/14 |
| 9/15 | APC | ESC _ | 1/11 5/15 |

<a id="s-2-4"></a>
## 2.4 Special Characters

**Special characters** are characters that are part of the 8-bit code table but not part of the C0, GL, C1, or GR character sets. The special characters are:

- 2/0

- 7/15

- 10/0

- 15/15

In a 7-bit environment, only 2/0 and 7/15 are available.

<a id="s-2-4-1"></a>
### 2.4.1 Processing 2/0

If a 94-character graphic character set is selected into GL, 2/0 always prints a Space (SP).

If a 96-character graphic character set resides in GL, 2/0 prints the specified character from that set. If 2/0 is undefined in that set, the error character is

<a id="page-2-10"></a>

<a id="s-2-4-2"></a>
### 2.4.2 Processing 7/15

If a 94-character graphic character set is selected into GL, 7/15 is always ignored.

If a 96-character graphic character set resides in GL, 7/15 prints the specified character from that set. If 7/15 is undefined in that set, the error character is printed.

<a id="s-2-4-3"></a>
### 2.4.3 Processing 10/0

If a 94-character graphic character set is selected into GR, 10/0 prints the error character.

If a 96-character graphic character set is selected into GR, 10/0 prints the specified character from that set. If 10/0 is undefined in that set, the error character is printed.

<a id="s-2-4-4"></a>
### 2.4.4 Processing 15/15

If a 94-character graphic character set is selected into GR, 15/15 is always ignored.

If a 96-character graphic character set is selected into GR, 15/15 prints the specified character from that set. If 15/15 is undefined in that set, the error character is printed.

<a id="s-2-5"></a>
## 2.5 Control Functions

**Control functions** consist of control characters, escape sequences, control sequences, and control strings. This section describes the format and processing of escape sequences, control sequences, and control strings, collectively termed **commands**.

The device recognizes the control function formats and ignores all commands that are not listed in [Chapter 7](chapter-7-command-dictionary.md) or the Programming Supplement.

<a id="s-2-5-1"></a>
### 2.5.1 Escape Sequence Format

The format of an escape sequence is:

ESC I . . . I F 1/11 2/0–2/15 3/0–7/14 Escape Sequence Intermediate Characters Final Character Introducer (0 or more characters) (1 character)

The ESC control character (1/11) is the **Escape Sequence Introducer**. After

<a id="page-2-11"></a>

**Intermediate characters** are characters in the range 2/0–2/15 received after ESC. Escape sequences with a maximum of three intermediate characters are recognized and stored. If a fourth intermediate character is received, the event is noted and when the final character arrives, the entire escape sequence is ignored.

The **final character** is the character in the range 3/0–7/14 received after ESC and after 0 or more intermediate characters. The final character indicates the end of the escape sequence. The intermediate characters (if any) and the final character together define the function of the sequence.

Figure 2–4 shows an example of an escape sequence.

<a id="figure-2-4"></a>
**Figure 2–4: Escape Sequence Example** ([PDF page 2–11](../PPLV2PMB.PDF#page=29))

```
ESC    (     B
1/11   2/8   4/2
|      |     |
|      |     -----Final Character
|      ------------Intermediate Character
```

`--------------------Escape Sequence Introducer`

<a id="s-2-5-2"></a>
### 2.5.2 Control Sequence Format

The format of a control sequence is:

CSI P . . . P I . . . I F 9/11 3/0–3/15 2/0–2/15 4/0–7/14 Control Parameter Intermediate Final Character Sequence Characters (0 or Characters (0 or (1 character) Introducer more characters) more characters)

The CSI control character is the **Control Sequence Introducer**. CSI has an 8-bit code of 9/11. This is equivalent to the escape sequence consisting of the ESC (1/11) and ''['' (5/11) characters. Both encodings are recognized as CSI. After CSI is received, all characters up to and including the final character are not printed but are stored as part of the sequence.

**Parameter characters** are characters in the range 3/0–3/15, received after CSI and before any intermediate characters or the final character. A parameter character modifies the action or interpretation of the sequence. Generally, a parameter character is an ASCII digit and modifies the sequence as a numerical index. Parameter characters are grouped to form **parameters**. The occurrence of the ? character (3/15) or > character (3/14) at the beginning of a parameter string indicates Digital private parameters. See Section 2.5.2.2

<a id="page-2-12"></a>

If the : character (3/10), < character (3/12), or = character (3/13) is received during processing of a parameter string, or if 3/14 or 3/15 is received after the first character of a parameter string, the event is noted and when the final character arrives, the entire sequence is ignored.

**Intermediate characters** are characters in the range 2/0–2/15, received after CSI and after the parameter characters, if any. Only control sequences with 0 or 1 intermediate character are recognized by the device.

The **final character** is the character in the range 4/0–7/14, received after the CSI and after the parameter or intermediate characters, if any. The final character indicates the end of the control sequence. The parameters and intermediate characters (if any) and the final character together define the function of the sequence.

Figure 2–5 shows an example of a control sequence.

<a id="figure-2-5"></a>
**Figure 2–5: Control Sequence Example** ([PDF page 2–12](../PPLV2PMB.PDF#page=30))

```
  ESC    [    1   0   ;    6  0    "   s
  1/11   5/11 3/1 3/0 3/11 3/6 3/0 2/2 7/3
   |      |    |               |    |   |
   +-------+   +-----------------+  |   |
      |                |            |   |
Control Sequence Introducer |       |   |
                       |            |   |
                    Parameters      |   |
                                    |   |
                    Intermediate Character |
                                        |
                                Final Character
```

<a id="s-2-5-2-1"></a>
#### 2.5.2.1 Parameter Values in Control Sequences

There are two types of parameters: numeric and selective.

- A **numeric parameter** is interpreted as a number of units that specify a distance or quantity pertaining to the control function. In this document **Pn** is used to denote a numeric parameter value.

- A **selective parameter** is interpreted as identifying an entry from a list of options pertaining to the control function. In this document **Ps** is used to denote a selective parameter value.

Parameters are interpreted as unsigned decimal integers, with the most significant digit sent first. Leading zeros are allowed but are ignored. Plus and minus signs are not allowed.

<a id="page-2-13"></a>

If no value is received for a parameter in a sequence, a value of zero is assumed for that parameter. The maximum value for a numeric parameter is at least as great as the greatest value needed by any supported control sequence. Any larger value received is replaced by the maximum value.

If multiple parameters are encoded in a single sequence, they are separated by a ; (semicolon, 3/11). A maximum of 16 parameters is allowed. If more than 16 parameter values are received, only the first 16 are evaluated. The extra parameters do not invalidate the entire control sequence.

Some sequences require a fixed number of selective parameters. Others accept a variable number. Unless otherwise stated, if one of a variable-length string of selective parameters is out of range for a particular control function, the parameter is ignored. See individual control functions in [Chapter 7](chapter-7-command-dictionary.md) for error handling of fixed-length selective parameter strings.

Side effects of commands are performed even if one or more parameters are out of range for that function.

**2.5.2.2 Private Parameters**

If the ? character (3/15) or the > character (3/14) occurs at the beginning of a string of parameters, the parameters that follow are Digital private parameters. The device notes this event. When the final character is received, the presence or absence of ? or > contributes to determining the validity and meaning of the parameter.

If ? or > occurs in the control sequence, other than as the first character of the parameter string, the entire sequence is discarded.

The following example shows a valid control sequence using private parameters:

```
CSI ?   6   ;  4   m
```

The following example shows an invalid control sequence:

```
CSI ?   6   ;  ?  4  m
```

A string of parameters preceded by ? or > where no preceding character is expected is considered out of range. The device ignores the parameters, but processes any side effects related to the sequence.

**Note**

The ? and > characters are not interchangeable. They signify different types of private parameters.

<a id="page-2-14"></a>

<a id="s-2-5-2-3"></a>
#### 2.5.2.3 Selectable Modes

**Selectable modes** control the way data is transmitted, interpreted, or imaged, instead of causing some action or printing to occur. For example, Line Feed /New Line Mode ([LNM](chapter-7-command-dictionary.md#cmd-lnm)) controls how the Line Feed (LF) control character is interpreted: either as a line feed or a new line. The Set Mode (SM) and Reset Mode (RM) control sequences that toggle the state of each selectable mode are listed in [Chapter 7](chapter-7-command-dictionary.md).

To use one SM or RM sequence to turn several selectable modes on or off at the same time, send the control sequence introducer, followed by the list of the parameters for each mode, separated by semicolons, followed by the appropriate final character: h (6/8) for set, or l (6/12) for reset. An SM or RM control sequence with multiple selective parameters is treated as multiple SM or RM sequences, each with one parameter.

There are two types of selectable modes: ANSI and Digital private. The ? character (3/15) or > character (3/14) is used to indicate a private parameter string. When you combine multiple selectable modes in a single sequence, all parameters must be of the same type.

Some mode switch parameters set the device to an emulation protocol. Any parameters received after a protocol mode switch parameter are ignored. Parameters received in DEC PPL2 mode before the protocol mode switch parameter are valid. When using a mode switch command to exit an emulation protocol, do not send extra parameters.

<a id="s-2-5-3"></a>
### 2.5.3 Control Strings

**Control strings** are used to pass variable length data strings. The format of a control string is:

Control string introducer Protocol selector D . . . D ST

The following C1 control characters are the **control string introducers**: Application Program Command (APC), Device Control String (DCS), Operating System Control (OSC), or Privacy Message (PM).

The **protocol selector** specifies the meaning of the data and consists of parameter characters (optional), intermediate characters (optional), and a final character. The protocol selector format is unique for each type of control string.

D . . . D is data to be passed with the control string. This data string must be made up of characters in the range 0/8–0/13 and 2/0–7/14.

ST is the C1 control character String Terminator.

<a id="page-2-15"></a>

**2.5.3.1 Device Control String (DCS) Format**

The format of a device control string is:

DCS P . . . P I . . . I F D . . . D ST 9/0 3/0–3/15 2/0–2/15 7/0–7/14 9/12 Device Parameter Intermediate Final Data String Control Characters Characters Character (0 or more Terminator String (0 or more (0 or more (1 characters)

characters) characters) character)

Introducer Protocol Selector

The DCS control character is the **Device Control String introducer**. DCS has an 8-bit code of 9/0. This is equivalent to the escape sequence consisting of the ESC (1/11) and P (5/0) characters. Both encodings are recognized as DCS. After DCS is received, all characters received up to and including the String Terminator (ST) are not printed but are stored as part of the control string.

The protocol selector consists of parameter characters (P . . . P), intermediate characters (I . . . I), and the final character. These characters are processed identically to the format of a control sequence (See [Section 2.5.2](#s-2-5-2)). The intermediate characters, if any, and the final character, specify the meaning of the data. If present, the parameter string can further elaborate the interpretation of the data.

If the protocol selector is parsed but not recognized, all data that follows is ignored until it is either terminated by ST or aborted.

**2.5.3.2 Application Program Command, Operating System Command, and Privacy**

**Message Control Strings**

The device recognizes the start of Application Program Command (APC), Operating System Command (OSC), and Privacy Message (PM) control strings, but it ignores the protocol selector and data that follows until the control string is either aborted or terminated by ST. See Table 2–2 for further information.

<a id="page-2-16"></a>

<a id="s-2-5-4"></a>
### 2.5.4 Special Parsing Requirements

When an error occurs during character processing, for example, when invalid parameters are specified or when control characters are embedded in control functions, the device recovers from the condition by performing the appropriate action listed in this section.

- Escape sequences, control sequences, and control strings not recognized by the device are ignored.

- Unless otherwise stated, up to 16 parameters can be received with any control sequence or device control string. Any parameter beyond those specified for the command is ignored, regardless of its value, and the remainder of the command is processed.

- Unless otherwise stated, a selective parameter in a valid position but with an invalid value is ignored. The remaining valid parameters are processed, and any side effects of the control sequence take effect.

- Unless otherwise stated, when a numeric parameter (Pn) exceeds the specified maximum, the maximum allowable value for that parameter is used.

- Unless otherwise stated, when a numeric parameter (Pn) is less than the specified minimum, the minimum allowable value for that parameter is used.

- Unless otherwise stated, if a required parameter is omitted or a semicolon (;) is received without a parameter, a parameter value of zero is assumed.

- Incomplete control strings are generally ignored. There is one exception: in Sixel Graphics mode, any sixels received are processed.

- If a C0 or C1 control character is received after a Single Shift control character (SS2 or SS3), the control character is processed and the single shift flag remains set. If an escape sequence, control sequence, or control string is received after SS2 or SS3, the sequence is processed and the single shift flag remains set.

<a id="page-2-17"></a>

- If the special characters 2/0 or 7/15 are received after SS2 or SS3, the following occurs:

- If a 94-character graphic character set resides in the set being accessed, G2 or G3, 2/0 or 7/15 is processed normally and the single shift flag remains set. (Refer to [Section 2.4](#s-2-4).)

- If a 96-character graphic character set resides in the set being accessed, G2 or G3, the corresponding graphic character 2/0 or 7/15 is imaged and then the single shift flag is reset.

- If a GR character is received after SS2 or SS3, the eighth bit is ignored. The single shift function is then applied to the remaining seven bits, which define a GL character, and the single shift flag is reset.

  **Note**

  Do not use a GR character after SS2 or SS3. This is an error.

- If the special characters 10/0 or 15/15 are received after SS2 or SS3, the following occurs:

- If a 94-character graphic character set resides in the set being accessed, G2 or G3, 10/0 or 15/15 is processed normally and the single shift flag is reset. (Refer to [Section 2.4](#s-2-4).)

- If a 96-character graphic character set resides in the set being accessed, G2 or G3, the corresponding graphic character 10/0 or 15/15 is imaged and then the single shift flag is reset.

Table 2–2 summarizes the special parsing rules for the interaction of control characters and graphic characters with escape sequences, control sequences, and control strings.

<a id="page-2-18"></a>

<a id="table-2-2"></a>
**Table 2–2: Special Character Parsing** ([PDF page 2–18](../PPLV2PMB.PDF#page=36))

| Received Character | Sequences<sup>1</sup> | Sixel Graphics | Control String Data (D . . . D) [DECAUPSS](chapter-7-command-dictionary.md#cmd-decaupss) | [DECDLD](chapter-7-command-dictionary.md#cmd-decdld) | Undefined Control String |
|---|---|---|---|---|---|
| ESC | See a. | See a. | See a. | See a. | See a. |
| CAN | See b. | See b. | See b. | See b. | See b. |
| SUB | See b. | See g. | See b. | See g. | See b. |
| Format | See c. | Ignore | Ignore | Ignore | Ignore |
| Effectors<sup>2</sup> |  |  |  |  |  |
| Other C0<sup>3</sup> | See c. | See c. | Ignore | Ignore | See c. |
| 2/1–7/14 | See d. | See d. | See d. | See d. | Ignore |
| 8/0–9/15 | See b. | See b. | See b. | See b. | See b. |
| 10/1–15/14 | See e. | See e. | See e. | See e. | See e. |
| 2/0 | See f. | Ignore | See f. | See h. | Ignore |
| 10/0 | See f. | Ignore | See f. | Ignore | Ignore |
| 7/15 | Ignore | Ignore | Ignore | Ignore | Ignore |
| 15/15 | Ignore | Ignore | Ignore | Ignore | Ignore |

<sup>1</sup> Includes escape sequences, control sequences and protocol selectors (See [Section 2.5.3](#s-2-5-3)). <sup>2</sup> Includes Horizontal Tab (HT), Backspace (BS), Line Feed (LF), Vertical Tab (VT), Form Feed (FF), and Carriage Return(CR). <sup>3</sup> Includes Bell (BEL), Shift In (SI), and Shift Out (SO).

Action taken:

a.—Character aborts the command, then introduces a new command. b.—Character aborts the command, then the control character is processed. c.—Character is processed as if received before the command, then command processing resumes. d.—Character is processed as a printable character. e.—Eighth bit of character is ignored, then processed as a GL printable character. f.—Character processed as 2/0 (Space, SP). g.—Character processed as ? (3/15). h.—Character ignored unless part of a character set designator.

<a id="page-3-1"></a>

---

[← 1 Protocol Concepts](chapter-1-protocol-concepts.md) · [Contents](README.md) · [3 Page Coordinate System →](chapter-3-page-coordinate-system.md)
