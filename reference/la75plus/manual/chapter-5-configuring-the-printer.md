[← 4 Using Fonts](chapter-4-using-fonts.md) · [Contents](README.md) · [6 Maintaining the Printer →](chapter-6-maintaining-the-printer.md)

# 5 Configuring the Printer

<a id="page-5-1"></a>

<a id="s-5-1"></a>
## 5.1 What is Configuration?

This chapter describes how to set up or configure the LA75 Plus, so that the printer and your computer system can communicate correctly with each other.

Communication between the two requires that both the computer operating system and the printer have the same communication settings or features. The most important of these are protocol, baud rate, and data bits and parity. You may also need to change some of the printer's other features depending on your hardware and software requirements. (See [Chapter 7](chapter-7-reference-information.md) for a complete list of printer features.)

Set-up mode allows you to access the LA75 Plus's configuration memory. The memory stores a list of all the printer's features and values, as well as the values that you have chosen to run the printer. The set-up controls which are discussed in [Section 5.3](#s-5-3), allow you to access set-up mode.

<a id="page-5-2"></a>

<a id="s-5-1-1"></a>
### 5.1.1 Determining the Printer's Configuration

Check your computer system's documentation to determine what your system requirements are for protocol, baud rate, and data bits and parity. (These are, respectively, Generic Features 1, 7, and 8 in Set-up.)

You can see what is programmed into your LA75 Plus's set-up memory by following these instructions:

1. Turn the power switch to 0 (off).

2. Press and hold the Set-up switch while you set the power switch to 1 (on).

   The LA75 Plus prints a list of what is in its set-up memory. See the tables in [Section 7.4](chapter-7-reference-information.md#s-7-4) in [Chapter 7](chapter-7-reference-information.md) for examples of what information is stored in set-up memory.

3. Press the Set-up switch to exit Set-up mode.

4. Compare the printer's current configuration with the requirements of your computer or video terminal. Read [Section 5.3](#s-5-3) if you need to change the printer's set-up memory.

![Figure on page 5–2](images/page-068-1.png)

<a id="page-5-3"></a>

<a id="s-5-2"></a>
## 5.2 Features and Values

Each of the LA75 Plus's features stored in its set-up memory has at least two values. (See [Section 7.4](chapter-7-reference-information.md#s-7-4) in [Chapter 7](chapter-7-reference-information.md)). A value is an option or choice within each feature.

The features are organized into three groups as follows:

- Generic

- DEC (specific to Digital protocol)

- X24 (specific to IBM Proprinter X24E)

When you are in set-up mode, you can change the value for any feature. Changing the set-up memory changes the way the printer runs and how it communicates with your host computer.

*The following example illustrates the difference between a feature and a value:*

The set-up menu gives you seven choices for the baud-rate feature. Baud rate is the speed at which the printer can receive data from your host computer. The printer's baud rate is factory-set at 4800 bits per second.

If your host computer's baud rate is set at 1200 bits per second, you will need to change the LA75 Plus's baud rate from 4800 to 1200 in order to have accurate communication between your host computer and the printer.

In this example, baud rate is the feature; 4800 and 1200 are the values.

<a id="page-5-4"></a>

<a id="s-5-3"></a>
## 5.3 Set-up Mode Switches and Indicators

In set-up mode, the control panel performs the functions that appear in letters and arrows below the switches.

**Set-up Switch**

To put the printer in set-up mode, press the Set-up switch while turning the printer on. After you have changed the printer's configuration, press the Set-up switch again to save the new values and to exit set-up mode.

**Up-arrow and Down-arrow Switches**

Press the Up-arrow and Down-arrow switches respectively upwards and downwards through the features when you are setting the printer's configuration.

**Right-arrow and Left-arrow Switches**

Press the Right-arrow and Left-arrow switches to scan respectively forwards and backwards through the values when you are setting the printer's configuration.

<a id="s-5-3-1"></a>
### 5.3.1 Changing the Printer's Configuration (Set-up Mode)

**Note:** Before beginning the set-up procedure, make sure that the power switch is set to 0 (off) and that paper is advanced to the print position.

1. Press and hold down the Set-up switch while setting the power switch to 1 (on).

   The Serial Port and Draft indicators flash.

   The printer automatically does the following:

- Prints a list of the features and values stored in its memory. (See [Section 7.4](chapter-7-reference-information.md#s-7-4) in [Chapter 7](chapter-7-reference-information.md).)

- Prints the first feature in the list (Protocol: DEC Emulation, or port-dependant).

2. Press the Right-arrow or Left-arrow switch to select the next or previous value.

3. Press the Up-arrow or Down-arrow switch to access the feature you wish to change.

<a id="page-5-5"></a>

**Note the following:**

- If the first value Protocol is set to DEC, only the DEC and Generic group features are accessible in Step 3.

- If the first value Protocol is set to X24, only the X24 and Generic group features are accessible in Step 3.

- If the communication is port-dependant, all features are accessible.

<a id="s-5-3-2"></a>
### 5.3.2 Saving New Values and Exiting Set-up Mode

Press the Set-up switch once to store your set-up changes in the printer's memory.

The printer automatically returns to print mode.

**Note:** If the power is turned off before the Set-up switch is pressed, no changes are stored in the printer's memory.

<a id="s-5-4"></a>
## 5.4 Protocol Selection

The protocol that is active at power-up is selected through Generic Feature 1 in Set-up. When this feature is selected, the protocol is determined at power-up by the following rules:

- If the Port Selection feature is set to "Serial Port", the DEC protocol is selected.

- If the Port Selection feature is set to "Parallel Port", the IBM Proprinter protocol is selected.

- If the Port Selection feature is set to "Automatic", the first active port will determine the selected protocol:

- If the first active port is the serial port, the DEC protocol is selected.

- If the first active port is the parallel port, the IBM Proprinter protocol is selected.

- After a protocol is selected, a new selection can only be done through software commands, or through the Protocol switch on the control panel.

<a id="page-6-1"></a>

---

[← 4 Using Fonts](chapter-4-using-fonts.md) · [Contents](README.md) · [6 Maintaining the Printer →](chapter-6-maintaining-the-printer.md)
