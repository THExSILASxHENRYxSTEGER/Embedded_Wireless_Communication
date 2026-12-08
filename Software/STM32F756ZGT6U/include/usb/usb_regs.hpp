/**
 * @file usb_regs.hpp
 * @brief USB OTG register map (Synopsys core) for STM32F756 FS/HS instances.
 *
 * Layout follows RM0385 (Table 268) per instance base
 * (addresses::USB_OTG_FS or addresses::USB_OTG_HS). Host channel count is 16 (HS) /
 * 12 (FS) in hardware; the map reserves 16 channel slots.
 */
#pragma once

#include <array>
#include <cstdint>

namespace usb
{

  /** Host channel register block (offset +0x00 .. +0x1F within each 0x20 stride). */
  struct USB_HOST_CHANNEL_REGS
  {
    volatile std::uint32_t                  OTG_HCCHAR;
    volatile std::uint32_t                  OTG_HCSPLT;
    volatile std::uint32_t                  OTG_HCINT;
    volatile std::uint32_t                  OTG_HCINTMSK;
    volatile std::uint32_t                  OTG_HCTSIZ;
    volatile std::uint32_t                  OTG_HCDMA;
    volatile std::array<std::uint32_t, 2>   UNUSED_MEM;
  };

  /** Device IN endpoint register block (offset +0x00 .. +0x1F within each 0x20 stride). */
  struct USB_IN_ENDPOINT_REGS
  {
    volatile std::uint32_t                  OTG_DIEPCTL;
    volatile std::array<std::uint32_t, 1>   UNUSED_MEM_0;
    volatile std::uint32_t                  OTG_DIEPINT;
    volatile std::array<std::uint32_t, 1>   UNUSED_MEM_1;
    volatile std::uint32_t                  OTG_DIEPTSIZ;
    volatile std::uint32_t                  OTG_DIEPDMA;
    volatile std::uint32_t                  OTG_DTXFSTS;
    volatile std::array<std::uint32_t, 1>   UNUSED_MEM_2;
  };

  /** Device OUT endpoint register block (offset +0x00 .. +0x1F within each 0x20 stride). */
  struct USB_OUT_ENDPOINT_REGS
  {
    volatile std::uint32_t                  OTG_DOEPCTL;
    volatile std::array<std::uint32_t, 1>   UNUSED_MEM_0;
    volatile std::uint32_t                  OTG_DOEPINT;
    volatile std::array<std::uint32_t, 1>   UNUSED_MEM_1;
    volatile std::uint32_t                  OTG_DOEPTSIZ;
    volatile std::uint32_t                  OTG_DOEPDMA;
    volatile std::array<std::uint32_t, 2>   UNUSED_MEM_2;
  };

  /**
   * @brief USB OTG core registers (global, host, device, endpoint control).
   */
  struct USB_REGS
  {
    volatile std::uint32_t                  OTG_GOTGCTL;
    volatile std::uint32_t                  OTG_GOTGINT;
    volatile std::uint32_t                  OTG_GAHBCFG;
    volatile std::uint32_t                  OTG_GUSBCFG;
    volatile std::uint32_t                  OTG_GRSTCTL;
    volatile std::uint32_t                  OTG_GINTSTS;
    volatile std::uint32_t                  OTG_GINTMSK;
    volatile std::uint32_t                  OTG_GRXSTSR;
    volatile std::uint32_t                  OTG_GRXSTSP;
    volatile std::uint32_t                  OTG_GRXFSIZ;
    volatile std::uint32_t                  OTG_DIEPTXF0_HNPTXFSIZ;
    volatile std::uint32_t                  OTG_HNPTXSTS;
    volatile std::array<std::uint32_t, 2>   UNUSED_MEM_0;
    volatile std::uint32_t                  OTG_GCCFG;
    volatile std::uint32_t                  OTG_CID;
    volatile std::array<std::uint32_t, 5>   UNUSED_MEM_1; // 0x040–0x053 (0x14 bytes)
    volatile std::uint32_t                  OTG_GLPMCFG;
    volatile std::array<std::uint32_t, 42>  UNUSED_MEM_2; // 0x058–0x0FF
    volatile std::uint32_t                  OTG_HPTXFSIZ;
    // OTG_DIEPTXF1..8 (HS, Table 268); FS uses 1..5 at same offsets
    volatile std::array<std::uint32_t, 8>   OTG_DIEPTXF;
    volatile std::array<std::uint32_t, 183> UNUSED_MEM_5;
    volatile std::uint32_t                  OTG_HCFG;
    volatile std::uint32_t                  OTG_HFIR;
    volatile std::uint32_t                  OTG_HFNUM;
    volatile std::array<std::uint32_t, 1>   UNUSED_MEM_6;
    volatile std::uint32_t                  OTG_HPTXSTS;
    volatile std::uint32_t                  OTG_HAINT;
    volatile std::uint32_t                  OTG_HAINTMSK;
    volatile std::array<std::uint32_t, 9>   UNUSED_MEM_7;
    volatile std::uint32_t                  OTG_HPRT;
    volatile std::array<std::uint32_t, 47>  UNUSED_MEM_8;
    volatile USB_HOST_CHANNEL_REGS          OTG_HOST_CHANNEL[16];
    volatile std::array<std::uint32_t, 64>  UNUSED_MEM_9;
    volatile std::uint32_t                  OTG_DCFG;
    volatile std::uint32_t                  OTG_DCTL;
    volatile std::uint32_t                  OTG_DSTS;
    volatile std::array<std::uint32_t, 1>   UNUSED_MEM_10;
    volatile std::uint32_t                  OTG_DIEPMSK;
    volatile std::uint32_t                  OTG_DOEPMSK;
    volatile std::uint32_t                  OTG_DAINT;
    volatile std::uint32_t                  OTG_DAINTMSK;
    volatile std::array<std::uint32_t, 2>   UNUSED_MEM_11;
    volatile std::uint32_t                  OTG_DVBUSDIS;
    volatile std::uint32_t                  OTG_DVBUSPULSE;
    volatile std::uint32_t                  OTG_DTHRCTL;
    volatile std::uint32_t                  OTG_DIEPEMPMSK;
    volatile std::uint32_t                  OTG_DEACHINT;
    volatile std::uint32_t                  OTG_DEACHMSK;
    volatile std::array<std::uint32_t, 1>   UNUSED_MEM_12;
    volatile std::uint32_t                  OTG_HS_DIEPEACHMSK1;
    volatile std::array<std::uint32_t, 15>  UNUSED_MEM_13;
    volatile std::uint32_t                  OTG_HS_DOEPEACHMSK1;
    volatile std::array<std::uint32_t, 30>  UNUSED_MEM_14;
    // 16 x 0x20 slots (0x900–0xAFF); FS/HS use fewer endpoints in hardware
    volatile USB_IN_ENDPOINT_REGS           OTG_IN_ENDPOINT[16];
    volatile USB_OUT_ENDPOINT_REGS          OTG_OUT_ENDPOINT[16];
    volatile std::array<std::uint32_t, 16>  OTG_PCGCCTL;
  };

}