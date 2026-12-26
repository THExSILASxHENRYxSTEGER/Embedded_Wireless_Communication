/**
 * @file usb_bits.hpp
 * @brief USB OTG register bit masks (RM0385 Rev 9, section 37.15).
 *
 * One enum class per register in usb_regs.hpp; values are single-bit masks
 * for use with read/modify/write on USB_REGS and endpoint/channel blocks.
 */
#pragma once

#include <cstdint>

namespace usb
{
  // Global offsets
  namespace OFFSET
  {
    constexpr std::uint32_t FIFO = 0x1000;
  }

  /**
   * @brief USB speed enumeration.
   *
   * Use these values to identify and manipulate the USB speed.
   */
  namespace USB_SPEED
  {
    constexpr std::uint32_t HIGH_SPEED = 0u;
    constexpr std::uint32_t FULL_SPEED = 1u;
    constexpr std::uint32_t LOW_SPEED  = 2u;
  }

  /**
   * @brief FIFO size enumeration.
   *
   * Use these values to identify and manipulate the FIFO size.
   */
  namespace FIFO_SIZE
  {
    namespace FS
    {
      constexpr std::uint32_t RX_FIFO_WORDS = 128;
      constexpr std::uint32_t NPTX_FIFO_WORDS = 96;
      constexpr std::uint32_t PTX_FIFO_WORDS = 64;
      constexpr std::uint32_t NPTX_START = RX_FIFO_WORDS;
      constexpr std::uint32_t PTX_START = RX_FIFO_WORDS + NPTX_FIFO_WORDS;
    }
    namespace HS
    {
      constexpr std::uint32_t RX_FIFO_WORDS = 258;
      constexpr std::uint32_t NPTX_FIFO_WORDS = 128;
      constexpr std::uint32_t PTX_FIFO_WORDS = 256;
      constexpr std::uint32_t NPTX_START = RX_FIFO_WORDS;
      constexpr std::uint32_t PTX_START = RX_FIFO_WORDS + NPTX_FIFO_WORDS;
    }
  }

  /**
   * @brief Delay enumeration.
   *
   * Use these values to identify and manipulate the delay.
   *
   * !!! The reference manual 0385 Rev 9 lists shorter time delays between port reset but this is needed empirically to work
   */
  namespace DELAY
  {
    namespace FS
    {
      constexpr std::uint32_t RESET = 150;
      constexpr std::uint32_t TRANSACTION = 50;
    }
    namespace HS
    {
      constexpr std::uint32_t RESET = 500;
      constexpr std::uint32_t TRANSACTION = 200;
    }
    constexpr std::uint32_t USB_MODE = 500;
  }

  /**
   * @brief USB channel enumeration.
   *
   * Use these values to identify and manipulate the USB channel of choice.
   */
  enum class USB_CHANNEL : std::uint32_t
  {
    CH_0  = 0u,
    CH_1  = 1u,
    CH_2  = 2u,
    CH_3  = 3u,
    CH_4  = 4u,
    CH_5  = 5u,
    CH_6  = 6u,
    CH_7  = 7u,
    CH_8  = 8u,
    CH_9  = 9u,
    CH_10 = 10u,
    CH_11 = 11u,
    CH_12 = 12u,
    CH_13 = 13u,
    CH_14 = 14u,
    CH_15 = 15u,
  };

  /**
   * @brief OTG_GOTGCTL bits (RM0385).
   *
   * Use these values to manipulate the OTG_GOTGCTL register.
   */
  enum class OTG_GOTGCTL : std::uint32_t
  {
    SRQSCS        = 1u << 0,  // Session request success
    SRQ           = 1u << 1,  // Session request
    VBVALOEN      = 1u << 2,  // VBUS valid override enable.
    VBVALOVAL     = 1u << 3,  // VBUS valid override value.
    AVALOEN       = 1u << 4,  // A-peripheral session valid override enable.
    AVALOVAL      = 1u << 5,  // A-peripheral session valid override value.
    BVALOEN       = 1u << 6,  // B-peripheral session valid override enable.
    BVALOVAL      = 1u << 7,  // B-peripheral session valid override value.
    HNGSCS        = 1u << 8,  // Host negotiation success
    HNPRQ         = 1u << 9,  // HNP request
    HSHNPEN       = 1u << 10,  // host set HNP enable
    DHNPEN        = 1u << 11,  // Device HNP enabled
    EHEN          = 1u << 12,  // Embedded host enable
    CIDSTS        = 1u << 16,  // Connector ID status
    DBCT          = 1u << 17,  // Long/short debounce time
    ASVLD         = 1u << 18,  // A-session valid
    BSVLD         = 1u << 19,  // B-session valid
    OTGVER        = 1u << 20,  // OTG version
    CURMOD        = 1u << 21,  // Current mode of operation
  };

  /**
   * @brief OTG_GOTGINT bits (RM0385).
   *
   * Use these values to manipulate the OTG_GOTGINT register.
   */
  enum class OTG_GOTGINT : std::uint32_t
  {
    SEDET         = 1u << 2,  // Session end detected
    SRSSCHG       = 1u << 8,  // Session request success status change
    HNSSCHG       = 1u << 9,  // Host negotiation success status change
    HNGDET        = 1u << 17,  // Host negotiation detected
    ADTOCHG       = 1u << 18,  // A-device timeout change
    DBCDNE        = 1u << 19,  // Debounce done
  };

  /**
   * @brief OTG_GAHBCFG bits (RM0385).
   *
   * Use these values to manipulate the OTG_GAHBCFG register.
   */
  enum class OTG_GAHBCFG : std::uint32_t
  {
    GINTMSK       = 1u << 0,  // Global interrupt mask
    HBSTLEN0      = 1u << 1,  // Burst length/type for USB OTG HS
    HBSTLEN1      = 1u << 2,  // HBSTLEN bit 1
    HBSTLEN2      = 1u << 3,  // HBSTLEN bit 2
    HBSTLEN3      = 1u << 4,  // HBSTLEN bit 3
    DMAEN         = 1u << 5,  // DMA enabled for USB OTG HS
    TXFELVL       = 1u << 7,  // Tx FIFO empty level
    PTXFELVL      = 1u << 8,  // Periodic Tx FIFO empty level
  };

  /**
   * @brief OTG_GUSBCFG bits (RM0385).
   *
   * Use these values to manipulate the OTG_GUSBCFG register.
   */
  enum class OTG_GUSBCFG : std::uint32_t
  {
    TOCAL0        = 1u << 0,  // FS timeout calibration
    TOCAL1        = 1u << 1,  // TOCAL bit 1
    TOCAL2        = 1u << 2,  // TOCAL bit 2
    PHYSEL        = 1u << 6,  // Full Speed serial transceiver mode select for USB OTG FS
    SRPCAP        = 1u << 8,  // SRP-capable
    HNPCAP        = 1u << 9,  // HNP-capable
    TRDT0         = 1u << 10,  // USB turnaround time
    TRDT1         = 1u << 11,  // TRDT bit 1
    TRDT2         = 1u << 12,  // TRDT bit 2
    TRDT3         = 1u << 13,  // TRDT bit 3
    PHYLPC        = 1u << 15,  // PHY Low-power clock select for USB OTG HS
    ULPIFSLS      = 1u << 17,  // ULPI FS/LS select for USB OTG HS
    ULPIAR        = 1u << 18,  // ULPI Auto-resume for USB OTG HS
    ULPICSM       = 1u << 19,  // ULPI clock SuspendM for USB OTG HS
    ULPIEVBUSD    = 1u << 20,  // ULPI External VBUS Drive for USB OTG HS
    ULPIEVBUSI    = 1u << 21,  // ULPI external VBUS indicator for USB OTG HS
    TSDPS         = 1u << 22,  // TermSel DLine pulsing selection for USB OTG HS
    PCCI          = 1u << 23,  // Indicator complement for USB OTG HS
    PTCI          = 1u << 24,  // Indicator pass through for USB OTG HS
    ULPIIPD       = 1u << 25,  // ULPI interface protect disable for USB OTG HS
    FHMOD         = 1u << 29,  // Force host mode
    FDMOD         = 1u << 30,  // Force device mode
  };

  /**
   * @brief OTG_GRSTCTL bits (RM0385).
   *
   * Use these values to manipulate the OTG_GRSTCTL register.
   */
  enum class OTG_GRSTCTL : std::uint32_t
  {
    CSRST         = 1u << 0,  // Core soft reset
    PSRST         = 1u << 1,  // Partial soft reset
    FCRST         = 1u << 2,  // Host frame counter reset
    RXFFLSH       = 1u << 4,  // Rx FIFO flush
    TXFFLSH       = 1u << 5,  // Tx FIFO flush
    TXFNUM0       = 1u << 6,  // Tx FIFO number
    TXFNUM1       = 1u << 7,  // TXFNUM bit 1
    TXFNUM2       = 1u << 8,  // TXFNUM bit 2
    TXFNUM3       = 1u << 9,  // TXFNUM bit 3
    TXFNUM4       = 1u << 10,  // TXFNUM bit 4
    DMAREQ        = 1u << 30,  // DMA request signal enabled for USB OTG HS
    AHBIDL        = 1u << 31,  // AHB master idle
  };

  /**
   * @brief OTG_GINTSTS bits (RM0385).
   *
   * Use these values to manipulate the OTG_GINTSTS register.
   */
  enum class OTG_GINTSTS : std::uint32_t
  {
    CMOD          = 1u << 0,  // Current mode of operation
    MMIS          = 1u << 1,  // Mode mismatch interrupt
    OTGINT        = 1u << 2,  // OTG interrupt
    SOF           = 1u << 3,  // Start of frame
    RXFLVL        = 1u << 4,  // Rx FIFO non-empty
    NPTXFE        = 1u << 5,  // Non-periodic Tx FIFO empty
    GINAKEFF      = 1u << 6,  // Global IN non-periodic NAK effective
    GONAKEFF      = 1u << 7,  // Global OUT NAK effective
    ESUSP         = 1u << 10,  // Early suspend
    USBSUSP       = 1u << 11,  // USB suspend
    USBRST        = 1u << 12,  // USB reset
    ENUMDNE       = 1u << 13,  // Enumeration done
    ISOODRP       = 1u << 14,  // Isochronous OUT packet dropped interrupt
    EOPF          = 1u << 15,  // End of periodic frame interrupt
    IEPINT        = 1u << 18,  // IN endpoint interrupt
    OEPINT        = 1u << 19,  // OUT endpoint interrupt
    IISOIXFR      = 1u << 20,  // Incomplete isochronous IN transfer
    IPXFR         = 1u << 21,  // Incomplete periodic transfer
    DATAFSUSP     = 1u << 22,  // Data fetch suspended for USB OTG HS
    RSTDET        = 1u << 23,  // Reset detected interrupt
    HPRTINT       = 1u << 24,  // Host port interrupt
    HCINT         = 1u << 25,  // Host channels interrupt
    PTXFE         = 1u << 26,  // Periodic Tx FIFO empty
    LPMINT        = 1u << 27,  // LPM interrupt
    CIDSCHG       = 1u << 28,  // Connector ID status change
    DISCINT       = 1u << 29,  // Disconnect detected interrupt
    SRQINT        = 1u << 30,  // Session request/new session detected interrupt
    WKUPINT       = 1u << 31,  // Resume/remote wake-up detected interrupt
  };

  /**
   * @brief OTG_GINTMSK bits (RM0385).
   *
   * Use these values to manipulate the OTG_GINTMSK register.
   */
  enum class OTG_GINTMSK : std::uint32_t
  {
    MMISM         = 1u << 1,  // Mode mismatch interrupt mask
    OTGINT        = 1u << 2,  // OTG interrupt mask
    SOFM          = 1u << 3,  // Start of frame mask
    RXFLVLM       = 1u << 4,  // Receive FIFO non-empty mask
    NPTXFEM       = 1u << 5,  // Non-periodic Tx FIFO empty mask
    GINAKEFFM     = 1u << 6,  // Global non-periodic IN NAK effective mask
    GONAKEFFM     = 1u << 7,  // Global OUT NAK effective mask
    ESUSPM        = 1u << 10,  // Early suspend mask
    USBSUSPM      = 1u << 11,  // USB suspend mask
    USBRST        = 1u << 12,  // USB reset mask
    ENUMDNEM      = 1u << 13,  // Enumeration done mask
    ISOODRPM      = 1u << 14,  // Isochronous OUT packet dropped interrupt mask
    EOPFM         = 1u << 15,  // End of periodic frame interrupt mask
    IEPINT        = 1u << 18,  // IN endpoints interrupt mask
    OEPINT        = 1u << 19,  // OUT endpoints interrupt mask
    IISOIXFRM     = 1u << 20,  // Incomplete isochronous IN transfer mask
    IPXFRM        = 1u << 21,  // Incomplete periodic transfer mask
    FSUSPM        = 1u << 22,  // Data fetch suspended mask for USB OTG HS
    RSTDETM       = 1u << 23,  // Reset detected interrupt mask
    PRTIM         = 1u << 24,  // Host port interrupt mask
    HCIM          = 1u << 25,  // Host channels interrupt mask
    PTXFEM        = 1u << 26,  // Periodic Tx FIFO empty mask
    LPMINTM       = 1u << 27,  // LPM interrupt mask
    CIDSCHGM      = 1u << 28,  // Connector ID status change mask
    DISCINT       = 1u << 29,  // Disconnect detected interrupt mask
    SRQIM         = 1u << 30,  // Session request/new session detected interrupt mask
    WUIM          = 1u << 31,  // Resume/remote wake-up detected interrupt mask
  };

  /**
   * @brief OTG_GRXSTSR bits (RM0385).
   *
   * Use these values to manipulate the OTG_GRXSTSR register.
   */
  enum class OTG_GRXSTSR : std::uint32_t
  {
    EPNUM0        = 1u << 0,  // Endpoint number
    EPNUM1        = 1u << 1,  // EPNUM bit 1
    EPNUM2        = 1u << 2,  // EPNUM bit 2
    EPNUM3        = 1u << 3,  // EPNUM bit 3
    BCNT0         = 1u << 4,  // Byte count
    BCNT1         = 1u << 5,  // BCNT bit 1
    BCNT2         = 1u << 6,  // BCNT bit 2
    BCNT3         = 1u << 7,  // BCNT bit 3
    BCNT4         = 1u << 8,  // BCNT bit 4
    BCNT5         = 1u << 9,  // BCNT bit 5
    BCNT6         = 1u << 10,  // BCNT bit 6
    BCNT7         = 1u << 11,  // BCNT bit 7
    BCNT8         = 1u << 12,  // BCNT bit 8
    BCNT9         = 1u << 13,  // BCNT bit 9
    BCNT10        = 1u << 14,  // BCNT bit 10
    DPID0         = 1u << 15,  // Data PID
    DPID1         = 1u << 16,  // DPID bit 1
    PKTSTS0       = 1u << 17,  // Packet status
    PKTSTS1       = 1u << 18,  // PKTSTS bit 1
    PKTSTS2       = 1u << 19,  // PKTSTS bit 2
    PKTSTS3       = 1u << 20,  // PKTSTS bit 3
    FRMNUM0       = 1u << 21,  // Frame number
    FRMNUM1       = 1u << 22,  // FRMNUM bit 1
    FRMNUM2       = 1u << 23,  // FRMNUM bit 2
    FRMNUM3       = 1u << 24,  // FRMNUM bit 3
    STSPHST       = 1u << 27,  // Status phase start
  };

  /**
   * @brief OTG_GRXSTSP bits (RM0385).
   *
   * Use these values to manipulate the OTG_GRXSTSP register.
   */
  enum class OTG_GRXSTSP : std::uint32_t
  {
    CHNUM_MASK    = 0xF,
    BCNT_OFFSET   = 4,
    BCNT_MASK     = 0x7FF0,
    DPID_OFFSET   = 15,
    DPID_MASK     = 0x18000,
    PKTSTS_OFFSET = 17,
    PKTSTS_MASK   = 0x1E0000,
  };

  /**
   * @brief OTG_GRXSTSP_PKTSTS bits (RM0385).
   *
   * Use these values to check the PKTSTS field of the OTG_GRXSTSP register.
   */
  enum class OTG_GRXSTSP_PKTSTS : std::uint32_t
  {
    PACKET_RECEIVED    = 0x2,
    TRANSFER_COMPLETED = 0x3,
    DATA_TOGGLE_ERROR  = 0x5,
    CHANNEL_HALTED     = 0x7,
  };

  /**
   * @brief OTG_GRXFSIZ bits (RM0385).
   *
   * Use these values to manipulate the OTG_GRXFSIZ register.
   */
  enum class OTG_GRXFSIZ : std::uint32_t
  {
    RXFD0         = 1u << 0,  // Rx FIFO depth
    RXFD1         = 1u << 1,  // RXFD bit 1
    RXFD2         = 1u << 2,  // RXFD bit 2
    RXFD3         = 1u << 3,  // RXFD bit 3
    RXFD4         = 1u << 4,  // RXFD bit 4
    RXFD5         = 1u << 5,  // RXFD bit 5
    RXFD6         = 1u << 6,  // RXFD bit 6
    RXFD7         = 1u << 7,  // RXFD bit 7
    RXFD8         = 1u << 8,  // RXFD bit 8
    RXFD9         = 1u << 9,  // RXFD bit 9
    RXFD10        = 1u << 10,  // RXFD bit 10
    RXFD11        = 1u << 11,  // RXFD bit 11
    RXFD12        = 1u << 12,  // RXFD bit 12
    RXFD13        = 1u << 13,  // RXFD bit 13
    RXFD14        = 1u << 14,  // RXFD bit 14
    RXFD15        = 1u << 15,  // RXFD bit 15
  };

  /**
   * @brief OTG_DIEPTXF0_HNPTXFSIZ bits (RM0385).
   *
   * Use these values to manipulate the OTG_DIEPTXF0_HNPTXFSIZ register.
   */
  enum class OTG_DIEPTXF0_HNPTXFSIZ : std::uint32_t
  {
    NPTXFSA0      = 1u << 0,  // Non-periodic transmit RAM start address
    NPTXFSA1      = 1u << 1,  // NPTXFSA bit 1
    NPTXFSA2      = 1u << 2,  // NPTXFSA bit 2
    NPTXFSA3      = 1u << 3,  // NPTXFSA bit 3
    NPTXFSA4      = 1u << 4,  // NPTXFSA bit 4
    NPTXFSA5      = 1u << 5,  // NPTXFSA bit 5
    NPTXFSA6      = 1u << 6,  // NPTXFSA bit 6
    NPTXFSA7      = 1u << 7,  // NPTXFSA bit 7
    NPTXFSA8      = 1u << 8,  // NPTXFSA bit 8
    NPTXFSA9      = 1u << 9,  // NPTXFSA bit 9
    NPTXFSA10     = 1u << 10,  // NPTXFSA bit 10
    NPTXFSA11     = 1u << 11,  // NPTXFSA bit 11
    NPTXFSA12     = 1u << 12,  // NPTXFSA bit 12
    NPTXFSA13     = 1u << 13,  // NPTXFSA bit 13
    NPTXFSA14     = 1u << 14,  // NPTXFSA bit 14
    NPTXFSA15     = 1u << 15,  // NPTXFSA bit 15
    NPTXFD0       = 1u << 16,  // Non-periodic Tx FIFO depth
    NPTXFD1       = 1u << 17,  // NPTXFD bit 1
    NPTXFD2       = 1u << 18,  // NPTXFD bit 2
    NPTXFD3       = 1u << 19,  // NPTXFD bit 3
    NPTXFD4       = 1u << 20,  // NPTXFD bit 4
    NPTXFD5       = 1u << 21,  // NPTXFD bit 5
    NPTXFD6       = 1u << 22,  // NPTXFD bit 6
    NPTXFD7       = 1u << 23,  // NPTXFD bit 7
    NPTXFD8       = 1u << 24,  // NPTXFD bit 8
    NPTXFD9       = 1u << 25,  // NPTXFD bit 9
    NPTXFD10      = 1u << 26,  // NPTXFD bit 10
    NPTXFD11      = 1u << 27,  // NPTXFD bit 11
    NPTXFD12      = 1u << 28,  // NPTXFD bit 12
    NPTXFD13      = 1u << 29,  // NPTXFD bit 13
    NPTXFD14      = 1u << 30,  // NPTXFD bit 14
    NPTXFD15      = 1u << 31,  // NPTXFD bit 15
  };

  /**
   * @brief OTG_HNPTXSTS bits (RM0385).
   *
   * Use these values to manipulate the OTG_HNPTXSTS register.
   */
  enum class OTG_HNPTXSTS : std::uint32_t
  {
    NPTXFSAV0     = 1u << 0,  // Non-periodic Tx FIFO space available
    NPTXFSAV1     = 1u << 1,  // NPTXFSAV bit 1
    NPTXFSAV2     = 1u << 2,  // NPTXFSAV bit 2
    NPTXFSAV3     = 1u << 3,  // NPTXFSAV bit 3
    NPTXFSAV4     = 1u << 4,  // NPTXFSAV bit 4
    NPTXFSAV5     = 1u << 5,  // NPTXFSAV bit 5
    NPTXFSAV6     = 1u << 6,  // NPTXFSAV bit 6
    NPTXFSAV7     = 1u << 7,  // NPTXFSAV bit 7
    NPTXFSAV8     = 1u << 8,  // NPTXFSAV bit 8
    NPTXFSAV9     = 1u << 9,  // NPTXFSAV bit 9
    NPTXFSAV10    = 1u << 10,  // NPTXFSAV bit 10
    NPTXFSAV11    = 1u << 11,  // NPTXFSAV bit 11
    NPTXFSAV12    = 1u << 12,  // NPTXFSAV bit 12
    NPTXFSAV13    = 1u << 13,  // NPTXFSAV bit 13
    NPTXFSAV14    = 1u << 14,  // NPTXFSAV bit 14
    NPTXFSAV15    = 1u << 15,  // NPTXFSAV bit 15
    NPTQXSAV0     = 1u << 16,  // Non-periodic transmit request queue space available
    NPTQXSAV1     = 1u << 17,  // NPTQXSAV bit 1
    NPTQXSAV2     = 1u << 18,  // NPTQXSAV bit 2
    NPTQXSAV3     = 1u << 19,  // NPTQXSAV bit 3
    NPTQXSAV4     = 1u << 20,  // NPTQXSAV bit 4
    NPTQXSAV5     = 1u << 21,  // NPTQXSAV bit 5
    NPTQXSAV6     = 1u << 22,  // NPTQXSAV bit 6
    NPTQXSAV7     = 1u << 23,  // NPTQXSAV bit 7
    NPTXQTOP0     = 1u << 24,  // Top of the non-periodic transmit request queue
    NPTXQTOP1     = 1u << 25,  // NPTXQTOP bit 1
    NPTXQTOP2     = 1u << 26,  // NPTXQTOP bit 2
    NPTXQTOP3     = 1u << 27,  // NPTXQTOP bit 3
    NPTXQTOP4     = 1u << 28,  // NPTXQTOP bit 4
    NPTXQTOP5     = 1u << 29,  // NPTXQTOP bit 5
    NPTXQTOP6     = 1u << 30,  // NPTXQTOP bit 6
  };

  /**
   * @brief OTG_GCCFG bits (RM0385).
   *
   * Use these values to manipulate the OTG_GCCFG register.
   */
  enum class OTG_GCCFG : std::uint32_t
  {
    DCDET         = 1u << 0,  // Data contact detection (DCD) status
    PWRDWN        = 1u << 16,  // Power down control of FS PHY
    DCDEN         = 1u << 18,  // Data contact detection (DCD) mode enable
    VBDEN         = 1u << 21,  // USB VBUS detection enable
  };

  /**
   * @brief OTG_CID bits (RM0385).
   *
   * Use these values to manipulate the OTG_CID register.
   */
  enum class OTG_CID : std::uint32_t
  {
    PRODUCT_ID0   = 1u << 0,  // Product ID field
    PRODUCT_ID1   = 1u << 1,  // PRODUCT_ID bit 1
    PRODUCT_ID2   = 1u << 2,  // PRODUCT_ID bit 2
    PRODUCT_ID3   = 1u << 3,  // PRODUCT_ID bit 3
    PRODUCT_ID4   = 1u << 4,  // PRODUCT_ID bit 4
    PRODUCT_ID5   = 1u << 5,  // PRODUCT_ID bit 5
    PRODUCT_ID6   = 1u << 6,  // PRODUCT_ID bit 6
    PRODUCT_ID7   = 1u << 7,  // PRODUCT_ID bit 7
    PRODUCT_ID8   = 1u << 8,  // PRODUCT_ID bit 8
    PRODUCT_ID9   = 1u << 9,  // PRODUCT_ID bit 9
    PRODUCT_ID10  = 1u << 10,  // PRODUCT_ID bit 10
    PRODUCT_ID11  = 1u << 11,  // PRODUCT_ID bit 11
    PRODUCT_ID12  = 1u << 12,  // PRODUCT_ID bit 12
    PRODUCT_ID13  = 1u << 13,  // PRODUCT_ID bit 13
    PRODUCT_ID14  = 1u << 14,  // PRODUCT_ID bit 14
    PRODUCT_ID15  = 1u << 15,  // PRODUCT_ID bit 15
    PRODUCT_ID16  = 1u << 16,  // PRODUCT_ID bit 16
    PRODUCT_ID17  = 1u << 17,  // PRODUCT_ID bit 17
    PRODUCT_ID18  = 1u << 18,  // PRODUCT_ID bit 18
    PRODUCT_ID19  = 1u << 19,  // PRODUCT_ID bit 19
    PRODUCT_ID20  = 1u << 20,  // PRODUCT_ID bit 20
    PRODUCT_ID21  = 1u << 21,  // PRODUCT_ID bit 21
    PRODUCT_ID22  = 1u << 22,  // PRODUCT_ID bit 22
    PRODUCT_ID23  = 1u << 23,  // PRODUCT_ID bit 23
    PRODUCT_ID24  = 1u << 24,  // PRODUCT_ID bit 24
    PRODUCT_ID25  = 1u << 25,  // PRODUCT_ID bit 25
    PRODUCT_ID26  = 1u << 26,  // PRODUCT_ID bit 26
    PRODUCT_ID27  = 1u << 27,  // PRODUCT_ID bit 27
    PRODUCT_ID28  = 1u << 28,  // PRODUCT_ID bit 28
    PRODUCT_ID29  = 1u << 29,  // PRODUCT_ID bit 29
    PRODUCT_ID30  = 1u << 30,  // PRODUCT_ID bit 30
    PRODUCT_ID31  = 1u << 31,  // PRODUCT_ID bit 31
  };

  /**
   * @brief OTG_GLPMCFG bits (RM0385).
   *
   * Use these values to manipulate the OTG_GLPMCFG register.
   */
  enum class OTG_GLPMCFG : std::uint32_t
  {
    LPMEN         = 1u << 0,  // LPM support enable
    LPMACK        = 1u << 1,  // LPM token acknowledge enable
    BESL0         = 1u << 2,  // Best effort service latency
    BESL1         = 1u << 3,  // BESL bit 1
    BESL2         = 1u << 4,  // BESL bit 2
    BESL3         = 1u << 5,  // BESL bit 3
    REMWAKE       = 1u << 6,  // bRemoteWake value
    L1SSEN        = 1u << 7,  // L1 Shallow Sleep enable
    BESLTHRS0     = 1u << 8,  // BESL threshold
    BESLTHRS1     = 1u << 9,  // BESLTHRS bit 1
    BESLTHRS2     = 1u << 10,  // BESLTHRS bit 2
    BESLTHRS3     = 1u << 11,  // BESLTHRS bit 3
    L1DSEN        = 1u << 12,  // L1 deep sleep enable
    LPMRSP0       = 1u << 13,  // LPM response
    LPMRSP1       = 1u << 14,  // LPMRSP bit 1
    SLPSTS        = 1u << 15,  // Port sleep status
    L1RSMOK       = 1u << 16,  // Sleep state resume OK
    LPMCHIDX0     = 1u << 17,  // LPM Channel Index
    LPMCHIDX1     = 1u << 18,  // LPMCHIDX bit 1
    LPMCHIDX2     = 1u << 19,  // LPMCHIDX bit 2
    LPMCHIDX3     = 1u << 20,  // LPMCHIDX bit 3
    LPMRCNT0      = 1u << 21,  // LPM retry count
    LPMRCNT1      = 1u << 22,  // LPMRCNT bit 1
    LPMRCNT2      = 1u << 23,  // LPMRCNT bit 2
    SNDLPM        = 1u << 24,  // Send LPM transaction
    LPMRCNTSTS0   = 1u << 25,  // LPM retry count status
    LPMRCNTSTS1   = 1u << 26,  // LPMRCNTSTS bit 1
    LPMRCNTSTS2   = 1u << 27,  // LPMRCNTSTS bit 2
    ENBESL        = 1u << 28,  // Enable best effort service latency
  };

  /**
   * @brief OTG_HPTXFSIZ bits (RM0385).
   *
   * Use these values to manipulate the OTG_HPTXFSIZ register.
   */
  enum class OTG_HPTXFSIZ : std::uint32_t
  {
    PTXSA0        = 1u << 0,  // Host periodic Tx FIFO start address
    PTXSA1        = 1u << 1,  // PTXSA bit 1
    PTXSA2        = 1u << 2,  // PTXSA bit 2
    PTXSA3        = 1u << 3,  // PTXSA bit 3
    PTXSA4        = 1u << 4,  // PTXSA bit 4
    PTXSA5        = 1u << 5,  // PTXSA bit 5
    PTXSA6        = 1u << 6,  // PTXSA bit 6
    PTXSA7        = 1u << 7,  // PTXSA bit 7
    PTXSA8        = 1u << 8,  // PTXSA bit 8
    PTXSA9        = 1u << 9,  // PTXSA bit 9
    PTXSA10       = 1u << 10,  // PTXSA bit 10
    PTXSA11       = 1u << 11,  // PTXSA bit 11
    PTXSA12       = 1u << 12,  // PTXSA bit 12
    PTXSA13       = 1u << 13,  // PTXSA bit 13
    PTXSA14       = 1u << 14,  // PTXSA bit 14
    PTXSA15       = 1u << 15,  // PTXSA bit 15
    PTXFSIZ0      = 1u << 16,  // Host periodic Tx FIFO depth
    PTXFSIZ1      = 1u << 17,  // PTXFSIZ bit 1
    PTXFSIZ2      = 1u << 18,  // PTXFSIZ bit 2
    PTXFSIZ3      = 1u << 19,  // PTXFSIZ bit 3
    PTXFSIZ4      = 1u << 20,  // PTXFSIZ bit 4
    PTXFSIZ5      = 1u << 21,  // PTXFSIZ bit 5
    PTXFSIZ6      = 1u << 22,  // PTXFSIZ bit 6
    PTXFSIZ7      = 1u << 23,  // PTXFSIZ bit 7
    PTXFSIZ8      = 1u << 24,  // PTXFSIZ bit 8
    PTXFSIZ9      = 1u << 25,  // PTXFSIZ bit 9
    PTXFSIZ10     = 1u << 26,  // PTXFSIZ bit 10
    PTXFSIZ11     = 1u << 27,  // PTXFSIZ bit 11
    PTXFSIZ12     = 1u << 28,  // PTXFSIZ bit 12
    PTXFSIZ13     = 1u << 29,  // PTXFSIZ bit 13
    PTXFSIZ14     = 1u << 30,  // PTXFSIZ bit 14
    PTXFSIZ15     = 1u << 31,  // PTXFSIZ bit 15
  };

  /**
   * @brief OTG_DIEPTXF bits (RM0385).
   *
   * Use these values to manipulate the OTG_DIEPTXF register.
   */
  enum class OTG_DIEPTXF : std::uint32_t
  {
    INEPTXSA0     = 1u << 0,  // IN endpoint FIFOx transmit RAM start address
    INEPTXSA1     = 1u << 1,  // INEPTXSA bit 1
    INEPTXSA2     = 1u << 2,  // INEPTXSA bit 2
    INEPTXSA3     = 1u << 3,  // INEPTXSA bit 3
    INEPTXSA4     = 1u << 4,  // INEPTXSA bit 4
    INEPTXSA5     = 1u << 5,  // INEPTXSA bit 5
    INEPTXSA6     = 1u << 6,  // INEPTXSA bit 6
    INEPTXSA7     = 1u << 7,  // INEPTXSA bit 7
    INEPTXSA8     = 1u << 8,  // INEPTXSA bit 8
    INEPTXSA9     = 1u << 9,  // INEPTXSA bit 9
    INEPTXSA10    = 1u << 10,  // INEPTXSA bit 10
    INEPTXSA11    = 1u << 11,  // INEPTXSA bit 11
    INEPTXSA12    = 1u << 12,  // INEPTXSA bit 12
    INEPTXSA13    = 1u << 13,  // INEPTXSA bit 13
    INEPTXSA14    = 1u << 14,  // INEPTXSA bit 14
    INEPTXSA15    = 1u << 15,  // INEPTXSA bit 15
    INEPTXFD0     = 1u << 16,  // IN endpoint Tx FIFO depth
    INEPTXFD1     = 1u << 17,  // INEPTXFD bit 1
    INEPTXFD2     = 1u << 18,  // INEPTXFD bit 2
    INEPTXFD3     = 1u << 19,  // INEPTXFD bit 3
    INEPTXFD4     = 1u << 20,  // INEPTXFD bit 4
    INEPTXFD5     = 1u << 21,  // INEPTXFD bit 5
    INEPTXFD6     = 1u << 22,  // INEPTXFD bit 6
    INEPTXFD7     = 1u << 23,  // INEPTXFD bit 7
    INEPTXFD8     = 1u << 24,  // INEPTXFD bit 8
    INEPTXFD9     = 1u << 25,  // INEPTXFD bit 9
    INEPTXFD10    = 1u << 26,  // INEPTXFD bit 10
    INEPTXFD11    = 1u << 27,  // INEPTXFD bit 11
    INEPTXFD12    = 1u << 28,  // INEPTXFD bit 12
    INEPTXFD13    = 1u << 29,  // INEPTXFD bit 13
    INEPTXFD14    = 1u << 30,  // INEPTXFD bit 14
    INEPTXFD15    = 1u << 31,  // INEPTXFD bit 15
  };

  /**
   * @brief OTG_HCFG bits (RM0385).
   *
   * Use these values to manipulate the OTG_HCFG register.
   */
  enum class OTG_HCFG : std::uint32_t
  {
    FSLSPCS0      = 1u << 0,  // FS/LS PHY clock select
    FSLSPCS1      = 1u << 1,  // FSLSPCS bit 1
    FSLSS         = 1u << 2,  // FS- and LS-only support
  };

  /**
   * @brief OTG_HFIR bits (RM0385).
   *
   * Use these values to manipulate the OTG_HFIR register.
   */
  enum class OTG_HFIR : std::uint32_t
  {
    FRIVL_LS = 6000u,    // 6000 cycles for low speed
    FRIVL_FS = 48000u,   // 48000 cycles for full speed
    FRIVL_HS = 7500u,    // 7500 cycles for high speed
    RLDCTRL  = 1u << 16, // Reload control
  };

  /**
   * @brief OTG_HFNUM bits (RM0385).
   *
   * Use these values to manipulate the OTG_HFNUM register.
   */
  enum class OTG_HFNUM : std::uint32_t
  {
    FRNUM0        = 1u << 0,  // Frame number
    FRNUM1        = 1u << 1,  // FRNUM bit 1
    FRNUM2        = 1u << 2,  // FRNUM bit 2
    FRNUM3        = 1u << 3,  // FRNUM bit 3
    FRNUM4        = 1u << 4,  // FRNUM bit 4
    FRNUM5        = 1u << 5,  // FRNUM bit 5
    FRNUM6        = 1u << 6,  // FRNUM bit 6
    FRNUM7        = 1u << 7,  // FRNUM bit 7
    FRNUM8        = 1u << 8,  // FRNUM bit 8
    FRNUM9        = 1u << 9,  // FRNUM bit 9
    FRNUM10       = 1u << 10,  // FRNUM bit 10
    FRNUM11       = 1u << 11,  // FRNUM bit 11
    FRNUM12       = 1u << 12,  // FRNUM bit 12
    FRNUM13       = 1u << 13,  // FRNUM bit 13
    FRNUM14       = 1u << 14,  // FRNUM bit 14
    FRNUM15       = 1u << 15,  // FRNUM bit 15
    FTREM0        = 1u << 16,  // Frame time remaining
    FTREM1        = 1u << 17,  // FTREM bit 1
    FTREM2        = 1u << 18,  // FTREM bit 2
    FTREM3        = 1u << 19,  // FTREM bit 3
    FTREM4        = 1u << 20,  // FTREM bit 4
    FTREM5        = 1u << 21,  // FTREM bit 5
    FTREM6        = 1u << 22,  // FTREM bit 6
    FTREM7        = 1u << 23,  // FTREM bit 7
    FTREM8        = 1u << 24,  // FTREM bit 8
    FTREM9        = 1u << 25,  // FTREM bit 9
    FTREM10       = 1u << 26,  // FTREM bit 10
    FTREM11       = 1u << 27,  // FTREM bit 11
    FTREM12       = 1u << 28,  // FTREM bit 12
    FTREM13       = 1u << 29,  // FTREM bit 13
    FTREM14       = 1u << 30,  // FTREM bit 14
    FTREM15       = 1u << 31,  // FTREM bit 15
  };

  /**
   * @brief OTG_HPTXSTS bits (RM0385).
   *
   * Use these values to manipulate the OTG_HPTXSTS register.
   */
  enum class OTG_HPTXSTS : std::uint32_t
  {
    PTXFSAVL0     = 1u << 0,  // Periodic transmit data FIFO space available
    PTXFSAVL1     = 1u << 1,  // PTXFSAVL bit 1
    PTXFSAVL2     = 1u << 2,  // PTXFSAVL bit 2
    PTXFSAVL3     = 1u << 3,  // PTXFSAVL bit 3
    PTXFSAVL4     = 1u << 4,  // PTXFSAVL bit 4
    PTXFSAVL5     = 1u << 5,  // PTXFSAVL bit 5
    PTXFSAVL6     = 1u << 6,  // PTXFSAVL bit 6
    PTXFSAVL7     = 1u << 7,  // PTXFSAVL bit 7
    PTXFSAVL8     = 1u << 8,  // PTXFSAVL bit 8
    PTXFSAVL9     = 1u << 9,  // PTXFSAVL bit 9
    PTXFSAVL10    = 1u << 10,  // PTXFSAVL bit 10
    PTXFSAVL11    = 1u << 11,  // PTXFSAVL bit 11
    PTXFSAVL12    = 1u << 12,  // PTXFSAVL bit 12
    PTXFSAVL13    = 1u << 13,  // PTXFSAVL bit 13
    PTXFSAVL14    = 1u << 14,  // PTXFSAVL bit 14
    PTXFSAVL15    = 1u << 15,  // PTXFSAVL bit 15
    PTXQSAV0      = 1u << 16,  // Periodic transmit request queue space available
    PTXQSAV1      = 1u << 17,  // PTXQSAV bit 1
    PTXQSAV2      = 1u << 18,  // PTXQSAV bit 2
    PTXQSAV3      = 1u << 19,  // PTXQSAV bit 3
    PTXQSAV4      = 1u << 20,  // PTXQSAV bit 4
    PTXQSAV5      = 1u << 21,  // PTXQSAV bit 5
    PTXQSAV6      = 1u << 22,  // PTXQSAV bit 6
    PTXQSAV7      = 1u << 23,  // PTXQSAV bit 7
    PTXQTOP0      = 1u << 24,  // Top of the periodic transmit request queue
    PTXQTOP1      = 1u << 25,  // PTXQTOP bit 1
    PTXQTOP2      = 1u << 26,  // PTXQTOP bit 2
    PTXQTOP3      = 1u << 27,  // PTXQTOP bit 3
    PTXQTOP4      = 1u << 28,  // PTXQTOP bit 4
    PTXQTOP5      = 1u << 29,  // PTXQTOP bit 5
    PTXQTOP6      = 1u << 30,  // PTXQTOP bit 6
    PTXQTOP7      = 1u << 31,  // PTXQTOP bit 7
  };

  /**
   * @brief OTG_HAINT bits (RM0385).
   *
   * Use these values to manipulate the OTG_HAINT register.
   */
  enum class OTG_HAINT : std::uint32_t
  {
    HAINT0        = 1u << 0,  // Channel interrupts
    HAINT1        = 1u << 1,  // HAINT bit 1
    HAINT2        = 1u << 2,  // HAINT bit 2
    HAINT3        = 1u << 3,  // HAINT bit 3
    HAINT4        = 1u << 4,  // HAINT bit 4
    HAINT5        = 1u << 5,  // HAINT bit 5
    HAINT6        = 1u << 6,  // HAINT bit 6
    HAINT7        = 1u << 7,  // HAINT bit 7
    HAINT8        = 1u << 8,  // HAINT bit 8
    HAINT9        = 1u << 9,  // HAINT bit 9
    HAINT10       = 1u << 10,  // HAINT bit 10
    HAINT11       = 1u << 11,  // HAINT bit 11
    HAINT12       = 1u << 12,  // HAINT bit 12
    HAINT13       = 1u << 13,  // HAINT bit 13
    HAINT14       = 1u << 14,  // HAINT bit 14
    HAINT15       = 1u << 15,  // HAINT bit 15
  };

  /**
   * @brief OTG_HAINTMSK bits (RM0385).
   *
   * Use these values to manipulate the OTG_HAINTMSK register.
   */
  enum class OTG_HAINTMSK : std::uint32_t
  {
    HAINTM0       = 1u << 0,  // Channel interrupt mask
    HAINTM1       = 1u << 1,  // HAINTM bit 1
    HAINTM2       = 1u << 2,  // HAINTM bit 2
    HAINTM3       = 1u << 3,  // HAINTM bit 3
    HAINTM4       = 1u << 4,  // HAINTM bit 4
    HAINTM5       = 1u << 5,  // HAINTM bit 5
    HAINTM6       = 1u << 6,  // HAINTM bit 6
    HAINTM7       = 1u << 7,  // HAINTM bit 7
    HAINTM8       = 1u << 8,  // HAINTM bit 8
    HAINTM9       = 1u << 9,  // HAINTM bit 9
    HAINTM10      = 1u << 10,  // HAINTM bit 10
    HAINTM11      = 1u << 11,  // HAINTM bit 11
    HAINTM12      = 1u << 12,  // HAINTM bit 12
    HAINTM13      = 1u << 13,  // HAINTM bit 13
    HAINTM14      = 1u << 14,  // HAINTM bit 14
    HAINTM15      = 1u << 15,  // HAINTM bit 15
  };

  /**
   * @brief OTG_HPRT bits (RM0385).
   *
   * Use these values to manipulate the OTG_HPRT register.
   */
  enum class OTG_HPRT : std::uint32_t
  {
    PCSTS         = 1u << 0,  // Port connect status
    PCDET         = 1u << 1,  // Port connect detected
    PENA          = 1u << 2,  // Port enable
    PENCHNG       = 1u << 3,  // Port enable/disable change
    POCA          = 1u << 4,  // Port overcurrent active
    POCCHNG       = 1u << 5,  // Port overcurrent change
    PRES          = 1u << 6,  // Port resume
    PSUSP         = 1u << 7,  // Port suspend
    PRST          = 1u << 8,  // Port reset
    PLSTS0        = 1u << 10,  // Port line status
    PLSTS1        = 1u << 11,  // PLSTS bit 1
    PPWR          = 1u << 12,  // Port power
    PTCTL0        = 1u << 13,  // Port test control
    PTCTL1        = 1u << 14,  // PTCTL bit 1
    PTCTL2        = 1u << 15,  // PTCTL bit 2
    PTCTL3        = 1u << 16,  // PTCTL bit 3
    PSPD0         = 1u << 17,  // Port speed
    PSPD1         = 1u << 18,  // PSPD bit 1
  };

  /**
   * @brief OTG_HCCHAR bits (RM0385).
   *
   * Use these values to manipulate the OTG_HCCHAR register.
   */
  enum class OTG_HCCHAR : std::uint32_t
  {
    MAX_MAXPACKETSIZE = 0x3FF,    // (Max packet size) variables' maximum size 
    MAX_EPNUM         = 0x7,      // (Endpoint number) variables' maximum size
    EPNUM_BIT         = 11,       // Endpoint number bit position
    RESERVED0         = 1u << 16, // Reserved
    LSDEV             = 1u << 17, // Low-speed device
    EPTYP_BIT         = 18,       // Endpoint type bit 0
    MCNT0             = 1u << 20, // Multicount
    MCNT1             = 1u << 21, // MCNT bit 1
    DAD_BIT           = 22,       // Device address bit position
    MAX_DAD           = 0x3F,     // Max device address size
    ODDFRM            = 1u << 29, // Odd frame
    CHDIS             = 1u << 30, // Channel disable
    CHENA             = 1u << 31, // Channel enable
  };

  namespace MAXPACKETSIZE
  {
    constexpr std::uint32_t SETUP = 8; // Most devices support 8 bits of max packet size hence this usually works
  }

  namespace EPNUMBER
  {
    constexpr std::uint32_t ZERO = 0; 
  }

  enum class ENDPOINT_DIRECTION : std::uint32_t
  {
    IN  = 1u << 15,
    OUT = 0u << 15,
  };

  enum class ENDPOINT_TYPE : std::uint32_t
  {
    CONTROL     = 0u << 18,
    ISOCHRONOUS = 1u << 18,
    BULK        = 2u << 18,
    INTERRUPT   = 3u << 18,
  };

  namespace DEVICE_ADDRESS
  {
    constexpr std::uint32_t ZERO = 0; // During Setup transactions the device address is unknown, hence 0 is used
  }

  /**
   * @brief OTG_HCSPLT bits (RM0385).
   *
   * Use these values to manipulate the OTG_HCSPLT register.
   */
  enum class OTG_HCSPLT : std::uint32_t
  {
    PRTADDR0      = 1u << 0,  // Port address
    PRTADDR1      = 1u << 1,  // PRTADDR bit 1
    PRTADDR2      = 1u << 2,  // PRTADDR bit 2
    PRTADDR3      = 1u << 3,  // PRTADDR bit 3
    PRTADDR4      = 1u << 4,  // PRTADDR bit 4
    PRTADDR5      = 1u << 5,  // PRTADDR bit 5
    PRTADDR6      = 1u << 6,  // PRTADDR bit 6
    HUBADDR0      = 1u << 7,  // Hub address
    HUBADDR1      = 1u << 8,  // HUBADDR bit 1
    HUBADDR2      = 1u << 9,  // HUBADDR bit 2
    HUBADDR3      = 1u << 10,  // HUBADDR bit 3
    HUBADDR4      = 1u << 11,  // HUBADDR bit 4
    HUBADDR5      = 1u << 12,  // HUBADDR bit 5
    HUBADDR6      = 1u << 13,  // HUBADDR bit 6
    XACTPOS0      = 1u << 14,  // Transaction position
    XACTPOS1      = 1u << 15,  // XACTPOS bit 1
    COMPLSPLT     = 1u << 16,  // Do complete split
    SPLITEN       = 1u << 31,  // Split enable
  };

  /**
   * @brief OTG_HCINT bits (RM0385).
   *
   * Use these values to manipulate the OTG_HCINT register.
   */
  enum class OTG_HCINT : std::uint32_t
  {
    XFRC          = 1u << 0,  // Transfer completed.
    CHH           = 1u << 1,  // Channel halted
    AHBERR        = 1u << 2,  // AHB error for USB OTG HS
    STALL         = 1u << 3,  // STALL response received interrupt.
    NAK           = 1u << 4,  // NAK response received interrupt.
    ACK           = 1u << 5,  // ACK response received/transmitted interrupt.
    NYET          = 1u << 6,  // Not yet ready response received interrupt for USB OTG HS.
    TXERR         = 1u << 7,  // Transaction error.
    BBERR         = 1u << 8,  // Babble error.
    FRMOR         = 1u << 9,  // Frame overrun.
    DTERR         = 1u << 10,  // Data toggle error.
  };

  /**
   * @brief OTG_HCINTMSK bits (RM0385).
   *
   * Use these values to manipulate the OTG_HCINTMSK register.
   */
  enum class OTG_HCINTMSK : std::uint32_t
  {
    XFRCM         = 1u << 0,  // Transfer completed mask
    CHHM          = 1u << 1,  // Channel halted mask
    AHBERRM       = 1u << 2,  // AHB error for USB OTG HS.
    STALLM        = 1u << 3,  // STALL response received interrupt mask.
    NAKM          = 1u << 4,  // NAK response received interrupt mask.
    ACKM          = 1u << 5,  // ACK response received/transmitted interrupt mask.
    NYET          = 1u << 6,  // response received interrupt mask for USB OTG HS.
    TXERRM        = 1u << 7,  // Transaction error mask.
    BBERRM        = 1u << 8,  // Babble error mask.
    FRMORM        = 1u << 9,  // Frame overrun mask.
    DTERRM        = 1u << 10,  // Data toggle error mask.
  };

  /**
   * @brief OTG_HCTSIZ bits (RM0385).
   *
   * Use these values to manipulate the OTG_HCTSIZ register.
   */
  enum class OTG_HCTSIZ : std::uint32_t
  {
    XFRSIZ_MASK = 0x7FFFF,    // Transfer size mask
    PKTCNT_MASK = 0x1FF80000, // Packet count mask
    PKTCNT_BIT  = 19u,        // Maximum packet count
    DPID_MASK   = 0x60000000, // Data PID mask
    DPID_BIT    = 29u,        // Data PID bit
    DOPNG       = 1u << 31,   // Do Ping
  };

  /**
   * @brief XFRSIZ field values.
   *
   * Use these values to manipulate the XFRSIZ field of the HCTSIZ register.
   */
   namespace TRANSFERSIZE
   {
    constexpr std::uint32_t EMPTY = 0;
    constexpr std::uint32_t DEFAULT = 8;
    constexpr std::uint32_t INTERRUPT_IN = 8;
    constexpr std::uint32_t CONTROL_IN = 0;
   }
 
   /**
    * @brief PKTCNT field values.
    *
    * Use these values to manipulate the PKTCNT field of the HCTSIZ register.
    */
   namespace PACKETCOUNT
   {
    constexpr std::uint32_t MIN = 1;
   }
 
   /**
    * @brief DATA_PID bits.
    *
    * Use these values to manipulate the DATA_PID register.
    */
   enum class DATA_PID : std::uint32_t
   {
    DATA0 = 0,  // Data 0
    DATA1 = 1u << 30,  // Data 1
    DATA2 = 1u << 29,  // Data 2
    SETUP = 3u << 29,  // SETUP PID
   };

  /**
   * @brief OTG_HCDMA bits (RM0385).
   *
   * Use these values to manipulate the OTG_HCDMA register.
   */
  enum class OTG_HCDMA : std::uint32_t
  {
    DMAADDR0      = 1u << 0,  // DMA address
    DMAADDR1      = 1u << 1,  // DMAADDR bit 1
    DMAADDR2      = 1u << 2,  // DMAADDR bit 2
    DMAADDR3      = 1u << 3,  // DMAADDR bit 3
    DMAADDR4      = 1u << 4,  // DMAADDR bit 4
    DMAADDR5      = 1u << 5,  // DMAADDR bit 5
    DMAADDR6      = 1u << 6,  // DMAADDR bit 6
    DMAADDR7      = 1u << 7,  // DMAADDR bit 7
    DMAADDR8      = 1u << 8,  // DMAADDR bit 8
    DMAADDR9      = 1u << 9,  // DMAADDR bit 9
    DMAADDR10     = 1u << 10,  // DMAADDR bit 10
    DMAADDR11     = 1u << 11,  // DMAADDR bit 11
    DMAADDR12     = 1u << 12,  // DMAADDR bit 12
    DMAADDR13     = 1u << 13,  // DMAADDR bit 13
    DMAADDR14     = 1u << 14,  // DMAADDR bit 14
    DMAADDR15     = 1u << 15,  // DMAADDR bit 15
    DMAADDR16     = 1u << 16,  // DMAADDR bit 16
    DMAADDR17     = 1u << 17,  // DMAADDR bit 17
    DMAADDR18     = 1u << 18,  // DMAADDR bit 18
    DMAADDR19     = 1u << 19,  // DMAADDR bit 19
    DMAADDR20     = 1u << 20,  // DMAADDR bit 20
    DMAADDR21     = 1u << 21,  // DMAADDR bit 21
    DMAADDR22     = 1u << 22,  // DMAADDR bit 22
    DMAADDR23     = 1u << 23,  // DMAADDR bit 23
    DMAADDR24     = 1u << 24,  // DMAADDR bit 24
    DMAADDR25     = 1u << 25,  // DMAADDR bit 25
    DMAADDR26     = 1u << 26,  // DMAADDR bit 26
    DMAADDR27     = 1u << 27,  // DMAADDR bit 27
    DMAADDR28     = 1u << 28,  // DMAADDR bit 28
    DMAADDR29     = 1u << 29,  // DMAADDR bit 29
    DMAADDR30     = 1u << 30,  // DMAADDR bit 30
    DMAADDR31     = 1u << 31,  // DMAADDR bit 31
  };

  /**
   * @brief OTG_DCFG bits (RM0385).
   *
   * Use these values to manipulate the OTG_DCFG register.
   */
  enum class OTG_DCFG : std::uint32_t
  {
    DSPD0         = 1u << 0,  // Device speed
    DSPD1         = 1u << 1,  // DSPD bit 1
    NZLSOHSK      = 1u << 2,  // Non-zero-length status OUT handshake
    DAD0          = 1u << 4,  // Device address
    DAD1          = 1u << 5,  // DAD bit 1
    DAD2          = 1u << 6,  // DAD bit 2
    DAD3          = 1u << 7,  // DAD bit 3
    DAD4          = 1u << 8,  // DAD bit 4
    DAD5          = 1u << 9,  // DAD bit 5
    DAD6          = 1u << 10,  // DAD bit 6
    PFIVL0        = 1u << 11,  // Periodic frame interval
    PFIVL1        = 1u << 12,  // PFIVL bit 1
    XCVRDLY       = 1u << 14,  // Transceiver delay
    ERRATIM       = 1u << 15,  // Erratic error interrupt mask
    PERSCHIVL0    = 1u << 24,  // Periodic schedule interval for USB OTG HS
    PERSCHIVL1    = 1u << 25,  // PERSCHIVL bit 1
  };

  /**
   * @brief OTG_DCTL bits (RM0385).
   *
   * Use these values to manipulate the OTG_DCTL register.
   */
  enum class OTG_DCTL : std::uint32_t
  {
    RWUSIG        = 1u << 0,  // Remote wake-up signaling
    SDIS          = 1u << 1,  // Soft disconnect
    GINSTS        = 1u << 2,  // Global IN NAK status
    GONSTS        = 1u << 3,  // Global OUT NAK status
    TCTL0         = 1u << 4,  // Test control
    TCTL1         = 1u << 5,  // TCTL bit 1
    TCTL2         = 1u << 6,  // TCTL bit 2
    SGINAK        = 1u << 7,  // Set global IN NAK
    CGINAK        = 1u << 8,  // Clear global IN NAK
    SGONAK        = 1u << 9,  // Set global OUT NAK
    CGONAK        = 1u << 10,  // Clear global OUT NAK
    POPRGDNE      = 1u << 11,  // Power-on programming done
    DSBESLRJCT    = 1u << 18,  // Deep sleep BESL reject
  };

  /**
   * @brief OTG_DSTS bits (RM0385).
   *
   * Use these values to manipulate the OTG_DSTS register.
   */
  enum class OTG_DSTS : std::uint32_t
  {
    SUSPSTS       = 1u << 0,  // Suspend status
    ENUMSPD0      = 1u << 1,  // Enumerated speed
    ENUMSPD1      = 1u << 2,  // ENUMSPD bit 1
    EERR          = 1u << 3,  // Erratic error
    DEVLNSTS0     = 1u << 22,  // Device line status
    DEVLNSTS1     = 1u << 23,  // DEVLNSTS bit 1
  };

  /**
   * @brief OTG_DIEPMSK bits (RM0385).
   *
   * Use these values to manipulate the OTG_DIEPMSK register.
   */
  enum class OTG_DIEPMSK : std::uint32_t
  {
    XFRCM         = 1u << 0,  // Transfer completed interrupt mask
    EPDM          = 1u << 1,  // Endpoint disabled interrupt mask
    AHBERRM       = 1u << 2,  // AHB error mask for USB OTG HS
    TOM           = 1u << 3,  // Timeout condition mask (Non-isochronous endpoints)
    ITTXFEMSK     = 1u << 4,  // IN token received when Tx FIFO empty mask
    INEPNMM       = 1u << 5,  // IN token received with EP mismatch mask
    INEPNEM       = 1u << 6,  // IN endpoint NAK effective mask
    TXFURM        = 1u << 8,  // FIFO underrun mask for USB OTG HS
    NAKM          = 1u << 13,  // NAK interrupt mask
  };

  /**
   * @brief OTG_DOEPMSK bits (RM0385).
   *
   * Use these values to manipulate the OTG_DOEPMSK register.
   */
  enum class OTG_DOEPMSK : std::uint32_t
  {
    XFRCM         = 1u << 0,  // Transfer completed interrupt mask
    EPDM          = 1u << 1,  // Endpoint disabled interrupt mask
    AHBERRM       = 1u << 2,  // AHB error mask for USB OTG HS
    STUPM         = 1u << 3,  // STUPM: SETUP phase done mask. Applies to control endpoints only.
    OTEPDM        = 1u << 4,  // OUT token received when endpoint disabled mask. Applies to control OUT
    STSPHSRXM     = 1u << 5,  // Status phase received for control write mask
    B2BSTUPM      = 1u << 6,  // Back-to-back SETUP packets received mask for USB OTG HS
    OUTPKTERRM    = 1u << 8,  // Out packet error mask
    BERRM         = 1u << 12,  // Babble error interrupt mask
    NAKMSK        = 1u << 13,  // NAK interrupt mask
    NYETMSK       = 1u << 14,  // NYET interrupt mask for USB OTG HS
  };

  /**
   * @brief OTG_DAINT bits (RM0385).
   *
   * Use these values to manipulate the OTG_DAINT register.
   */
  enum class OTG_DAINT : std::uint32_t
  {
    IEPINT0       = 1u << 0,  // IN endpoint interrupt bits
    IEPINT1       = 1u << 1,  // IEPINT bit 1
    IEPINT2       = 1u << 2,  // IEPINT bit 2
    IEPINT3       = 1u << 3,  // IEPINT bit 3
    IEPINT4       = 1u << 4,  // IEPINT bit 4
    IEPINT5       = 1u << 5,  // IEPINT bit 5
    IEPINT6       = 1u << 6,  // IEPINT bit 6
    IEPINT7       = 1u << 7,  // IEPINT bit 7
    IEPINT8       = 1u << 8,  // IEPINT bit 8
    IEPINT9       = 1u << 9,  // IEPINT bit 9
    IEPINT10      = 1u << 10,  // IEPINT bit 10
    IEPINT11      = 1u << 11,  // IEPINT bit 11
    IEPINT12      = 1u << 12,  // IEPINT bit 12
    IEPINT13      = 1u << 13,  // IEPINT bit 13
    IEPINT14      = 1u << 14,  // IEPINT bit 14
    IEPINT15      = 1u << 15,  // IEPINT bit 15
    OEPINT0       = 1u << 16,  // OUT endpoint interrupt bits
    OEPINT1       = 1u << 17,  // OEPINT bit 1
    OEPINT2       = 1u << 18,  // OEPINT bit 2
    OEPINT3       = 1u << 19,  // OEPINT bit 3
    OEPINT4       = 1u << 20,  // OEPINT bit 4
    OEPINT5       = 1u << 21,  // OEPINT bit 5
    OEPINT6       = 1u << 22,  // OEPINT bit 6
    OEPINT7       = 1u << 23,  // OEPINT bit 7
    OEPINT8       = 1u << 24,  // OEPINT bit 8
    OEPINT9       = 1u << 25,  // OEPINT bit 9
    OEPINT10      = 1u << 26,  // OEPINT bit 10
    OEPINT11      = 1u << 27,  // OEPINT bit 11
    OEPINT12      = 1u << 28,  // OEPINT bit 12
    OEPINT13      = 1u << 29,  // OEPINT bit 13
    OEPINT14      = 1u << 30,  // OEPINT bit 14
    OEPINT15      = 1u << 31,  // OEPINT bit 15
  };

  /**
   * @brief OTG_DAINTMSK bits (RM0385).
   *
   * Use these values to manipulate the OTG_DAINTMSK register.
   */
  enum class OTG_DAINTMSK : std::uint32_t
  {
    IEPM0         = 1u << 0,  // IN EP interrupt mask bits
    IEPM1         = 1u << 1,  // IEPM bit 1
    IEPM2         = 1u << 2,  // IEPM bit 2
    IEPM3         = 1u << 3,  // IEPM bit 3
    IEPM4         = 1u << 4,  // IEPM bit 4
    IEPM5         = 1u << 5,  // IEPM bit 5
    IEPM6         = 1u << 6,  // IEPM bit 6
    IEPM7         = 1u << 7,  // IEPM bit 7
    IEPM8         = 1u << 8,  // IEPM bit 8
    IEPM9         = 1u << 9,  // IEPM bit 9
    IEPM10        = 1u << 10,  // IEPM bit 10
    IEPM11        = 1u << 11,  // IEPM bit 11
    IEPM12        = 1u << 12,  // IEPM bit 12
    IEPM13        = 1u << 13,  // IEPM bit 13
    IEPM14        = 1u << 14,  // IEPM bit 14
    IEPM15        = 1u << 15,  // IEPM bit 15
    OEPM0         = 1u << 16,  // OUT EP interrupt mask bits
    OEPM1         = 1u << 17,  // OEPM bit 1
    OEPM2         = 1u << 18,  // OEPM bit 2
    OEPM3         = 1u << 19,  // OEPM bit 3
    OEPM4         = 1u << 20,  // OEPM bit 4
    OEPM5         = 1u << 21,  // OEPM bit 5
    OEPM6         = 1u << 22,  // OEPM bit 6
    OEPM7         = 1u << 23,  // OEPM bit 7
    OEPM8         = 1u << 24,  // OEPM bit 8
    OEPM9         = 1u << 25,  // OEPM bit 9
    OEPM10        = 1u << 26,  // OEPM bit 10
    OEPM11        = 1u << 27,  // OEPM bit 11
    OEPM12        = 1u << 28,  // OEPM bit 12
    OEPM13        = 1u << 29,  // OEPM bit 13
    OEPM14        = 1u << 30,  // OEPM bit 14
    OEPM15        = 1u << 31,  // OEPM bit 15
  };

  /**
   * @brief OTG_DVBUSDIS bits (RM0385).
   *
   * Use these values to manipulate the OTG_DVBUSDIS register.
   */
  enum class OTG_DVBUSDIS : std::uint32_t
  {
    VBUSDT0       = 1u << 0,  // Device VBUS discharge time
    VBUSDT1       = 1u << 1,  // VBUSDT bit 1
    VBUSDT2       = 1u << 2,  // VBUSDT bit 2
    VBUSDT3       = 1u << 3,  // VBUSDT bit 3
    VBUSDT4       = 1u << 4,  // VBUSDT bit 4
    VBUSDT5       = 1u << 5,  // VBUSDT bit 5
    VBUSDT6       = 1u << 6,  // VBUSDT bit 6
    VBUSDT7       = 1u << 7,  // VBUSDT bit 7
    VBUSDT8       = 1u << 8,  // VBUSDT bit 8
    VBUSDT9       = 1u << 9,  // VBUSDT bit 9
    VBUSDT10      = 1u << 10,  // VBUSDT bit 10
    VBUSDT11      = 1u << 11,  // VBUSDT bit 11
    VBUSDT12      = 1u << 12,  // VBUSDT bit 12
    VBUSDT13      = 1u << 13,  // VBUSDT bit 13
    VBUSDT14      = 1u << 14,  // VBUSDT bit 14
    VBUSDT15      = 1u << 15,  // VBUSDT bit 15
  };

  /**
   * @brief OTG_DVBUSPULSE bits (RM0385).
   *
   * Use these values to manipulate the OTG_DVBUSPULSE register.
   */
  enum class OTG_DVBUSPULSE : std::uint32_t
  {
    DVBUSP0       = 1u << 0,  // Device VBUS pulsing time. This feature is only relevant to OTG1.3.
    DVBUSP1       = 1u << 1,  // DVBUSP bit 1
    DVBUSP2       = 1u << 2,  // DVBUSP bit 2
    DVBUSP3       = 1u << 3,  // DVBUSP bit 3
    DVBUSP4       = 1u << 4,  // DVBUSP bit 4
    DVBUSP5       = 1u << 5,  // DVBUSP bit 5
    DVBUSP6       = 1u << 6,  // DVBUSP bit 6
    DVBUSP7       = 1u << 7,  // DVBUSP bit 7
    DVBUSP8       = 1u << 8,  // DVBUSP bit 8
    DVBUSP9       = 1u << 9,  // DVBUSP bit 9
    DVBUSP10      = 1u << 10,  // DVBUSP bit 10
    DVBUSP11      = 1u << 11,  // DVBUSP bit 11
    DVBUSP12      = 1u << 12,  // DVBUSP bit 12
    DVBUSP13      = 1u << 13,  // DVBUSP bit 13
    DVBUSP14      = 1u << 14,  // DVBUSP bit 14
    DVBUSP15      = 1u << 15,  // DVBUSP bit 15
  };

  /**
   * @brief OTG_DTHRCTL bits (RM0385).
   *
   * Use these values to manipulate the OTG_DTHRCTL register.
   */
  enum class OTG_DTHRCTL : std::uint32_t
  {
    NONISOTHREN   = 1u << 0,  // Nonisochronous IN endpoints threshold enable
    ISOTHREN      = 1u << 1,  // ISO IN endpoint threshold enable
    TXTHRLEN0     = 1u << 2,  // Transmit threshold length
    TXTHRLEN1     = 1u << 3,  // TXTHRLEN bit 1
    TXTHRLEN2     = 1u << 4,  // TXTHRLEN bit 2
    TXTHRLEN3     = 1u << 5,  // TXTHRLEN bit 3
    TXTHRLEN4     = 1u << 6,  // TXTHRLEN bit 4
    TXTHRLEN5     = 1u << 7,  // TXTHRLEN bit 5
    TXTHRLEN6     = 1u << 8,  // TXTHRLEN bit 6
    TXTHRLEN7     = 1u << 9,  // TXTHRLEN bit 7
    TXTHRLEN8     = 1u << 10,  // TXTHRLEN bit 8
    RXTHREN       = 1u << 16,  // Receive threshold enable
    RXTHRLEN0     = 1u << 17,  // Receive threshold length
    RXTHRLEN1     = 1u << 18,  // RXTHRLEN bit 1
    RXTHRLEN2     = 1u << 19,  // RXTHRLEN bit 2
    RXTHRLEN3     = 1u << 20,  // RXTHRLEN bit 3
    RXTHRLEN4     = 1u << 21,  // RXTHRLEN bit 4
    RXTHRLEN5     = 1u << 22,  // RXTHRLEN bit 5
    RXTHRLEN6     = 1u << 23,  // RXTHRLEN bit 6
    RXTHRLEN7     = 1u << 24,  // RXTHRLEN bit 7
    RXTHRLEN8     = 1u << 25,  // RXTHRLEN bit 8
    ARPEN         = 1u << 27,  // Arbiter parking enable
  };

  /**
   * @brief OTG_DIEPEMPMSK bits (RM0385).
   *
   * Use these values to manipulate the OTG_DIEPEMPMSK register.
   */
  enum class OTG_DIEPEMPMSK : std::uint32_t
  {
    INEPTXFEM0    = 1u << 0,  // IN EP Tx FIFO empty interrupt mask bits
    INEPTXFEM1    = 1u << 1,  // INEPTXFEM bit 1
    INEPTXFEM2    = 1u << 2,  // INEPTXFEM bit 2
    INEPTXFEM3    = 1u << 3,  // INEPTXFEM bit 3
    INEPTXFEM4    = 1u << 4,  // INEPTXFEM bit 4
    INEPTXFEM5    = 1u << 5,  // INEPTXFEM bit 5
    INEPTXFEM6    = 1u << 6,  // INEPTXFEM bit 6
    INEPTXFEM7    = 1u << 7,  // INEPTXFEM bit 7
    INEPTXFEM8    = 1u << 8,  // INEPTXFEM bit 8
    INEPTXFEM9    = 1u << 9,  // INEPTXFEM bit 9
    INEPTXFEM10   = 1u << 10,  // INEPTXFEM bit 10
    INEPTXFEM11   = 1u << 11,  // INEPTXFEM bit 11
    INEPTXFEM12   = 1u << 12,  // INEPTXFEM bit 12
    INEPTXFEM13   = 1u << 13,  // INEPTXFEM bit 13
    INEPTXFEM14   = 1u << 14,  // INEPTXFEM bit 14
    INEPTXFEM15   = 1u << 15,  // INEPTXFEM bit 15
  };

  /**
   * @brief OTG_DEACHINT bits (RM0385).
   *
   * Use these values to manipulate the OTG_DEACHINT register.
   */
  enum class OTG_DEACHINT : std::uint32_t
  {
    IEP1INT       = 1u << 1,  // IN endpoint 1interrupt bit
    OEP1INT       = 1u << 17,  // OUT endpoint 1 interrupt bit
  };

  /**
   * @brief OTG_DEACHMSK bits (RM0385).
   *
   * Use these values to manipulate the OTG_DEACHMSK register.
   */
  enum class OTG_DEACHMSK : std::uint32_t
  {
    IEP1INTM      = 1u << 1,  // IN endpoint 1 interrupt mask bit
    OEP1INTM      = 1u << 17,  // OUT endpoint 1 interrupt mask bit
  };

  /**
   * @brief OTG_HS_DIEPEACHMSK1 bits (RM0385).
   *
   * Use these values to manipulate the OTG_HS_DIEPEACHMSK1 register.
   */
  enum class OTG_HS_DIEPEACHMSK1 : std::uint32_t
  {
    XFRCM         = 1u << 0,  // Transfer completed interrupt mask
    EPDM          = 1u << 1,  // Endpoint disabled interrupt mask
    AHBERRM       = 1u << 2,  // AHB error mask
    TOM           = 1u << 3,  // Timeout condition mask (Non-isochronous endpoints)
    ITTXFEMSK     = 1u << 4,  // IN token received when Tx FIFO empty mask
    INEPNEM       = 1u << 6,  // IN endpoint NAK effective mask
    TXFURM        = 1u << 8,  // FIFO underrun mask
    NAKM          = 1u << 13,  // NAK interrupt mask
  };

  /**
   * @brief OTG_HS_DOEPEACHMSK1 bits (RM0385).
   *
   * Use these values to manipulate the OTG_HS_DOEPEACHMSK1 register.
   */
  enum class OTG_HS_DOEPEACHMSK1 : std::uint32_t
  {
    XFRCM         = 1u << 0,  // Transfer completed interrupt mask
    EPDM          = 1u << 1,  // Endpoint disabled interrupt mask
    AHBERRM       = 1u << 2,  // AHB error mask
    STUPM         = 1u << 3,  // STUPM: SETUP phase done mask
    OTEPDM        = 1u << 4,  // OUT token received when endpoint disabled mask
    B2BSTUPM      = 1u << 6,  // Back-to-back SETUP packets received mask
    OUTPKTERRM    = 1u << 8,  // Out packet error mask
    BERRM         = 1u << 12,  // Babble error interrupt mask
    NAKMSK        = 1u << 13,  // NAK interrupt mask
    NYETMSK       = 1u << 14,  // NYET interrupt mask
  };

  /**
   * @brief OTG_DIEPCTL bits (RM0385).
   *
   * Use these values to manipulate the OTG_DIEPCTL register.
   */
  enum class OTG_DIEPCTL : std::uint32_t
  {
    MPSIZ0        = 1u << 0,  // Maximum packet size
    MPSIZ1        = 1u << 1,  // MPSIZ bit 1
    MPSIZ2        = 1u << 2,  // MPSIZ bit 2
    MPSIZ3        = 1u << 3,  // MPSIZ bit 3
    MPSIZ4        = 1u << 4,  // MPSIZ bit 4
    MPSIZ5        = 1u << 5,  // MPSIZ bit 5
    MPSIZ6        = 1u << 6,  // MPSIZ bit 6
    MPSIZ7        = 1u << 7,  // MPSIZ bit 7
    MPSIZ8        = 1u << 8,  // MPSIZ bit 8
    MPSIZ9        = 1u << 9,  // MPSIZ bit 9
    MPSIZ10       = 1u << 10,  // MPSIZ bit 10
    USBAEP        = 1u << 15,  // USB active endpoint
    EONUM         = 1u << 16,  // Even/odd frame
    NAKSTS        = 1u << 17,  // NAK status
    EPTYP0        = 1u << 18,  // Endpoint type
    EPTYP1        = 1u << 19,  // EPTYP bit 1
    STALL         = 1u << 21,  // STALL handshake
    TXFNUM0       = 1u << 22,  // Tx FIFO number
    TXFNUM1       = 1u << 23,  // TXFNUM bit 1
    TXFNUM2       = 1u << 24,  // TXFNUM bit 2
    TXFNUM3       = 1u << 25,  // TXFNUM bit 3
    CNAK          = 1u << 26,  // Clear NAK
    SNAK          = 1u << 27,  // Set NAK
    SD0PID        = 1u << 28,  // Set DATA0 PID
    SODDFRM       = 1u << 29,  // Set odd frame
    EPDIS         = 1u << 30,  // Endpoint disable
    EPENA         = 1u << 31,  // Endpoint enable
  };

  /**
   * @brief OTG_DIEPINT bits (RM0385).
   *
   * Use these values to manipulate the OTG_DIEPINT register.
   */
  enum class OTG_DIEPINT : std::uint32_t
  {
    XFRC          = 1u << 0,  // Transfer completed interrupt
    EPDISD        = 1u << 1,  // Endpoint disabled interrupt
    AHBERR        = 1u << 2,  // AHB error for USB OTG HS
    TOC           = 1u << 3,  // Timeout condition
    ITTXFE        = 1u << 4,  // IN token received when Tx FIFO is empty
    INEPNM        = 1u << 5,  // IN token received with EP mismatch
    INEPNE        = 1u << 6,  // IN endpoint NAK effective
    TXFE          = 1u << 7,  // Transmit FIFO empty
    TXFIFOUDRN    = 1u << 8,  // Transmit Fifo Underrun (TxfifoUndrn)
    PKTDRPSTS     = 1u << 11,  // Packet dropped status
    NAK           = 1u << 13,  // NAK input
  };

  /**
   * @brief OTG_DIEPTSIZ bits (RM0385).
   *
   * Use these values to manipulate the OTG_DIEPTSIZ register.
   */
  enum class OTG_DIEPTSIZ : std::uint32_t
  {
    XFRSIZ0       = 1u << 0,  // Transfer size
    XFRSIZ1       = 1u << 1,  // XFRSIZ bit 1
    XFRSIZ2       = 1u << 2,  // XFRSIZ bit 2
    XFRSIZ3       = 1u << 3,  // XFRSIZ bit 3
    XFRSIZ4       = 1u << 4,  // XFRSIZ bit 4
    XFRSIZ5       = 1u << 5,  // XFRSIZ bit 5
    XFRSIZ6       = 1u << 6,  // XFRSIZ bit 6
    XFRSIZ7       = 1u << 7,  // XFRSIZ bit 7
    XFRSIZ8       = 1u << 8,  // XFRSIZ bit 8
    XFRSIZ9       = 1u << 9,  // XFRSIZ bit 9
    XFRSIZ10      = 1u << 10,  // XFRSIZ bit 10
    XFRSIZ11      = 1u << 11,  // XFRSIZ bit 11
    XFRSIZ12      = 1u << 12,  // XFRSIZ bit 12
    XFRSIZ13      = 1u << 13,  // XFRSIZ bit 13
    XFRSIZ14      = 1u << 14,  // XFRSIZ bit 14
    XFRSIZ15      = 1u << 15,  // XFRSIZ bit 15
    XFRSIZ16      = 1u << 16,  // XFRSIZ bit 16
    XFRSIZ17      = 1u << 17,  // XFRSIZ bit 17
    XFRSIZ18      = 1u << 18,  // XFRSIZ bit 18
    PKTCNT0       = 1u << 19,  // Packet count
    PKTCNT1       = 1u << 20,  // PKTCNT bit 1
    PKTCNT2       = 1u << 21,  // PKTCNT bit 2
    PKTCNT3       = 1u << 22,  // PKTCNT bit 3
    PKTCNT4       = 1u << 23,  // PKTCNT bit 4
    PKTCNT5       = 1u << 24,  // PKTCNT bit 5
    PKTCNT6       = 1u << 25,  // PKTCNT bit 6
    PKTCNT7       = 1u << 26,  // PKTCNT bit 7
    PKTCNT8       = 1u << 27,  // PKTCNT bit 8
    PKTCNT9       = 1u << 28,  // PKTCNT bit 9
    MCNT0         = 1u << 29,  // Multi count
    MCNT1         = 1u << 30,  // MCNT bit 1
  };

  /**
   * @brief OTG_DIEPDMA bits (RM0385).
   *
   * Use these values to manipulate the OTG_DIEPDMA register.
   */
  enum class OTG_DIEPDMA : std::uint32_t
  {
    DMAADDR0      = 1u << 0,  // DMA Address
    DMAADDR1      = 1u << 1,  // DMAADDR bit 1
    DMAADDR2      = 1u << 2,  // DMAADDR bit 2
    DMAADDR3      = 1u << 3,  // DMAADDR bit 3
    DMAADDR4      = 1u << 4,  // DMAADDR bit 4
    DMAADDR5      = 1u << 5,  // DMAADDR bit 5
    DMAADDR6      = 1u << 6,  // DMAADDR bit 6
    DMAADDR7      = 1u << 7,  // DMAADDR bit 7
    DMAADDR8      = 1u << 8,  // DMAADDR bit 8
    DMAADDR9      = 1u << 9,  // DMAADDR bit 9
    DMAADDR10     = 1u << 10,  // DMAADDR bit 10
    DMAADDR11     = 1u << 11,  // DMAADDR bit 11
    DMAADDR12     = 1u << 12,  // DMAADDR bit 12
    DMAADDR13     = 1u << 13,  // DMAADDR bit 13
    DMAADDR14     = 1u << 14,  // DMAADDR bit 14
    DMAADDR15     = 1u << 15,  // DMAADDR bit 15
    DMAADDR16     = 1u << 16,  // DMAADDR bit 16
    DMAADDR17     = 1u << 17,  // DMAADDR bit 17
    DMAADDR18     = 1u << 18,  // DMAADDR bit 18
    DMAADDR19     = 1u << 19,  // DMAADDR bit 19
    DMAADDR20     = 1u << 20,  // DMAADDR bit 20
    DMAADDR21     = 1u << 21,  // DMAADDR bit 21
    DMAADDR22     = 1u << 22,  // DMAADDR bit 22
    DMAADDR23     = 1u << 23,  // DMAADDR bit 23
    DMAADDR24     = 1u << 24,  // DMAADDR bit 24
    DMAADDR25     = 1u << 25,  // DMAADDR bit 25
    DMAADDR26     = 1u << 26,  // DMAADDR bit 26
    DMAADDR27     = 1u << 27,  // DMAADDR bit 27
    DMAADDR28     = 1u << 28,  // DMAADDR bit 28
    DMAADDR29     = 1u << 29,  // DMAADDR bit 29
    DMAADDR30     = 1u << 30,  // DMAADDR bit 30
    DMAADDR31     = 1u << 31,  // DMAADDR bit 31
  };

  /**
   * @brief OTG_DTXFSTS bits (RM0385).
   *
   * Use these values to manipulate the OTG_DTXFSTS register.
   */
  enum class OTG_DTXFSTS : std::uint32_t
  {
    INEPTFSAV0    = 1u << 0,  // IN endpoint Tx FIFO space available
    INEPTFSAV1    = 1u << 1,  // INEPTFSAV bit 1
    INEPTFSAV2    = 1u << 2,  // INEPTFSAV bit 2
    INEPTFSAV3    = 1u << 3,  // INEPTFSAV bit 3
    INEPTFSAV4    = 1u << 4,  // INEPTFSAV bit 4
    INEPTFSAV5    = 1u << 5,  // INEPTFSAV bit 5
    INEPTFSAV6    = 1u << 6,  // INEPTFSAV bit 6
    INEPTFSAV7    = 1u << 7,  // INEPTFSAV bit 7
    INEPTFSAV8    = 1u << 8,  // INEPTFSAV bit 8
    INEPTFSAV9    = 1u << 9,  // INEPTFSAV bit 9
    INEPTFSAV10   = 1u << 10,  // INEPTFSAV bit 10
    INEPTFSAV11   = 1u << 11,  // INEPTFSAV bit 11
    INEPTFSAV12   = 1u << 12,  // INEPTFSAV bit 12
    INEPTFSAV13   = 1u << 13,  // INEPTFSAV bit 13
    INEPTFSAV14   = 1u << 14,  // INEPTFSAV bit 14
    INEPTFSAV15   = 1u << 15,  // INEPTFSAV bit 15
  };

  /**
   * @brief OTG_DOEPCTL bits (RM0385).
   *
   * Use these values to manipulate the OTG_DOEPCTL register.
   */
  enum class OTG_DOEPCTL : std::uint32_t
  {
    MPSIZ0        = 1u << 0,  // Maximum packet size
    MPSIZ1        = 1u << 1,  // MPSIZ bit 1
    MPSIZ2        = 1u << 2,  // MPSIZ bit 2
    MPSIZ3        = 1u << 3,  // MPSIZ bit 3
    MPSIZ4        = 1u << 4,  // MPSIZ bit 4
    MPSIZ5        = 1u << 5,  // MPSIZ bit 5
    MPSIZ6        = 1u << 6,  // MPSIZ bit 6
    MPSIZ7        = 1u << 7,  // MPSIZ bit 7
    MPSIZ8        = 1u << 8,  // MPSIZ bit 8
    MPSIZ9        = 1u << 9,  // MPSIZ bit 9
    MPSIZ10       = 1u << 10,  // MPSIZ bit 10
    USBAEP        = 1u << 15,  // USB active endpoint
    EONUM         = 1u << 16,  // Even/odd frame
    NAKSTS        = 1u << 17,  // NAK status
    EPTYP0        = 1u << 18,  // Endpoint type
    EPTYP1        = 1u << 19,  // EPTYP bit 1
    SNPM          = 1u << 20,  // Snoop mode
    STALL         = 1u << 21,  // STALL handshake
    CNAK          = 1u << 26,  // Clear NAK
    SNAK          = 1u << 27,  // Set NAK
    SD0PID        = 1u << 28,  // Set DATA0 PID
    SD1PID        = 1u << 29,  // Set DATA1 PID
    EPDIS         = 1u << 30,  // Endpoint disable
    EPENA         = 1u << 31,  // Endpoint enable
  };

  /**
   * @brief OTG_DOEPINT bits (RM0385).
   *
   * Use these values to manipulate the OTG_DOEPINT register.
   */
  enum class OTG_DOEPINT : std::uint32_t
  {
    XFRC          = 1u << 0,  // Transfer completed interrupt
    EPDISD        = 1u << 1,  // Endpoint disabled interrupt
    AHBERR        = 1u << 2,  // AHB error for USB OTG HS
    STUP          = 1u << 3,  // SETUP phase done
    OTEPDIS       = 1u << 4,  // OUT token received when endpoint disabled
    STSPHSRX      = 1u << 5,  // Status phase received for control write
    B2BSTUP       = 1u << 6,  // Back-to-back SETUP packets received for USB OTG HS
    OUTPKTERR     = 1u << 8,  // OUT packet error for USB OTG HS
    BERR          = 1u << 12,  // Babble error interrupt
    NAK           = 1u << 13,  // NAK input
    NYET          = 1u << 14,  // NYET interrupt for USB OTG HS
    STPKTRX       = 1u << 15,  // Setup packet received for USB OTG HS
  };

  /**
   * @brief OTG_DOEPTSIZ bits (RM0385).
   *
   * Use these values to manipulate the OTG_DOEPTSIZ register.
   */
  enum class OTG_DOEPTSIZ : std::uint32_t
  {
    XFRSIZ0       = 1u << 0,  // Transfer size
    XFRSIZ1       = 1u << 1,  // XFRSIZ bit 1
    XFRSIZ2       = 1u << 2,  // XFRSIZ bit 2
    XFRSIZ3       = 1u << 3,  // XFRSIZ bit 3
    XFRSIZ4       = 1u << 4,  // XFRSIZ bit 4
    XFRSIZ5       = 1u << 5,  // XFRSIZ bit 5
    XFRSIZ6       = 1u << 6,  // XFRSIZ bit 6
    XFRSIZ7       = 1u << 7,  // XFRSIZ bit 7
    XFRSIZ8       = 1u << 8,  // XFRSIZ bit 8
    XFRSIZ9       = 1u << 9,  // XFRSIZ bit 9
    XFRSIZ10      = 1u << 10,  // XFRSIZ bit 10
    XFRSIZ11      = 1u << 11,  // XFRSIZ bit 11
    XFRSIZ12      = 1u << 12,  // XFRSIZ bit 12
    XFRSIZ13      = 1u << 13,  // XFRSIZ bit 13
    XFRSIZ14      = 1u << 14,  // XFRSIZ bit 14
    XFRSIZ15      = 1u << 15,  // XFRSIZ bit 15
    XFRSIZ16      = 1u << 16,  // XFRSIZ bit 16
    XFRSIZ17      = 1u << 17,  // XFRSIZ bit 17
    XFRSIZ18      = 1u << 18,  // XFRSIZ bit 18
    PKTCNT0       = 1u << 19,  // Packet count
    PKTCNT1       = 1u << 20,  // PKTCNT bit 1
    PKTCNT2       = 1u << 21,  // PKTCNT bit 2
    PKTCNT3       = 1u << 22,  // PKTCNT bit 3
    PKTCNT4       = 1u << 23,  // PKTCNT bit 4
    PKTCNT5       = 1u << 24,  // PKTCNT bit 5
    PKTCNT6       = 1u << 25,  // PKTCNT bit 6
    PKTCNT7       = 1u << 26,  // PKTCNT bit 7
    PKTCNT8       = 1u << 27,  // PKTCNT bit 8
    PKTCNT9       = 1u << 28,  // PKTCNT bit 9
    RXDPID0       = 1u << 29,  // Received data PID
    RXDPID1       = 1u << 30,  // RXDPID bit 1
  };

  /**
   * @brief OTG_DOEPDMA bits (RM0385).
   *
   * Use these values to manipulate the OTG_DOEPDMA register.
   */
  enum class OTG_DOEPDMA : std::uint32_t
  {
    DMAADDR0      = 1u << 0,  // DMA Address
    DMAADDR1      = 1u << 1,  // DMAADDR bit 1
    DMAADDR2      = 1u << 2,  // DMAADDR bit 2
    DMAADDR3      = 1u << 3,  // DMAADDR bit 3
    DMAADDR4      = 1u << 4,  // DMAADDR bit 4
    DMAADDR5      = 1u << 5,  // DMAADDR bit 5
    DMAADDR6      = 1u << 6,  // DMAADDR bit 6
    DMAADDR7      = 1u << 7,  // DMAADDR bit 7
    DMAADDR8      = 1u << 8,  // DMAADDR bit 8
    DMAADDR9      = 1u << 9,  // DMAADDR bit 9
    DMAADDR10     = 1u << 10,  // DMAADDR bit 10
    DMAADDR11     = 1u << 11,  // DMAADDR bit 11
    DMAADDR12     = 1u << 12,  // DMAADDR bit 12
    DMAADDR13     = 1u << 13,  // DMAADDR bit 13
    DMAADDR14     = 1u << 14,  // DMAADDR bit 14
    DMAADDR15     = 1u << 15,  // DMAADDR bit 15
    DMAADDR16     = 1u << 16,  // DMAADDR bit 16
    DMAADDR17     = 1u << 17,  // DMAADDR bit 17
    DMAADDR18     = 1u << 18,  // DMAADDR bit 18
    DMAADDR19     = 1u << 19,  // DMAADDR bit 19
    DMAADDR20     = 1u << 20,  // DMAADDR bit 20
    DMAADDR21     = 1u << 21,  // DMAADDR bit 21
    DMAADDR22     = 1u << 22,  // DMAADDR bit 22
    DMAADDR23     = 1u << 23,  // DMAADDR bit 23
    DMAADDR24     = 1u << 24,  // DMAADDR bit 24
    DMAADDR25     = 1u << 25,  // DMAADDR bit 25
    DMAADDR26     = 1u << 26,  // DMAADDR bit 26
    DMAADDR27     = 1u << 27,  // DMAADDR bit 27
    DMAADDR28     = 1u << 28,  // DMAADDR bit 28
    DMAADDR29     = 1u << 29,  // DMAADDR bit 29
    DMAADDR30     = 1u << 30,  // DMAADDR bit 30
    DMAADDR31     = 1u << 31,  // DMAADDR bit 31
  };

  /**
   * @brief OTG_PCGCCTL bits (RM0385).
   *
   * Use these values to manipulate the OTG_PCGCCTL register.
   */
  enum class OTG_PCGCCTL : std::uint32_t
  {
    STPPCLK       = 1u << 0,  // Stop PHY clock
    GATEHCLK      = 1u << 1,  // Gate HCLK
    PHYSUSP       = 1u << 4,  // PHY suspended
    ENL1GTG       = 1u << 5,  // Enable sleep clock gating
    PHYSLEEP      = 1u << 6,  // PHY in Sleep
    SUSP          = 1u << 7,  // Deep Sleep
  };

} // namespace usb
