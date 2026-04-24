# PSOC&trade; 4 HV: iso UART host with broadcast read/write command

This code example demonstrates iso UART **host** (master) operation using **broadcast read** and **broadcast write** commands in **raw mode**. The host communicates with a chain of iso UART **node** (slave) devices simultaneously using broadcast commands and toggles an onboard LED based on the LED state read from the nodes. By default, this example is configured for **two nodes** (`NUM_OF_NODES_IN_CHAIN = 2`), but the chain can be extended up to **29 nodes** (node IDs 1–29) by changing this macro in the *main.c* file.

The iso UART is a point-to-point differential current-edge-triggered UART interface designed for communication between battery management system (BMS) ICs, supporting high noise immunity through galvanic isolation. The **broadcast** feature allows the host to read from or write to the same SRAM address on **all nodes** in a single command frame, significantly reducing communication overhead in multi-node configurations. In **raw mode**, the host stores the entire received frame (node ID, address, data, and CRC) in SRAM, using three SRAM rows per frame, enabling software-level end-to-end integrity verification.

[View this README on GitHub.](https://github.com/Infineon/mtb-example-ce242670-isouart-broadcast-read-host)

[Provide feedback on this code example.](https://yourvoice.infineon.com/jfe/form/SV_1NTns53sK2yiljn?Q_EED=eyJVbmlxdWUgRG9jIElkIjoiQ0UyNDI2NzAiLCJTcGVjIE51bWJlciI6IjAwMi00MjY3MCIsIkRvYyBUaXRsZSI6IlBTT0MmdHJhZGU7IDQgSFY6IGlzbyBVQVJUIGhvc3Qgd2l0aCBicm9hZGNhc3QgcmVhZC93cml0ZSBjb21tYW5kIiwicmlkIjoic29yYS5zYXRvQGluZmluZW9uLmNvbSIsIkRvYyB2ZXJzaW9uIjoiMS4wLjAiLCJEb2MgTGFuZ3VhZ2UiOiJFbmdsaXNoIiwiRG9jIERpdmlzaW9uIjoiTUNEIiwiRG9jIEJVIjoiQVVUTyIsIkRvYyBGYW1pbHkiOiJBVVRPIFBTT0MifQ==)


## Requirements

- [ModusToolbox&trade;](https://www.infineon.com/modustoolbox) v3.7 or later (tested with v3.7)
- Board support package (BSP) minimum required version: 3.1.0
- Programming language: C
- Associated parts: [PSOC&trade; 4 HV MCU](https://www.infineon.com/products/microcontroller/32-bit-psoc-arm-cortex/psoc-4-hv-m0)


## Supported toolchains (make variable 'TOOLCHAIN')

- GNU Arm&reg; Embedded Compiler v14.2.1 (`GCC_ARM`) – Default value of `TOOLCHAIN`
- Arm&reg; Compiler v6.22 (`ARM`)
- IAR C/C++ Compiler v9.50.2 (`IAR`)


## Supported kits (make variable 'TARGET')

- [PSOC&trade; 4 HVPA-SPM 1.0 Evaluation Kit](https://www.infineon.com/design-resources/finder-selection-tools/evaluation-board) (`KIT_PSOC-HVPA-SPM1_LITE`) – Default value of `TARGET`


## Hardware setup

This code example requires at least three boards connected via the iso UART interface: one programmed as the **host** (this example) and two others as the **nodes** ([mtb-example-ce242661-isouart-node](https://github.com/Infineon/mtb-example-ce242661-isouart-node)). To add more nodes, connect additional boards in a daisy-chain and increase `NUM_OF_NODES_IN_CHAIN` in the *main.c* file accordingly (up to 29 nodes).

Connect the iso UART differential signal lines (IFL/IFH) between the host board and the first node board, and between the first node board and the second node board, using the iso UART-dedicated jumper included in the kit. The default topology is *Master-On-Top (MOT)*, where the host's Low interface connects to the first node's High interface, and the first node's Low interface connects to the second node's High interface. Ensure that both the boards are powered via their USB connections to the PC or through an external power supply.

**Figure 1. iso UART connection between host and nodes**

![](images/broadcast_boards.png)

> **Note:** Some of the PSOC&trade; 4 HV kits ship with KitProg2 installed. ModusToolbox&trade; requires KitProg3. Before using this code example, make sure that the board is upgraded to KitProg3. The tool and instructions are available in the [Firmware Loader](https://github.com/Infineon/Firmware-loader) GitHub repository. If you do not upgrade, you will see an error like "unable to find CMSIS-DAP device" or "KitProg firmware is out of date".


## Software setup

See the [ModusToolbox&trade; tools package installation guide](https://www.infineon.com/ModusToolboxInstallguide) for information about installing and configuring the tools package.

Install a terminal emulator if you do not have one. Instructions in this document use [Tera Term](https://teratermproject.github.io/index-en.html).

This example requires no additional software or tools.


## Using the code example


### Create the project

The ModusToolbox&trade; tools package provides the Project Creator as both a GUI tool and a command line tool.

<details><summary><b>Use Project Creator GUI</b></summary>

1. Open the Project Creator GUI tool

   There are several ways to do this, including launching it from the dashboard or from inside the Eclipse IDE. For more details, see the [Project Creator user guide](https://www.infineon.com/ModusToolboxProjectCreator) (locally available at *{ModusToolbox&trade; install directory}/tools_{version}/project-creator/docs/project-creator.pdf*)

2. On the **Choose Board Support Package (BSP)** page, select a kit supported by this code example. See [Supported kits](#supported-kits-make-variable-target)

   > **Note:** To use this code example for a kit not listed here, you may need to update the source files. If the kit does not have the required resources, the application may not work

3. On the **Select Application** page:

   a. Select the **Applications(s) Root Path** and the **Target IDE**

      > **Note:** Depending on how you open the Project Creator tool, these fields may be pre-selected for you

   b. Select this code example from the list by enabling its check box

      > **Note:** You can narrow the list of displayed examples by typing in the filter box

   c. (Optional) Change the suggested **New Application Name** and **New BSP Name**

   d. Click **Create** to complete the application creation process

</details>


<details><summary><b>Use Project Creator CLI</b></summary>

The 'project-creator-cli' tool can be used to create applications from a CLI terminal or from within batch files or shell scripts. This tool is available in the *{ModusToolbox&trade; install directory}/tools_{version}/project-creator/* directory.

Use a CLI terminal to invoke the 'project-creator-cli' tool. On Windows, use the command-line 'modus-shell' program provided in the ModusToolbox&trade; installation instead of a standard Windows command-line application. This shell provides access to all ModusToolbox&trade; tools. You can access it by typing "modus-shell" in the search box in the Windows menu. In Linux and macOS, you can use any terminal application.

The following example clones the "[iso UART host with broadcast read/write command](https://github.com/Infineon/mtb-example-ce242670-isouart-broadcast-read-host)" application with the desired name "isoUART_host_bc_rw" configured for the *KIT_PSOC-HVPA-SPM1_LITE* BSP into the specified working directory, *C:/mtb_projects*:

   ```
   project-creator-cli --board-id KIT_PSOC-HVPA-SPM1_LITE --app-id mtb-example-ce242670-isouart-broadcast-read-host --user-app-name isoUART_host_bc_rw --target-dir "C:/mtb_projects"
   ```

The 'project-creator-cli' tool has the following arguments:

Argument | Description | Required/optional
---------|-------------|-----------
`--board-id` | Defined in the <id> field of the [BSP](https://github.com/Infineon?q=bsp-manifest&type=&language=&sort=) manifest | Required
`--app-id`   | Defined in the <id> field of the [CE](https://github.com/Infineon?q=ce-manifest&type=&language=&sort=) manifest | Required
`--target-dir`| Specify the directory in which the application is to be created if you prefer not to use the default current working directory | Optional
`--user-app-name`| Specify the name of the application if you prefer to have a name other than the example's default name | Optional

<br>

> **Note:** The project-creator-cli tool uses the `git clone` and `make getlibs` commands to fetch the repository and import the required libraries. For details, see the "Project creator tools" section of the [ModusToolbox&trade; tools package user guide](https://www.infineon.com/ModusToolboxUserGuide) (locally available at {ModusToolbox&trade; install directory}/docs_{version}/mtb_user_guide.pdf).

</details>


### Open the project

After the project has been created, you can open it in your preferred development environment.


<details><summary><b>Eclipse IDE</b></summary>

If you opened the Project Creator tool from the included Eclipse IDE, the project will open in Eclipse automatically.

For more details, see the [Eclipse IDE for ModusToolbox&trade; user guide](https://www.infineon.com/MTBEclipseIDEUserGuide) (locally available at *{ModusToolbox&trade; install directory}/docs_{version}/mt_ide_user_guide.pdf*).

</details>


<details><summary><b>Visual Studio (VS) Code</b></summary>

Launch VS Code manually, and then open the generated *{project-name}.code-workspace* file located in the project directory.

For more details, see the [Visual Studio Code for ModusToolbox&trade; user guide](https://www.infineon.com/MTBVSCodeUserGuide) (locally available at *{ModusToolbox&trade; install directory}/docs_{version}/mt_vscode_user_guide.pdf*).

</details>


<details><summary><b>Arm&reg; Keil&reg; µVision&reg;</b></summary>

Double-click the generated *{project-name}.cprj* file to launch the Keil&reg; µVision&reg; IDE.

For more details, see the [Arm&reg; Keil&reg; µVision&reg; for ModusToolbox&trade; user guide](https://www.infineon.com/MTBuVisionUserGuide) (locally available at *{ModusToolbox&trade; install directory}/docs_{version}/mt_uvision_user_guide.pdf*).

</details>


<details><summary><b>IAR Embedded Workbench</b></summary>

Open IAR Embedded Workbench manually, and create a new project. Then select the generated *{project-name}.ipcf* file located in the project directory.

For more details, see the [IAR Embedded Workbench for ModusToolbox&trade; user guide](https://www.infineon.com/MTBIARUserGuide) (locally available at *{ModusToolbox&trade; install directory}/docs_{version}/mt_iar_user_guide.pdf*).

</details>


<details><summary><b>Command line</b></summary>

If you prefer to use the CLI, open the appropriate terminal, and navigate to the project directory. On Windows, use the command-line 'modus-shell' program; on Linux and macOS, you can use any terminal application. From there, you can run various `make` commands.

For more details, see the [ModusToolbox&trade; tools package user guide](https://www.infineon.com/ModusToolboxUserGuide) (locally available at *{ModusToolbox&trade; install directory}/docs_{version}/mtb_user_guide.pdf*).

</details>


## Operation

1. Connect the board to your PC using the provided USB cable through the KitProg3 USB connector

2. Open a terminal program and select the KitProg3 COM port. Set the serial port parameters to 8N1 and 115200 baud

3. Program the board using one of the following:

   <details><summary><b>Using Eclipse IDE</b></summary>

      1. Select the application project in the Project Explorer

      2. In the **Quick Panel**, scroll down, and click **\<Application Name> Program (KitProg3_MiniProg4)**
   </details>


   <details><summary><b>In other IDEs</b></summary>

   Follow the instructions in your preferred IDE.
   </details>


   <details><summary><b>Using CLI</b></summary>

     From the terminal, execute the `make program` command to build and program the application using the default toolchain to the default target. The default toolchain is specified in the application's Makefile but you can override this value manually:
      ```
      make program TOOLCHAIN=<toolchain>
      ```

      Example:
      ```
      make program TOOLCHAIN=GCC_ARM
      ```
   </details>


4. Ensure that the two node boards are connected and programmed with the companion iso UART node example. Each node must have the LED state SRAM address (`0x20`) accessible for read/write operations

5. After programming, the application starts automatically. Confirm that the **Starting ISOUART Host with broadcast read/write example** message is displayed on the host terminal

6. The host then performs the following operations:
   - Sends a **wake-up sequence** to bring up all nodes in the chain
   - **Enumerates** each node by assigning them unique node IDs (1 and 2) using the ``CONFIG`` command, with the second node marked as the final node
   - Enters a main loop that issues a **broadcast read** command to read the LED state from all nodes, **toggles the onboard LED** based on the data from the last node, and sends a **broadcast write** command with the inverted LED state back to all nodes

7. Confirm that the terminal output shows the received data from both nodes on each iteration, with alternating LED states:

   ```
   Starting ISOUART Host with broadcast read/write example
   Received address: 0x0020
   Received node ID: 1
   Received data: 0x0000
   Received CRC: 0x00XX

   Received address: 0x0020
   Received node ID: 2
   Received data: 0x0000
   Received CRC: 0x00XX

   LED state: OFF

   Received address: 0x0020
   Received node ID: 1
   Received data: 0xFFFF
   Received CRC: 0x00XX

   Received address: 0x0020
   Received node ID: 2
   Received data: 0xFFFF
   Received CRC: 0x00XX

   LED state: ON
   ```

   > **Note:** The CRC values shown above (`0x00XX`) are placeholders; actual values depend on the frame content

   Confirm that the onboard LED toggles accordingly on the host and node boards

   **Figure 2. iso UART host terminal output**

   ![](images/terminal-broadcast-read-write-host.png)

   **Figure 3. iso UART node terminal output**

   ![](images/terminal-broadcast-read-write-node.png)


## Debugging

You can debug the example to step through the code.


<details><summary><b>In Eclipse IDE</b></summary>

Use the **\<Application Name> Debug (KitProg3_MiniProg4)** configuration in the **Quick Panel**. For details, see the "Program and debug" section in the [Eclipse IDE for ModusToolbox&trade; user guide](https://www.infineon.com/MTBEclipseIDEUserGuide).

</details>


<details><summary><b>In other IDEs</b></summary>

Follow the instructions in your preferred IDE.

</details>


## Design and implementation

### Overview

The iso UART is a point-to-point differential current-edge-triggered UART interface supporting a **single-host/multiple-node** topology. The host device initiates all communication, and node devices respond. This code example implements the **host** (master) side using **broadcast read** and **broadcast write** commands in **raw mode**.

Unlike a standard read/write command that targets a single node, broadcast commands operate on **all nodes in the chain simultaneously**:

- **Broadcast read** (node ID = 63): The host reads the same SRAM address from all nodes. Each node responds sequentially, Node 1 transmits first, then Node 2, and so on. With each node monitoring, the bus for the previous node's reply to determine its turn
- **Broadcast write** (node ID = 63): The host writes the same data to the same SRAM address on all nodes. All nodes execute the write, but only the **final node** (the one with the Final Node flag set) sends a reply frame

This approach reduces the number of command frames needed when communicating with multiple nodes, which is especially valuable in BMS applications that periodically update and collect cell-level states across a chain of devices.

The host firmware performs the following:

1. Initializes the iso UART peripheral in host mode using the Device Configurator/BSP
2. Configures the host SRAM size to accommodate all broadcast read response frames
3. Enables the iso UART and transmits a one-shot **wake-up sequence** to bring up nodes
4. **Enumerates** each node by sending `CONFIG` commands that assign node IDs (1 and 2), a block ID, and the final-node flag to the last node
5. Enters a main loop that repeatedly:
   - Sends a **broadcast read** command to read the LED state from all nodes
   - Waits for the SRAM_FULL interrupt to indicate all reply frames have been received
   - Reads all raw frames from the host's SRAM, one frame per node
   - Verifies each frame's address and node ID, and checks for CRC errors
   - Toggles the onboard LED based on the last node's LED state and sends a **broadcast write** command with the inverted LED state back to all nodes

### iso UART host configuration

The iso UART host peripheral is configured using the Device Configurator. The key settings used in this example are:

**Table 1. iso UART host configuration parameters**

Parameter     | Value                            | Description
:------------ | :------------------------------- | :----------------------------------------------------------------------
Topology      | `CY_ISOUART_MOT` (Master-On-Top) | Host at top of chain, communicates via the Low interface
Receiver mode | `CY_ISOUART_RECEIVER_MODE_RAW`   | Entire frame (ID, address, data, CRC) is stored in SRAM (3 rows/frame)
Bit rate      | `CY_ISOUART_HOST_BITRATE_2_1MBPS`| 2.1 Mbps data rate
CRC policy    | `CY_ISOUART_CRC8_SAE_J1850`      | CRC-8 polynomial per SAE J1850
Block ID      | Enabled                          | Block ID addressing is used in command frames
Multi-read BC | Enabled                          | Broadcast multi-read capability is enabled in the peripheral

<br>

### Broadcast read/write feature

#### Broadcast read

When the host sends a read command with **node ID = 63** (broadcast), all nodes in the chain respond sequentially:

1. **Node 1** transmits its reply frame first
2. **Node 2** monitors the bus, detects that Node 1's reply has completed, and then transmits its own reply frame
3. This sequential process continues for each additional node in the chain

All reply frames are stored sequentially in the host's SRAM. In raw mode, each frame occupies 3 SRAM rows (address + node ID, data, CRC), and the `SRAM_FULL` interrupt is asserted only after all expected frames have been received.

The host then uses `Cy_ISOUART_HostReadSramRaw()` with a `packetNum` index (0 for Node 1, 1 for Node 2, etc.) to extract each node's `cy_stc_isouart_raw_frame_t` containing `addr`, `nodeId`, `data`, and `crc`.


#### Broadcast write

When the host sends a write command with **node ID = 63** (broadcast), the same data is written to the same SRAM address on all nodes simultaneously. However, only the **final node** in the chain (the node with the Final Node flag, `FN=1`, set during enumeration) sends a write-reply frame back to the host. If no node has `FN=1` set, a frame error occurs.


### Scalability

The number of nodes in the chain is controlled by the `NUM_OF_NODES_IN_CHAIN` macro in `main.c`. This example defaults to 2 nodes, but it can be set to any value from 1 to 29 (valid iso UART node IDs are 1–29; ID 0 is reserved for enumeration and ID 63 for broadcast). When changing this value, ensure that the following are also updated accordingly:

- **SRAM size:** The host SRAM must be large enough to hold all broadcast read response frames (see below)
- **Hardware:** Connect the corresponding number of node boards in a daisy-chain
- **Node firmware:** Each node board must be programmed with the companion node example


### SRAM allocation for broadcast read

The host must allocate enough SRAM to store all broadcast response frames before issuing a broadcast read command. In raw mode, each frame uses 3 SRAM rows:

```
Total SRAM rows = NUM_OF_NODES_IN_CHAIN × 3 (rows per frame in raw mode)
                = 2 × 3
                = 6 rows  (default for 2 nodes)
```

This is configured by calling `Cy_ISOUART_HostSetSramSize(ISOUART_HOST_HW, SRAM_SIZE_IFL, 0)` before enabling the iso UART, where `SRAM_SIZE_IFL = NUM_OF_NODES_IN_CHAIN × FRAME_NUM_PER_ADDR`. The second parameter (high SRAM size) is 0 because the MOT topology uses only the Low interface.

> **Note:** The iso UART host SRAM has a maximum capacity of 128 rows. In raw mode (3 rows per frame), this limits a single broadcast read to a maximum of 42 frames. For 29 nodes, the required SRAM is 29 × 3 = 87 rows, which is within this limit.


### Receiver modes

The iso UART host supports three receiver modes for handling node reply frames:

**Table 2. Receiver modes**

Mode     | SRAM usage          | Description
:------- | :------------------ | :----------------------------------------------------------------------------------------------------------------------
Register | None                | Reply data stored only in interface receive registers (**LOW_INTERFACE_READ**/**HIGH_INTERFACE_READ**); no SRAM is used
Unpacked | 1 row/frame       | Only the 16-bit data field is extracted and stored in SRAM
**Raw**  | **3 rows / frame**  | **The entire frame (ID, address, data, CRC) is stored in SRAM for end-to-end integrity checks (used in this example)**

<br>

Raw mode stores all frame fields in SRAM, allowing the host firmware to verify every aspect of the received frame in software, including the source node ID, target address, payload data, and CRC. This is particularly useful in safety-critical BMS applications where end-to-end data integrity must be verified at the application level.

The three SRAM rows per frame are laid out as follows:

**Table 3. SRAM row in raw mode**

SRAM row      | Content
:------------ | :--------------------------------------------------------------
Row N         | Address (bits [7:0]), Node ID (bits [15:8]), ECC (bits [31:25])
Row N+1       | Data (bits [15:0])
Row N+2       | CRC (bits [7:0])

<br>


### Initialization sequence

The initialization follows these steps:

1. `cybsp_init()`: Initializes the device clocks, pins, and peripherals. This internally calls `Cy_ISOUART_HostInit()` with the Device Configurator–generated configuration
2. `Cy_ISOUART_HostSetSramSize()`: Configures the host SRAM allocation to hold all broadcast read response frames (6 rows for the Low interface in this example)
3. `Cy_ISOUART_Enable()`: Enables the iso UART block
4. `Cy_ISOUART_SetInterruptMask(ISOUART_HOST_HW, 0)`: Disables all interrupts; this example uses polling
5. `Cy_ISOUART_HostEnableWakeSequence()`: Requests a one-shot wake-up sequence to be sent before the first command frame. The wake delay (`0x2EE0` = 12000 cycles at 24 MHz HFCLK ≈ 500 µs) allows nodes to initialize


### Node enumeration

Before communicating with nodes, the host must assign each node a unique ID. The host enumerates two nodes in a loop, sending a CONFIG command to the reserved address (`CY_ISOUART_ADDR_CONFIG` = `0x36`) for each node:

1. The host forms a 16-bit configuration word containing the **node ID** (bits [5:0]), **block ID** (bits [8:6]), and **final-node flag** (bit [11])
2. For Node 1: node ID = 1, final-node flag = 0 (not final)
3. For Node 2: node ID = 2, final-node flag = 1 (final node in the chain)
4. A write command is sent with `nodeId = 0` (enumeration ID) to address `CY_ISOUART_ADDR_CONFIG`
5. As the wake-up sequence is requested earlier, it is automatically transmitted before the first command frame
6. The host reads back the configuration from each newly assigned node ID using a read command. In raw mode, the reply occupies three SRAM rows; the data field is at offset +1, so the code uses `Cy_ISOUART_ReadSramRow16(ISOUART_HOST_HW, SRAM_DATA_PACKET)` to directly read the 16-bit configuration word from SRAM row 1
7. The host verifies that the node ID, block ID, and final-node flag in the read-back data match the intended values

> **Note:** The bit layout of the configuration word (shift values for block ID and final-node flag) is **device-specific**. This code example uses the layout for the **PSOC&trade; 4 HVPA‐SPM 1.0** (block ID starts at bit 6, final-node flag at bit 11). If you port this example to a different device variant, you must adjust these bit positions according to that device's reference manual.


### Host command flow

All iso UART communication is initiated by the host. This example uses two types of broadcast operations:

**Broadcast read** (`Cy_ISOUART_HostSendReadCommand` with node ID = 63):
- Requests all nodes in the chain to reply with the data at the specified SRAM address
- Nodes respond sequentially starting from Node 1, with each node synchronizing to the previous node's reply
- In raw mode, each node's reply frame (3 SRAM rows) is stored sequentially in the host's SRAM
- Completion is detected by polling for `CY_ISOUART_INTR_WRITE_COMPLETE` (command frame sent) followed by `CY_ISOUART_INTR_MASTER_LOW_SRAM_FULL` (all reply data stored in SRAM)
- After completion, the host reads each node's frame using `Cy_ISOUART_HostReadSramRaw()` with the packet number (0 for Node 1, 1 for Node 2)

**Broadcast write** (`Cy_ISOUART_HostSendWriteCommand` with node ID = 63):
- Writes the same 16-bit data value to the same SRAM address on all nodes simultaneously
- Only the final node (with FN=1) sends a write-reply frame
- Completion is detected by polling for `CY_ISOUART_INTR_WRITE_COMPLETE` followed by `CY_ISOUART_INTR_MASTER_LOW_FRAME_RECEIVED` (final node's reply received)

Both completion-wait functions implement a timeout (`REPLY_TIMEOUT_MS` = 100 ms) and assert if no reply is received.


### Interface side and topology

The iso UART host has two physical interfaces: **Low** and **High**. The interface used for communication depends on the chain topology.

**Table 4. Interface side and topology**

Topology | Interface used for node replies | Description
:------- | :------------------------------ | :-------------------------------------
MOT      | Low                             | Master-On-Top, chain extends downward
MOB      | High                            | Master-On-Bottom, chain extends upward
MOT_RING | Low (+ High for loopback)       | Master-On-Top with ring return path
MOB_RING | High (+ Low for loopback)       | Master-On-Bottom with ring return path

<br>

In this example, the interface side is set to `CY_ISOUART_IF_LOW` for the default MOT topology. When using a different topology, change the interface side argument passed to `Cy_ISOUART_HostReadSramRaw()` and SRAM size allocation in `Cy_ISOUART_HostSetSramSize()` according to **Table 4**.


### Main loop

The main loop repeats every 500 ms (`LOOP_INTERVAL_MS`) and performs the following:

1. **Broadcast read** the LED state (SRAM address `0x20`) from all nodes by sending a read command with node ID = 63
2. **Parse** the received raw frames from host SRAM:
   - `rawFrame[0]`: Frame from Node 1, verifies `addr` and `nodeId` fields, checks `CY_ISOUART_INTR_MASTER_CRC_ERROR` status
   - `rawFrame[1]`: Frame from Node 2, same verification
3. **Print** each node's address, node ID, data, and CRC to the terminal for diagnostic purposes
4. **Check** the LED state from the last node (`rawFrame[NUM_OF_NODES_IN_CHAIN - 1].data`):
   - If non-zero: Turn on the host's onboard LED and prepare `LED_OFF` (`0x0000`) as the next write value
   - If zero: Turn off the host's onboard LED and prepare `LED_ON` (`0xFFFF`) as the next write value
5. **Broadcast write** the inverted LED state to all nodes at SRAM address `0x20`

This creates an alternating LED toggle pattern synchronized across the host and all node boards.

> **Note:** In a typical BMS application, the host should periodically send a watchdog refresh command to the reserved watchdog address (`CY_ISOUART_ADDR_WDOG_CNT` = `0x3D`) to keep nodes awake. In this example, each node refreshes its own watchdog locally for simplicity.


### Resources and settings

**Table 5. Application resources**

Resource   | Alias/object   | Purpose
:--------- | :------------- | :----------------------------------------------------------------------------
ISOUART    | ISOUART_HOST   | iso UART peripheral configured in host mode (raw mode, broadcast enabled)
UART (SCB) | CYBSP_UART     | SCB UART used for debug output to a terminal emulator
GPIO       | CYBSP_USER_LED | Onboard LED toggled based on the LED state read from the nodes via broadcast

<br>

## Related resources

Resources  | Links
-----------|----------------------------------
Application notes  | [AN230264](https://documentation.infineon.com/psoc4atv/docs/ygz1669348171791) – Getting started with PSOC&trade; HVPA family <br> [AN0034](https://www.infineon.com/row/public/documents/10/42/infineon-an0034-getting-started-with-psoc-4-hv-ms-mcus-in-modustoolbox-applicationnotes-en.pdf) – Getting started with PSOC&trade; 4 HVMS and PSOC&trade; 4 HVPA MCUs in ModusToolbox&trade;
Code examples  | [Using ModusToolbox&trade;](https://github.com/Infineon/Code-Examples-for-ModusToolbox-Software) on GitHub
Device documentation | [PSOC&trade; 4 HVPA MCU reference manuals](https://documentation.infineon.com/psoc4atv/docs/vkg1670389100008) <br>[PSOC&trade; 4 HVPA datasheets](https://documentation.infineon.com/psoc4atv/docs/rsd1669346756301)
Development kits | Select your kits from the [Evaluation board finder](https://www.infineon.com/cms/en/design-support/finder-selection-tools/product-finder/evaluation-board)
Libraries on GitHub | [mtb-pdl-cat2](https://github.com/Infineon/mtb-pdl-cat2) – PSOC&trade; 4 Peripheral Driver Library (PDL)<br> [mtb-hal-cat2](https://github.com/Infineon/mtb-hal-cat2) – Hardware Abstraction Layer (HAL) library
Tools  | [ModusToolbox&trade;](https://www.infineon.com/modustoolbox) – ModusToolbox&trade; software is a collection of easy-to-use libraries and tools enabling rapid development with Infineon MCUs for applications ranging from wireless and cloud-connected systems, edge AI/ML, embedded sense and control, to wired USB connectivity using PSOC&trade; Industrial/IoT MCUs, AIROC&trade; Wi-Fi and Bluetooth&reg; connectivity devices, XMC&trade; Industrial MCUs, and EZ-USB&trade;/EZ-PD&trade; wired connectivity controllers. ModusToolbox&trade; incorporates a comprehensive set of BSPs, HAL, libraries, configuration tools, and provides support for industry-standard IDEs to fast-track your embedded application development

<br>


## Other resources

Infineon provides a wealth of data at [www.infineon.com](https://www.infineon.com) to help you select the right device, and quickly and effectively integrate it into your design.


## Document history

Document title: *CE242670* - *PSOC&trade; 4 HV: iso UART host with broadcast read/write command*

 Version | Description of change
 ------- | ---------------------
 1.0.0   | New code example
<br>


All referenced product or service names and trademarks are the property of their respective owners.

The Bluetooth&reg; word mark and logos are registered trademarks owned by Bluetooth SIG, Inc., and any use of such marks by Infineon is under license.

PSOC&trade;, formerly known as PSoC&trade;, is a trademark of Infineon Technologies. Any references to PSoC&trade; in this document or others shall be deemed to refer to PSOC&trade;.

---------------------------------------------------------

(c) 2026, Infineon Technologies AG, or an affiliate of Infineon Technologies AG. All rights reserved.
This software, associated documentation and materials ("Software") is owned by Infineon Technologies AG or one of its affiliates ("Infineon") and is protected by and subject to worldwide patent protection, worldwide copyright laws, and international treaty provisions. Therefore, you may use this Software only as provided in the license agreement accompanying the software package from which you obtained this Software. If no license agreement applies, then any use, reproduction, modification, translation, or compilation of this Software is prohibited without the express written permission of Infineon.
<br>
Disclaimer: UNLESS OTHERWISE EXPRESSLY AGREED WITH INFINEON, THIS SOFTWARE IS PROVIDED AS-IS, WITH NO WARRANTY OF ANY KIND, EXPRESS OR IMPLIED, INCLUDING, BUT NOT LIMITED TO, ALL WARRANTIES OF NON-INFRINGEMENT OF THIRD-PARTY RIGHTS AND IMPLIED WARRANTIES SUCH AS WARRANTIES OF FITNESS FOR A SPECIFIC USE/PURPOSE OR MERCHANTABILITY. Infineon reserves the right to make changes to the Software without notice. You are responsible for properly designing, programming, and testing the functionality and safety of your intended application of the Software, as well as complying with any legal requirements related to its use. Infineon does not guarantee that the Software will be free from intrusion, data theft or loss, or other breaches ("Security Breaches"), and Infineon shall have no liability arising out of any Security Breaches. Unless otherwise explicitly approved by Infineon, the Software may not be used in any application where a failure of the Product or any consequences of the use thereof can reasonably be expected to result in personal injury.