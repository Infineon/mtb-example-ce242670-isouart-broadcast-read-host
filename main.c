/******************************************************************************
 * File Name: main.c
 *
 * Description: iso UART host in raw mode example for PSOC4 HVPA-SPM1.0.
 *              Communicates with an iso UART node and toggles an LED
 *              based on the data received from the node.
 *
 * Related Document: See README.md
 *
 ******************************************************************************
 * (c) 2026, Infineon Technologies AG, or an affiliate of Infineon
 * Technologies AG. All rights reserved.
 * This software, associated documentation and materials ("Software") is
 * owned by Infineon Technologies AG or one of its affiliates ("Infineon")
 * and is protected by and subject to worldwide patent protection, worldwide
 * copyright laws, and international treaty provisions. Therefore, you may use
 * this Software only as provided in the license agreement accompanying the
 * software package from which you obtained this Software. If no license
 * agreement applies, then any use, reproduction, modification, translation, or
 * compilation of this Software is prohibited without the express written
 * permission of Infineon.
 *
 * Disclaimer: UNLESS OTHERWISE EXPRESSLY AGREED WITH INFINEON, THIS SOFTWARE
 * IS PROVIDED AS-IS, WITH NO WARRANTY OF ANY KIND, EXPRESS OR IMPLIED,
 * INCLUDING, BUT NOT LIMITED TO, ALL WARRANTIES OF NON-INFRINGEMENT OF
 * THIRD-PARTY RIGHTS AND IMPLIED WARRANTIES SUCH AS WARRANTIES OF FITNESS FOR A
 * SPECIFIC USE/PURPOSE OR MERCHANTABILITY.
 * Infineon reserves the right to make changes to the Software without notice.
 * You are responsible for properly designing, programming, and testing the
 * functionality and safety of your intended application of the Software, as
 * well as complying with any legal requirements related to its use. Infineon
 * does not guarantee that the Software will be free from intrusion, data theft
 * or loss, or other breaches ("Security Breaches"), and Infineon shall have
 * no liability arising out of any Security Breaches. Unless otherwise
 * explicitly approved by Infineon, the Software may not be used in any
 * application where a failure of the Product or any consequences of the use
 * thereof can reasonably be expected to result in personal injury.
 *****************************************************************************/

/******************************************************************************
 * Include header files
 *****************************************************************************/
#include "cy_pdl.h"
#include "cybsp.h"
#include "cy_retarget_io.h"

/******************************************************************************
 * Macros
 *****************************************************************************/
/* Number of nodes in the iso UART daisy-chain.
 * Default: 2 nodes. Can be set from 1 to 29 (valid node IDs are 1-29).
 * When changing this value, ensure enough node boards are connected in the
 * chain and that the host SRAM can accommodate all broadcast read responses
 * (SRAM_SIZE_IFL = NUM_OF_NODES_IN_CHAIN * FRAME_NUM_PER_ADDR). */
#define NUM_OF_NODES_IN_CHAIN (2u)

#define BLOCK_ID            (0u)
#define NODE_ID             (NUM_OF_NODES_IN_CHAIN)

/* LED command values */
#define LED_ON              (0xFFFFu)
#define LED_OFF             (0x0000u)

/* Reserved ID for enumeration command (node ID must be 0) */
#define ID_FOR_READ_CONFIG  (0u)

/* Wakeup delay count for 500us at 24MHz HFCLK (0x2EE0 = 12000 cycles) */
#define WAKEUP_DELAY_COUNT  (0x2EE0u)

/* ISOUART address for LED command */
#define EXAMPLE_ISOUART_ADDR_LED    (0x20)

/* Main loop interval [ms] */
#define LOOP_INTERVAL_MS    (500u)

/* Timeout duration [ms] to wait for node reply after host transmission completes */
#define REPLY_TIMEOUT_MS    (100u)

/* Delay [ms] after receiving a frame before next operation */
#define POST_FRAME_DELAY_MS (10u)

/* Reserved ID for broadcast command */
#define ID_FOR_BC (63u)

#define FRAME_NUM_PER_ADDR (3u)
#define SRAM_SIZE_IFL (NUM_OF_NODES_IN_CHAIN * FRAME_NUM_PER_ADDR)

/* For raw mode, three SRAM address rows are used for each frame and read data
 * is stored in SRAM address with offset 1. */
#define SRAM_ADDR (0u)
#define SRAM_DATA_PACKET (SRAM_ADDR + 1)

/******************************************************************************
 * Function Prototypes
 *****************************************************************************/
static void WaitForWriteCompletion(void);
static void WaitForReplyFrame(void);
static void WaitForReadCompletion(void);

/******************************************************************************
 * Function Definitions
 *****************************************************************************/

/******************************************************************************
 * Function Name: main
 ******************************************************************************
 * Summary:
 *   1. Initializes the device and board peripherals.
 *   2. Enables the ISOUART and sends wakeup sequence.
 *   3. Enumerates the node in the chain (CONFIG command).
 *   4. Continuously reads and writes LED state commands.
 *
 * Parameters:
 *  none
 *
 * Return:
 *  int
 *
 *****************************************************************************/
int main(void)
{
    cy_rslt_t result;
    cy_stc_scb_uart_context_t UART_context;
    uint32_t nodeIdInChain[NUM_OF_NODES_IN_CHAIN];

    /* Initialize the device and board peripherals */
    result = cybsp_init();
    if (result != CY_RSLT_SUCCESS)
    {
        CY_ASSERT(0);
    }

    /* Enable global interrupts */
    __enable_irq();

    /* Initialize retarget-io for printf */
    Cy_SCB_UART_Init(CYBSP_UART_HW, &CYBSP_UART_config, &UART_context);
    Cy_SCB_UART_Enable(CYBSP_UART_HW);
    cy_retarget_io_init(CYBSP_UART_HW);
    printf("Starting ISOUART Host with broadcast read/write example\r\n");

    /* Allocate SRAM for multi-read */
    Cy_ISOUART_HostSetSramSize(ISOUART_HOST_HW, SRAM_SIZE_IFL, 0u);

    /* Enable the ISOUART */
    Cy_ISOUART_Enable(ISOUART_HOST_HW);

    /* Do not use interrupts. Use polling instead */
    Cy_ISOUART_SetInterruptMask(ISOUART_HOST_HW, 0);

    /**************************************************************************
     * For 1st command, need to enable wakeup sequence to awake nodes in the
     * chain.
     * This request is oneshot, and no need to send the wakeup sequence
     * other than 1st command. The wakeup delay depends on nodes in the chain,
     * the delay allows nodes to set themselves up to react to commands.
     * For PSOC4 HVPA SPM 1.0 minimal 500us delay is enough.
     *************************************************************************/
    Cy_ISOUART_HostEnableWakeSequence(ISOUART_HOST_HW, WAKEUP_DELAY_COUNT);

    /**************************************************************************
     * Enumerate nodes in the chain.
     * This example uses only one node, but this step is necessary to apply
     * node ID to the node and make the node ready for communication.
     *************************************************************************/
    {
        /* Configure all nodes in the chain */
        for (uint8_t i = 0; i < NUM_OF_NODES_IN_CHAIN; i++)
        {
            /* Issue CONFIG command into the bus.
             * Node ID in the enumeration command must be 0.
             * Prior to the command frame, requested wakeup sequence will be sent.
             */
            nodeIdInChain[i] = i + 1;
            uint8_t isFinalNode = (i == (NUM_OF_NODES_IN_CHAIN - 1)) ? true : false;
            /* CONFIG command data bit layout for PSOC4 HVPA SPM 1.0:
             *   Bits [5:0]  = Node ID
             *   Bits [8:6]  = Block ID
             *   Bit  [11]   = Final Node flag
             * Note: This bit layout is device-specific. If porting to a different
             * device variant, adjust the shift values according to that device's
             * Reference Manual. */
            uint16_t configData = (uint16_t)(nodeIdInChain[i] | (BLOCK_ID << 6) | (isFinalNode << 11));

            Cy_ISOUART_HostSendWriteCommand(ISOUART_HOST_HW, BLOCK_ID, ID_FOR_READ_CONFIG,
                                            CY_ISOUART_ADDR_CONFIG, configData);
            WaitForWriteCompletion();

            /* Read back the CONFIG data by issuing a read command and checking SRAM content.
             * This step is not mandatory. It is for verifying the communication with node
             * and ensuring the node is configured correctly. */
            Cy_ISOUART_HostSendReadCommand(ISOUART_HOST_HW, BLOCK_ID, nodeIdInChain[i], CY_ISOUART_ADDR_CONFIG);
            WaitForReplyFrame();

            const uint16_t readData = Cy_ISOUART_ReadSramRow16(ISOUART_HOST_HW, SRAM_DATA_PACKET);

            /* CONFIG command data bit layout (refer to device TRM for bit positions):
             * Bits [5:0]  = Node ID
             * Bits [8:6]  = Block ID
             * Bit  [11]   = Final Node flag
             */
            uint8_t readNodeId = (uint8_t)((readData >> 0) & 0x3F);
            uint8_t readBlockId = (uint8_t)((readData >> 6) & 0x7);
            bool readIsFinalNode = (bool)((readData >> 11) & 0x1);

            if ((nodeIdInChain[i] != readNodeId) ||
                (BLOCK_ID != readBlockId) ||
                (isFinalNode != readIsFinalNode))
            {
                /* Block ID, node ID, or final node flag mismatch */
                CY_ASSERT(0);
            }
        }
    }

    for (;;)
    {
        /* Normally, needs to send WDG command cyclically to nodes to continue awaking nodes.
         * In this case, node feeds WDG by itself. */

        /* Send broadcast read command to read LED state from node */
        Cy_ISOUART_HostSendReadCommand(ISOUART_HOST_HW, BLOCK_ID, ID_FOR_BC, EXAMPLE_ISOUART_ADDR_LED);
        WaitForReadCompletion();

        cy_stc_isouart_raw_frame_t rawFrame[NUM_OF_NODES_IN_CHAIN];

        for (uint8_t i = 0; i < NUM_OF_NODES_IN_CHAIN; i++)
        {
            /* Read stored data from SRAM (raw mode).
             * Interface side is CY_ISOUART_IF_LOW for MOT topology.
             * For other topologies:
             *   MOB      => CY_ISOUART_IF_HIGH
             *   MOT_RING => CY_ISOUART_IF_LOW
             *   MOB_RING => CY_ISOUART_IF_LOW
             */
            Cy_ISOUART_HostReadSramRaw(ISOUART_HOST_HW, CY_ISOUART_IF_LOW, i, &rawFrame[i]);

            /* ID check */
            if ((EXAMPLE_ISOUART_ADDR_LED != rawFrame[i].addr) &&
                (nodeIdInChain[i] != rawFrame[i].nodeId))
            {
                /* Address or node ID mismatch */
                printf("Received unexpected frame: address=0x%02X, nodeId=%d\r\n", rawFrame[i].addr, rawFrame[i].nodeId);
                CY_ASSERT(0);
            }
            else
            {
                printf("Received address: 0x%04X\r\n", rawFrame[i].addr);
                printf("Received node ID: %d\r\n", rawFrame[i].nodeId);
                printf("Received data: 0x%04X\r\n", rawFrame[i].data);
            }

            /* CRC error check */
            uint32_t errStatus = Cy_ISOUART_GetInterruptStatus(ISOUART_HOST_HW);
            if ((errStatus & CY_ISOUART_INTR_MASTER_CRC_ERROR) != 0u)
            {
                printf("CRC error detected in the received frame\r\n");
                CY_ASSERT(0);
            }
            else
            {
                printf("Received CRC: 0x%04X\r\n\n", rawFrame[i].crc);
            }
        }

        /* Check LED state of the last Node in the chain */
        uint16_t ledCommand = rawFrame[NUM_OF_NODES_IN_CHAIN - 1].data;
        if (ledCommand != 0u)
        {
            Cy_GPIO_Set(CYBSP_USER_LED_PORT, CYBSP_USER_LED_PIN);
            ledCommand = LED_OFF;
            printf("LED state: ON\r\n\n");
        }
        else
        {
            Cy_GPIO_Clr(CYBSP_USER_LED_PORT, CYBSP_USER_LED_PIN);
            ledCommand = LED_ON;
            printf("LED state: OFF\r\n\n");
        }

        /* Send write command to update LED state on node */
        Cy_ISOUART_HostSendWriteCommand(ISOUART_HOST_HW, BLOCK_ID, ID_FOR_BC,
                                        EXAMPLE_ISOUART_ADDR_LED, ledCommand);
        WaitForWriteCompletion();
        Cy_SysLib_Delay(LOOP_INTERVAL_MS);
    }
}

/******************************************************************************
 * Function Name: WaitForWriteCompletion
 ******************************************************************************
 * Summary:
 *   Waits for write command completion by polling.
 *   Phase 1: Waits for WRITE_COMPLETE (host has finished sending the command frame).
 *   Phase 2: Waits for FRAME_RECEIVED (node reply) with timeout.
 *   Asserts on timeout if no node reply is received.
 *
 *   The receiving I/F side depends on the topology:
 *   - MOT      => received by LOW I/F
 *   - MOB      => received by HIGH I/F
 *   - MOT_RING => received by HIGH I/F
 *   - MOB_RING => received by LOW I/F
 *
 * Parameters:
 *  none
 *
 * Return:
 *  void
 *
 *****************************************************************************/
static void WaitForWriteCompletion(void)
{
    uint32_t intrStatus = 0u;

    /* Phase 1: Wait for WRITE_COMPLETE - host has finished sending the command frame */
    do
    {
        intrStatus = Cy_ISOUART_GetInterruptStatus(ISOUART_HOST_HW);
    } while ((intrStatus & CY_ISOUART_INTR_WRITE_COMPLETE) == 0u);

    Cy_ISOUART_ClearInterrupt(ISOUART_HOST_HW, CY_ISOUART_INTR_WRITE_COMPLETE);

    /* Phase 2: Wait for FRAME_RECEIVED (node reply) with timeout */
    for (uint32_t elapsed = 0u; elapsed < REPLY_TIMEOUT_MS; elapsed++)
    {
        intrStatus = Cy_ISOUART_GetInterruptStatus(ISOUART_HOST_HW);
        if ((intrStatus & CY_ISOUART_INTR_MASTER_LOW_FRAME_RECEIVED) != 0u)
        {
            Cy_ISOUART_ClearInterrupt(ISOUART_HOST_HW, CY_ISOUART_INTR_MASTER_LOW_FRAME_RECEIVED);
            Cy_SysLib_Delay(POST_FRAME_DELAY_MS);
            return;
        }
        Cy_SysLib_Delay(1u);
    }

    /* Timeout: No node reply received */
    CY_ASSERT(0);
}

/******************************************************************************
 * Function Name: WaitForReplyFrame
 ******************************************************************************
 * Summary:
 *   Wrapper for WaitForWriteCompletion. Used after a read command
 *   that stores data via Cy_ISOUART_ReadSramRow16 (single-frame read).
 *   For multi-read, use WaitForReadCompletion instead.
 *
 * Parameters:
 *  none
 *
 * Return:
 *  void
 *
 *****************************************************************************/
static void WaitForReplyFrame(void)
{
    WaitForWriteCompletion();
}

/******************************************************************************
 * Function Name: WaitForReadCompletion
 ******************************************************************************
 * Summary:
 *   Waits for read command completion by polling.
 *   Phase 1: Waits for WRITE_COMPLETE (host has finished sending the command frame).
 *   Phase 2: Waits for SRAM_FULL (read data stored in SRAM) with timeout.
 *   Asserts on timeout if no node reply is received.
 *
 *   The receiving I/F side depends on the topology:
 *   - MOT      => received by LOW I/F
 *   - MOB      => received by HIGH I/F
 *   - MOT_RING => received by HIGH I/F
 *   - MOB_RING => received by LOW I/F
 *
 * Parameters:
 *  none
 *
 * Return:
 *  void
 *
 *****************************************************************************/
static void WaitForReadCompletion(void)
{
    uint32_t intrStatus = 0u;

    /* Phase 1: Wait for WRITE_COMPLETE - host has finished sending the command frame */
    do
    {
        intrStatus = Cy_ISOUART_GetInterruptStatus(ISOUART_HOST_HW);
    } while ((intrStatus & CY_ISOUART_INTR_WRITE_COMPLETE) == 0u);

    Cy_ISOUART_ClearInterrupt(ISOUART_HOST_HW, CY_ISOUART_INTR_WRITE_COMPLETE);

    /* Phase 2: Wait for SRAM_FULL (read data stored) with timeout */
    for (uint32_t elapsed = 0u; elapsed < REPLY_TIMEOUT_MS; elapsed++)
    {
        intrStatus = Cy_ISOUART_GetInterruptStatus(ISOUART_HOST_HW);
        if ((intrStatus & CY_ISOUART_INTR_MASTER_LOW_SRAM_FULL)  != 0u ||
            (intrStatus & CY_ISOUART_INTR_MASTER_HIGH_SRAM_FULL) != 0u)
        {
            Cy_ISOUART_ClearInterrupt(ISOUART_HOST_HW, CY_ISOUART_INTR_MASTER_LOW_SRAM_FULL |
                                                       CY_ISOUART_INTR_MASTER_HIGH_SRAM_FULL);
            Cy_SysLib_Delay(POST_FRAME_DELAY_MS);
            return;
        }
        Cy_SysLib_Delay(1u);
    }

    /* Timeout: No node reply received */
    CY_ASSERT(0);
}

/* [] END OF FILE */
