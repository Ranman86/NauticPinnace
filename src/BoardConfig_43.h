#pragma once
// ============================================================
// BoardConfig_43.h – Pin definitions for Waveshare ESP32-S3-Touch-LCD-4.3
//
// 4.3" 800x480 IPS, 16-bit RGB parallel (ST7262-class panel: no 3-wire SPI
// init exists anywhere on this board's schematic or in Waveshare's own demo
// code - RGB timing alone brings the panel up, same as the 7B/5B).
//
// Sources, in order of trust:
//   - The real schematic, read directly: files.waveshare.com/wiki/
//     ESP32-S3-Touch-LCD-4.3/manual/ESP32-S3-Touch-LCD-4.3-Sch.pdf
//   - Waveshare's own Arduino demo: github.com/waveshareteam/
//     ESP32-S3-Touch-LCD-4.3, examples/Arduino/examples/{08_DrawColorBar,
//     06_TWAItransmit,07_TWAIreceive,02_RS485_Test}
//   - The CH422G datasheet: files.waveshare.com/wiki/common/CH422DS1_EN.pdf
// NOT the wiki page's own pin tables: its CAN table (GPIO15/16) is WRONG -
// contradicted by both the schematic and the vendor's own TWAI example. See
// the CAN section below.
//
// Differences from the 5B (see BoardConfig_5B.h) — the closest sibling:
//   • Panel is 800x480, not 1024x600 - this board DOES get the 7B/5B's
//     rail+sidebar chrome (BOARD_PANEL_RAIL_SIDEBAR, see the UI7_* constants
//     below), just at 800px proportions (88+480+232) instead of 1024px ones
//     (88+600+336), and WITHOUT the 600-native zoom stage
//     (BOARD_PANEL_1024X600): the instrument square renders native/unzoomed
//     at 480x480, pixel-identical to the 4" board's screens.
//   • CAN shares the native-USB pins (GPIO19/20) through an FSUSB42UMX
//     analog switch (U13), gated by EXIO5 - exactly the 7B's EXIO_USB_CAN
//     pattern, which the 5B does not have. RS485 is separate, dedicated,
//     unmuxed GPIO15/16 (SP3485, U7) - NOT shared with CAN on this board,
//     despite what the wiki's CAN table implies.
//   • The CH422G here must be ACTIVELY DRIVEN (backlight, both resets, and
//     critically EXIO5 for CAN mode) - unlike the 5B, which gets away with
//     leaving every expander pin as an input because it has no mux to
//     switch and ships with usable power-on-default levels. See
//     DisplaySetup_7B.cpp's CH422G real-output-write path.
// ============================================================

// --- LCD panel geometry ------------------------------------------------------
#define LCD_WIDTH      800
#define LCD_HEIGHT     480

// --- Rail + sidebar chrome layout --------------------------------------------
// [ nav rail 88 | instrument center 480 | data sidebar 232 ] = 800, full
// height. Same names/shape as BoardConfig_7B.h's three-column constants
// (SideBar.cpp/DisplayManager.cpp key off these names under
// BOARD_PANEL_RAIL_SIDEBAR, not off the board identity) - only the numbers
// differ. UI7_RAIL_W is a human-factors constant (glove-friendly button
// width), not a proportion of panel width, so it stays 88 here too.
// UNLIKE the 7B/5B, UI7_CENTER_W == UI7_CONTENT_SIZE: this board does NOT
// set BOARD_PANEL_1024X600, so Theme.h's SCREEN_W/H stay 480 (no 600-native
// zoom) - the instrument square already fills the center column exactly,
// pixel-identical to the 4" board's screens.
#define UI7_RAIL_W      88
#define UI7_CENTER_X    UI7_RAIL_W
#define UI7_CENTER_W    480
#define UI7_SIDEBAR_X   (UI7_CENTER_X + UI7_CENTER_W)
#define UI7_SIDEBAR_W   (LCD_WIDTH - UI7_SIDEBAR_X)
#define UI7_CONTENT_SIZE 480
#define UI7_CONTENT_X   (UI7_CENTER_X + (UI7_CENTER_W - UI7_CONTENT_SIZE) / 2)
#define UI7_CONTENT_Y   ((LCD_HEIGHT - UI7_CONTENT_SIZE) / 2)
// 256 = 1:1 - no zoom stage on this board (UI7_CENTER_W already equals
// UI7_CONTENT_SIZE, so there is nothing to zoom up to).
#define UI7_CONTENT_ZOOM  256

// --- RGB panel timings -------------------------------------------------------
// Verbatim from Waveshare's own 08_DrawColorBar/waveshare_lcd_port.h for this
// exact board (EXAMPLE_LCD_RGB_TIMING_*). Not the wiki's "21 MHz / 41 fps"
// prose, which doesn't match any value in the vendor's own code.
#define LCD_PCLK_HZ    (16 * 1000 * 1000)
#define LCD_HSYNC_PULSE   4
#define LCD_HSYNC_BACK    8
#define LCD_HSYNC_FRONT   8
#define LCD_VSYNC_PULSE   4
#define LCD_VSYNC_BACK    8
#define LCD_VSYNC_FRONT   8
#define LCD_RGB_DATA_WIDTH 16
#define LCD_FRAME_BUFFERS   2
#define LCD_BOUNCE_BUF     (LCD_WIDTH * 10)   // vendor's EXAMPLE_LCD_RGB_BOUNCE_BUFFER_SIZE
// Polarities: not stated by the vendor example's port header directly: start
// from the 7B/5B-proven combination (de_idle_high=0 is the one that matters)
// and confirm on the real panel during bring-up, same as every other board
// here required.
#define LCD_DE_IDLE_HIGH     0
#define LCD_PCLK_ACTIVE_NEG  1
#define LCD_SYNC_IDLE_LOW    0

// --- LCD RGB parallel bus ----------------------------------------------------
// Confirmed TWICE independently: against the schematic's WROOM-1/2<->LCD
// pin table, and it is pin-for-pin identical to the 5B's bus (same base PCB
// design across this board family).
#define LCD_VSYNC       3
#define LCD_HSYNC      46
#define LCD_DE          5
#define LCD_PCLK        7
#define LCD_DISP       -1              // not wired directly; backlight via EXIO2
#define LCD_RST        -1              // via IO expander, see EXIO_LCD_RST
// DATA0-15: B3 B4 B5 B6 B7 | G2 G3 G4 G5 G6 G7 | R3 R4 R5 R6 R7
#define LCD_D0         14   // B3
#define LCD_D1         38   // B4
#define LCD_D2         18   // B5
#define LCD_D3         17   // B6
#define LCD_D4         10   // B7
#define LCD_D5         39   // G2
#define LCD_D6          0   // G3   <-- also the BOOT button: never poll it
#define LCD_D7         45   // G4
#define LCD_D8         48   // G5
#define LCD_D9         47   // G6
#define LCD_D10        21   // G7
#define LCD_D11         1   // R3
#define LCD_D12         2   // R4
#define LCD_D13        42   // R5
#define LCD_D14        41   // R6
#define LCD_D15        40   // R7

// --- CH422G IO expander (shared I2C bus with the touch controller) -----------
// A REAL CH422G (schematic: U11, genuine 16-pin CH422G pinout - IO0-7, OC0-3,
// SCL, SDA, VCC, GND - not the 7B's disguised CH32V003). Protocol confirmed
// from the CH422G datasheet directly (not from on-chip register-map guesses):
// it is NOT addr+register - each "command" is its own fake 7-bit I2C address,
// formed by the datasheet's command byte with the R/W bit stripped off:
//   0x48 write -> addr 0x24  Set System Parameter: [SLEEP]00[OD_EN]0[A_SCAN]0[IO_OE]
//   0x4D read  -> addr 0x26  Read IO7-IO0 input levels
//   0x46 write -> addr 0x23  Set OC3-OC0 output levels (unused on this board)
//   0x70 write -> addr 0x38  Set IO7-IO0 OUTPUT levels (only takes effect once IO_OE=1)
// The 5B's existing code only ever uses 0x24 (to force IO_OE=0, i.e. all
// inputs) and 0x26 (read back) because that board never needs to drive a
// pin. This board does (backlight, both resets, and EXIO5 for CAN), so it
// also needs 0x38 - new to this codebase, see DisplaySetup_7B.cpp.
#define EXIO_REAL_CH422G  1
#define CH422_I2C_SDA   8
#define CH422_I2C_SCL   9
#define CH422G_ADDR_SYS 0x24   // write: system parameters (IO_OE/A_SCAN/OD_EN/SLEEP)
#define CH422G_ADDR_OUT 0x38   // write: IO7..IO0 output levels
#define CH422G_ADDR_IN  0x26   // read:  IO7..IO0 pin levels
// Alias for DisplaySetup_7B.cpp's board-generic ACK probe (exioWaitReady),
// which just needs to know the expander answers at all - same address as
// CH422G_ADDR_SYS, named to match the 7B/5B headers' own CH422_I2C_ADDR.
#define CH422_I2C_ADDR CH422G_ADDR_SYS
// IO_OE=1 (IO7-0 are outputs), A_SCAN=0 (plain I/O extension, not LED-scan
// mode), OD_EN=0 (OC push-pull, unused anyway) -> binary 0000 0001 = 0x01.
#define CH422G_SYS_IO_OUTPUTS 0x01
// Expander pin indices (NOT bit masks), confirmed both by the schematic and
// by Waveshare's own demo headers (TP_RST/LCD_BL/LCD_RST/SD_CS/USB_SEL) -
// identical convention to the 5B's EXIO_TOUCH_RST..EXIO_SD_CS.
#define EXIO_TOUCH_RST  1
#define EXIO_BACKLIGHT  2
#define EXIO_LCD_RST    3
#define EXIO_SD_CS      4
// CAN/USB mux select, exactly the 7B's EXIO_USB_CAN pattern (this board
// shares it with the SAME two GPIOs, 19/20, for the SAME reason: reusing the
// ESP32-S3's native-USB-PHY pins as plain GPIO/TWAI when a transceiver needs
// them instead). Polarity per the wiki text (HIGH=CAN) - UNCONFIRMED by the
// schematic text dump or any vendor example code, which never writes this
// bit. Verify on real hardware exactly as the 7B's displayDiag()/
// exioSelectCan() history describes (board found silently stuck on USB
// mode despite writing EXIO5 high - only a readback caught it).
#define EXIO_USB_CAN    5     // 0 = USB, 1 = CAN (UNCONFIRMED polarity - verify on bench)
#define LCD_BL_ON_LEVEL 1

// --- Touch (GT911, same I2C bus as the expander) ----------------------------
#define TOUCH_SDA       8
#define TOUCH_SCL       9
#define TOUCH_INT       4
#define TOUCH_RST      -1     // via IO expander, see EXIO_TOUCH_RST
#define TOUCH_ADDR   0x5D
#define TOUCH_ADDR_ALT 0x14
#define TOUCH_MAX_POINTS 5

// --- CAN / NMEA 2000 --------------------------------------------------------
// CONFIRMED from the schematic (TJA1051T/3/1J, U12, TXD/RXD traced through
// the FSUSB42UMX mux to the ESP32-S3's native-USB pins) AND from Waveshare's
// own 06_TWAItransmit/07_TWAIreceive examples (RX_PIN 19, TX_PIN 20) - NOT
// the wiki's CAN table, which says GPIO15/16. That is a genuine wiki error:
// GPIO15/16 are the board's separate, dedicated, UNMUXED RS485 pins (see
// below) - the wiki table conflated the two peripherals. Do not "fix" this
// pin pair back to 15/16 from the wiki without re-reading the schematic.
#define CAN_TX_PIN     20
#define CAN_RX_PIN     19
#define CAN_STB_PIN    -1
// The transceiver only reaches the bus once EXIO_USB_CAN is driven (and
// HELD - see the 7B's exioSelectCan() history) to its CAN-selecting level.

// --- RS485 (unused by this firmware, listed so nobody reuses these pins) -----
// Dedicated SP3485 (U7), NOT shared with CAN on this board (contrast the 7B,
// where 15/16 really is the unused-RS485 pair and CAN is muxed instead).
#define RS485_RX_PIN   15
#define RS485_TX_PIN   16

// --- SD card (SPI; CS goes through the expander) ----------------------------
#define SD_MOSI_PIN    11
#define SD_CLK_PIN     12
#define SD_MISO_PIN    13
// chip select: EXIO_SD_CS above

// --- Navigation buttons / LED ------------------------------------------------
// GPIO0 is the BOOT button but also RGB DATA6 (G3) - it must never be polled.
#define BTN_PREV_PIN   -1
#define BTN_NEXT_PIN   -1
#define BTN_DEBOUNCE_MS 50
#define LED_PIN        -1
