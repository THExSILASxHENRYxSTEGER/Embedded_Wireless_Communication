#pragma once

#include "basic_timer/basic_timer.hpp"
#include "global/addresses.hpp"
#include "usb_regs.hpp"
#include "usb_bits.hpp"
#include "usb_protocol.hpp"

#include <cstdint>
#include <memory>
#include <vector>

namespace usb
{
  class USB
  {
    public:
    
      USB(const std::uint32_t usb_address, basic_timer::BasicTimer& basic_timer);

      /**
       * @brief Initialize the USB peripheral.
       */
      void init(bool is_host=true);

      /**
       * @brief Connect to the keyboard device.
       *
       * Initiallize three channels for connection and data transfer.
       * Firstly, one control setup channel for a SETUP transaction. 
       * Secondly, one Interrupt IN channel for data transfer.
       * Thirdly, one control OUT channel for status transfer.
       */
      void connect_to_keyboard();
    
      ~USB() = default;

    private:

      // Members:

      /** Registers to manipulate the USB peripheral. */
      volatile USB_REGS* usb_regs;

      /** Basic timer to use for time delays. */
      basic_timer::BasicTimer& basic_timer_;

      /** Connected device speed state based on the USB_SPEED namespace, -1 if unknown*/
      std::int32_t connected_device_speed = -1;


      // Types:

      // Struct to pass the read data from a OTG_GRXSTSP register and the following FIFO data
      struct GRXSTSP
      {
        std::uint32_t CHNUM;
        std::uint32_t NBYTES;
        std::uint32_t DPID;
        std::uint32_t PKTSTS;
        std::array<std::uint32_t, MAX_PACKET_SIZE::FS> bytes;

        // Default ctor/dtor
        GRXSTSP() = default;
        ~GRXSTSP() = default;
      };

      // Methods:

      /**
       * @brief Initialize the OTG Core.
       *
       * Perform the OTG Core initialization as per RM0385 Rev 9 in section 37.16.1 on page 1451
       */
      void otg_core_init(bool is_host);

      /**
       * @brief Initialize the OTG Host.
       *
       * Perform the Host initialization as per RM0385 Rev 9 in section 37.16.2 on page 1452
       */
      void otg_host_init();

      /**
       * @brief Initialize the OTG Device.
       *
       * Perform the Device initialization as per RM0385 Rev 9 in section 37.16.3 on page 1453
       */
      void otg_device_init();

      /**
       * @brief Reset the USB port.
       *
       * Perform a port reset by setting the PRST bit in the OTG_HPRT register.
       */
      void port_reset(bool is_hs);

      /**
       * @brief Initialize all USB channels ability to be enabled and used.
       *
       * Perform the channel initialization as per RM0385 Rev 9 in section 37.16.4 on page 1454 until step 2.
       */
      void general_channel_init();

      /*
      * @brief Prepare a specific USB channel to be initialized and used.
      *
      * Perform the channel initialization as per RM0385 Rev 9 in section 37.16.4 on page 1454 from step 3 to step 5.
      */
      bool prepare_channel(USB_CHANNEL ch, std::uint32_t trnsfr_sz, std::uint32_t pckt_cnt, DATA_PID data_pid);

      /**
       * @brief Initialize a specific USB channel.
       */
      bool init_channel(
        USB_CHANNEL ch,
        std::uint32_t trnsfr_sz,
        std::uint32_t pckt_cnt,
        DATA_PID data_pid,
        std::uint32_t max_pckt_sz,
        std::uint32_t endpt_num,
        ENDPOINT_DIRECTION endpt_dir,
        ENDPOINT_TYPE endpt_type,
        std::uint32_t device_addr
      );

      /**
       * @brief Write the FIFO of a specific USB channel.
       *
       * Write the FIFO of a specific USB channel as per RM0385 Rev 9 in figure 464 on page 1456.
       */
      bool write_FIFO(USB_CHANNEL ch, std::uint32_t* data, std::uint32_t size);

      /**
       * @brief Read the FIFO of a specific USB channel.
       *
       * Read the FIFO of a specific USB channel as per RM0385 Rev 9 in figure 465 on page 1457.
       */
      GRXSTSP read_FIFO(USB_CHANNEL ch);

      /**
       * @brief Clear the HCINT interrupt of a specific USB channel.
       *
       * Clear the HCINT interrupt of a specific USB channel by setting the rc_w1 bits.
       */
      void clear_hcint(USB_CHANNEL ch);

      /**
       * @brief Perform a setup transaction on a specific USB channel.
       *
       * Perform the setup transaction as per USB Revision 2.0 
       */
      bool setup_transaction(USB_CHANNEL ch);

  };

  /** USB FS peripheral instance. */
  inline USB usb_otg_fs(addresses::USB_OTG_FS, basic_timer::basic_timer_6);
  /** USB HS peripheral instance. */
  inline USB usb_otg_hs(addresses::USB_OTG_HS, basic_timer::basic_timer_6);
}