[← Preface](preface.md) · [Contents](README.md) · [2 Character Processing →](chapter-2-character-processing.md)

# 1 Protocol Concepts

<a id="page-1-1"></a>

This chapter describes the following topics:

- Levels of the protocol, [Section 1.1](#s-1-1)

- Extensions and exceptions to the protocol, [Section 1.2](#s-1-2)

- Relationship to the printing environment, [Section 1.3](#s-1-3)

<a id="s-1-1"></a>
## 1.1 Levels of the Protocol

The Digital ANSI-Compliant Printing Protocol is divided into three functional levels. Digital printers support one or more levels of the protocol, implementing all of the functions defined by that level. Each higher level includes all of the functions defined by the lower levels.

This manual describes level 2 of the Digital ANSI-Compliant Printing Protocol (DEC PPL2).

- **Digital ANSI-Compliant Printing Protocol Level 1** (DEC PPL1) includes the functions for a basic character cell printer (for example, the LA50). Basic character cell printers are monospaced devices and may support different horizontal pitches. Functions for backwards vertical movement, vertical margins, or vertical tabs are not included in this level.

- **Digital ANSI-Compliant Printing Protocol Level 2** (DEC PPL2) includes the functions for an advanced character cell printer (for example, the LA75). Advanced character cell printers are also monospaced devices and support different horizontal pitches and fonts. Functions for limited backwards vertical movement, vertical margins, and vertical tabs are included in this level.

- **Digital ANSI-Compliant Printing Protocol Level 3** (DEC PPL3) includes the functions for a page printer (for example, the LN03). In page-oriented printers, positions on the page can be addressed in any order. Functions for proportionally spaced text are included in this level.

<a id="page-1-2"></a>

Printers are categorized by the highest level of the protocol that they support. For example, the LA75 is categorized as a level 2 printer because it supports level 1 and level 2 of the protocol.

Level 1 and level 2 printers are addressed in terms of **columns** and **lines**, similar to setting tabs on a typewriter. In order to be compatible with level 1 and level 2 printers, level 3 printers can also be addressed in terms of columns and lines. A level 3 printer can also be addressed in smaller units, such as centipoints, to use the advanced level 3 functions.

<a id="s-1-2"></a>
## 1.2 Extensions and Exceptions to the Protocol

The Digital ANSI-Compliant Printing Protocol also includes a number of functions that are specified as either **extensions** or **exceptions** to the protocol.

Extensions to the protocol are defined to allow additional features not provided on all printers to be used in a device-independent manner. Applications taking advantage of these functions are portable only among those devices that provide the additional feature. For example, paper tray selection functions are an extension to the protocol because not all devices support more than one paper tray. However, the protocol extension allows those devices that have more than one paper tray to be addressed in the same manner.

Exceptions are functions that allow applications to take advantage of unique or device-specific hardware features. Applications taking advantage of these functions are generally not portable from printer to printer.

Refer to the Programming Supplement for information on which extensions and exceptions to the protocol are supported by a particular device.

<a id="s-1-3"></a>
## 1.3 Relationship to the Printing Environment

The Digital ANSI-Compliant Printing Protocol recognizes a separation between document creation and printer management. In some printing environments, an application communicates directly with a printer connected to a port on a host computer. Sometimes, however, there is an intermediate entity called a driver, spooler, or **symbiont** between the application and the printer. This is often the case when several users share a device.

- The application is typically concerned with document creation, including page composition, font selection, and other document description, independent of the physical characteristics of the printer. The application may store the created document for later printing.

<a id="page-1-3"></a>

- The symbiont is any code or device that controls print-time functions, such as the physical configuration, printer memory configuration, and other printer management operations. The symbiont receives the printer's device attributes report, informs the user to load paper when necessary, or selects the proper paper tray, for example.

A separate symbiont or printer driver allows applications to drive several printers without requiring each application to manage the different physical characteristics of the printers.

In [Chapter 7](chapter-7-command-dictionary.md) of this document, each control function is labeled Symbiont or Application to specify which component should send the control function to perform the desired function.

**Note**

Digital does not recommend using symbiont commands in an application. Since the symbiont should be updated whenever a printer is released, the application can avoid making changes by not implementing symbiont functions in the application itself, or by putting the symbiont functions in a module that can be released in a separate revision when it is desirable to support another printer.

<a id="page-2-1"></a>

---

[← Preface](preface.md) · [Contents](README.md) · [2 Character Processing →](chapter-2-character-processing.md)
