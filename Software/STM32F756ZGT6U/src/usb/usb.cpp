#include "basic_timer/basic_timer_bits.hpp"
#include "global/addresses.hpp"
#include "global/global_vars.hpp"
#include "usb/usb.hpp"
#include "usb/usb_protocol.hpp"
#include "utils/enum_utils.hpp"
#include "utils/bit_manipultion.hpp"

namespace usb
{
  USB::USB(const std::uint32_t usb_address, basic_timer::BasicTimer& basic_timer)
  : 
    usb_regs(reinterpret_cast<volatile USB_REGS*>(usb_address)),
    basic_timer_(basic_timer)
  {}

  void USB::otg_core_init(bool is_host)
  {
    // Set global interrupt mask
    set_bits(usb_regs->OTG_GAHBCFG, OTG_GAHBCFG::GINTMSK);

    // Set Rx FIFO non empty
    set_bits(usb_regs->OTG_GINTMSK, OTG_GINTMSK::RXFLVLM);

    // Explicitly disable HNP and SRP
    clear_bits(usb_regs->OTG_GUSBCFG, OTG_GUSBCFG::SRPCAP | OTG_GUSBCFG::HNPCAP);

    // Unmask Mode mismatch and OTG interrupt mask
    set_bits(usb_regs->OTG_GINTMSK, OTG_GINTMSK::MMISM | OTG_GINTMSK::OTGINT);

    // Enable FS PHY
    set_bits(usb_regs->OTG_GCCFG, OTG_GCCFG::PWRDWN);    
    
    if (is_host)
    {
      // Force Host mode with time delay
      set_bits(usb_regs->OTG_GUSBCFG, OTG_GUSBCFG::FHMOD);      
    } else {
      // Force Host mode with time delay
      set_bits(usb_regs->OTG_GUSBCFG, OTG_GUSBCFG::FDMOD);
    }
    basic_timer_.wait_for(DELAY::USB_MODE, basic_timer::DURATION::MILLI_SECONDS);
  }

  void USB::port_reset(bool is_hs)
  {
    // Initiate the port reset by setting the PRST bit
    set_bits_rc_w1(
      usb_regs->OTG_HPRT, 
      OTG_HPRT::PRST,
      OTG_HPRT::PENA | OTG_HPRT::PCDET | OTG_HPRT::PENCHNG | OTG_HPRT::POCCHNG
    );
    // Wait for n (depending on device type) milliseconds for the port reset to complete
    basic_timer_.wait_for(
      is_hs ? DELAY::HS::RESET : DELAY::FS::RESET, 
      basic_timer::DURATION::MILLI_SECONDS
    );
    // Clear the port reset PRST bit
    clear_bits_rc_w1(
      usb_regs->OTG_HPRT, 
      OTG_HPRT::PRST,
      OTG_HPRT::PENA | OTG_HPRT::PCDET | OTG_HPRT::PENCHNG | OTG_HPRT::POCCHNG
    );
  } 

  void USB::otg_host_init()
  {
    // Enable host port interrupt
    set_bits(usb_regs->OTG_GINTSTS, OTG_GINTSTS::HPRTINT);
    
    // Set PHY clock to run at 48 MHz
    set_bits(usb_regs->OTG_HCFG, OTG_HCFG::FSLSPCS0);
    clear_bits(usb_regs->OTG_HCFG, OTG_HCFG::FSLSPCS1);
    
    // Enable port power
    set_bits(
      usb_regs->OTG_HPRT, 
      OTG_HPRT::PPWR
    );

    // Check that a port connect has been detected
    while (!test_bits(usb_regs->OTG_HPRT, OTG_HPRT::PCDET));

    // Do a port reset
    port_reset(true);

    // The function above masks PENCHNG somehow given the rc_w1 usage, look into that

    // Wait until port enable to take effect
    while (!test_bits(usb_regs->OTG_HPRT, OTG_HPRT::PENCHNG));

    // Get the port speed
    std::uint32_t port_speed = 
      test_bits(usb_regs->OTG_HPRT, OTG_HPRT::PSPD0) * global_vars::BIT_0 | 
      test_bits(usb_regs->OTG_HPRT, OTG_HPRT::PSPD1) * global_vars::BIT_1;

    // Clear the frame interval register
    clear_bits(usb_regs->OTG_HFIR, global_vars::INV_HALF_REG);

    // Set the frame interval based on the port speed
    if (port_speed == USB_SPEED::LOW_SPEED)
    {
      // Set the frame interval for low speed
      set_bits(usb_regs->OTG_HFIR, OTG_HFIR::FRIVL_LS);
      // Select the PHY clock for low speed
      set_bits(usb_regs->OTG_HCFG, OTG_HCFG::FSLSPCS1);
      clear_bits(usb_regs->OTG_HCFG, OTG_HCFG::FSLSPCS0);
    } else  {
      if (port_speed == USB_SPEED::FULL_SPEED) {
        // Set the frame interval for full speed
        set_bits(usb_regs->OTG_HFIR, OTG_HFIR::FRIVL_FS);
      } else {
        // Set the frame interval for high speed
        set_bits(usb_regs->OTG_HFIR, OTG_HFIR::FRIVL_HS);
      }
      // Select the PHY clock for high speed
      set_bits(usb_regs->OTG_HCFG, OTG_HCFG::FSLSPCS0);
      clear_bits(usb_regs->OTG_HCFG, OTG_HCFG::FSLSPCS1);
    }

    // Set the port speed
    set_bits(usb_regs->OTG_HCFG, port_speed);

    // Determine if the port is full speed
    bool is_hs = port_speed == USB_SPEED::HIGH_SPEED;

    // Do a port reset again
    port_reset(is_hs);

    // Clear the FIFO registers
    clear_bits(usb_regs->OTG_GRXFSIZ, global_vars::INV_HALF_REG);
    clear_bits(usb_regs->OTG_DIEPTXF0_HNPTXFSIZ, global_vars::INV_REG);
    clear_bits(usb_regs->OTG_HPTXFSIZ, global_vars::INV_REG);

    // Set the FIFO sizes based on the port speed
    if (is_hs)
    {
      // Set the high speed receive FIFO size
      set_bits(usb_regs->OTG_GRXFSIZ, FIFO_SIZE::HS::RX_FIFO_WORDS);
      // Set the high speed non-periodic transmit FIFO size
      set_bits(
        usb_regs->OTG_DIEPTXF0_HNPTXFSIZ, 
        FIFO_SIZE::HS::NPTX_FIFO_WORDS << global_vars::HALF_REG_SZ | FIFO_SIZE::HS::NPTX_START
      );
      // Set the high speed periodic transmit FIFO size
      set_bits(
        usb_regs->OTG_HPTXFSIZ, 
        FIFO_SIZE::HS::PTX_FIFO_WORDS << global_vars::HALF_REG_SZ | FIFO_SIZE::HS::PTX_START
      );
    } else {
      // Set the full speed receive FIFO size
      set_bits(usb_regs->OTG_GRXFSIZ, FIFO_SIZE::FS::RX_FIFO_WORDS);
      // Set the full speed non-periodic transmit FIFO size
      set_bits(
        usb_regs->OTG_DIEPTXF0_HNPTXFSIZ, 
        FIFO_SIZE::FS::NPTX_FIFO_WORDS << global_vars::HALF_REG_SZ | FIFO_SIZE::FS::NPTX_START
      );
      // Set the full speed periodic transmit FIFO size
      set_bits(
        usb_regs->OTG_HPTXFSIZ, 
        FIFO_SIZE::FS::PTX_FIFO_WORDS << global_vars::HALF_REG_SZ | FIFO_SIZE::FS::PTX_START
      );
    }
  }

  void USB::otg_device_init()
  {
    // TODO: Implement the OTG Device initialization
  }

  void USB::general_channel_init()
  {
    // Enable channel interrupt
    set_bits(usb_regs->OTG_GINTMSK, OTG_GINTMSK::HCIM);

    // Enable RX FIFO and TX periodic/nonperiodic fifo interrupts
    set_bits(usb_regs->OTG_GINTMSK, 
      OTG_GINTMSK::RXFLVLM | OTG_GINTMSK::NPTXFEM | OTG_GINTMSK::PTXFEM
    );
  }

  void USB::init(bool is_host)
  {
    // Perform the OTG Core initialization
    otg_core_init(is_host);

    if (is_host)
    {
      // Perform the OTG Host initialization
      otg_host_init();
    } else {
      // Perform the OTG Device initialization
      otg_device_init();
    }
    // Perform the general channel initialization
    general_channel_init();
  }

  bool USB::prepare_channel
  (
    USB_CHANNEL ch, 
    std::uint32_t trnsfr_sz, 
    std::uint32_t pckt_cnt, 
    DATA_PID data_pid
  )
  {
    // Unmask the channels' interrupt
    set_bits(usb_regs->OTG_HAINTMSK, global_vars::BIT_0 << ch);

    // Enable the channels' communication interrupts
    set_bits(
      usb_regs->OTG_HOST_CHANNEL[static_cast<std::uint32_t>(ch)].OTG_HCINTMSK,
      OTG_HCINTMSK::XFRCM | OTG_HCINTMSK::CHHM | OTG_HCINTMSK::STALLM | 
      OTG_HCINTMSK::NAKM | OTG_HCINTMSK::ACKM | OTG_HCINTMSK::TXERRM | 
      OTG_HCINTMSK::BBERRM | OTG_HCINTMSK::FRMORM | OTG_HCINTMSK::DTERRM
    );

    // Clear the transfer size, packet count, and data PID fields of the HCTSIZ register
    clear_bits(
      usb_regs->OTG_HOST_CHANNEL[static_cast<std::uint32_t>(ch)].OTG_HCTSIZ, 
      OTG_HCTSIZ::XFRSIZ_MASK | OTG_HCTSIZ::PKTCNT_MASK | OTG_HCTSIZ::DPID_MASK
    );

    // Check if the transfer size, and packet count are within the valid ranges
    if (trnsfr_sz > OTG_HCTSIZ::XFRSIZ_MASK || (pckt_cnt << OTG_HCTSIZ::PKTCNT_BIT) > OTG_HCTSIZ::PKTCNT_MASK)
    {
      return false;
    }

    // Set the transfer size, packet count, and data PID fields of the HCTSIZ register
    set_bits(
      usb_regs->OTG_HOST_CHANNEL[static_cast<std::uint32_t>(ch)].OTG_HCTSIZ, 
      trnsfr_sz | (pckt_cnt << OTG_HCTSIZ::PKTCNT_BIT) | data_pid 
    );

    return true;
  }

  bool USB::init_channel(
    USB_CHANNEL ch,
    std::uint32_t trnsfr_sz,
    std::uint32_t pckt_cnt,
    DATA_PID data_pid,
    std::uint32_t max_pckt_sz,
    std::uint32_t endpt_num,
    ENDPOINT_DIRECTION endpt_dir,
    ENDPOINT_TYPE endpt_type,
    std::uint32_t device_addr
  )
  {
    // Prepare the channel to be initialized for the setup transaction
    bool is_prepared = prepare_channel(ch, trnsfr_sz, pckt_cnt, data_pid);
    
    if (!is_prepared)
    {
      return false;
    }

    // Clear the channel HCCHAR register
    clear_bits(
      usb_regs->OTG_HOST_CHANNEL[static_cast<std::uint32_t>(ch)].OTG_HCCHAR,
      ~(OTG_HCCHAR::RESERVED0 | OTG_HCCHAR::MCNT0)
    );

    if (
      max_pckt_sz > OTG_HCCHAR::MAX_MAXPACKETSIZE ||
      endpt_num > OTG_HCCHAR::MAX_EPNUM ||
      device_addr > OTG_HCCHAR::MAX_DAD
    )
    {
      return false;
    }

    // Configure the channel HCCHAR register
    set_bits(
      usb_regs->OTG_HOST_CHANNEL[static_cast<std::uint32_t>(ch)].OTG_HCCHAR,
      max_pckt_sz | endpt_num << OTG_HCCHAR::EPNUM_BIT |
      endpt_type | endpt_dir | OTG_HCCHAR::MCNT0 | device_addr << OTG_HCCHAR::DAD_BIT
    );

    if(connected_device_speed == USB_SPEED::LOW_SPEED)
      set_bits(usb_regs->OTG_HOST_CHANNEL[static_cast<std::uint32_t>(ch)].OTG_HCCHAR, OTG_HCCHAR::LSDEV);

    // Enable the channel
    set_bits(usb_regs->OTG_HOST_CHANNEL[static_cast<std::uint32_t>(ch)].OTG_HCCHAR, OTG_HCCHAR::CHENA);

    return true;
  }

  bool USB::setup_transaction(USB_CHANNEL ch)
  {
    // Initialize an empty setup packet words 0 and 1
    volatile std::uint32_t request_word_0 = EMPTY_REQUEST_WORD;
    volatile std::uint32_t request_word_1 = EMPTY_REQUEST_WORD;
    
    // Create the first word of the setup packet to send in nonperiodic FIFO
    set_bits(
      request_word_0,
      bmRequestType::GetDevice | bRequest::GetDescriptor | DescriptorType::Device 
    );
    // Create the second word of the setup packet to send in nonperiodic FIFO
    set_bits(request_word_1, wLenghtConsts::MIN);

    // The start of the channel fifo
    volatile std::uint32_t* ch_fifo_start = reinterpret_cast<volatile std::uint32_t*>(
      addresses::USB_OTG_FS + OFFSET::FIFO + ch * OFFSET::FIFO
    );
    
    // Write the setup packet words to the correct fifo offset
    *ch_fifo_start = request_word_0;
    *ch_fifo_start = request_word_1;

    // Compile and Check for XFRC (and ACK) in OTG_HCINT0 for arrival of the setup packet
    while (
      !test_bits(
        usb_regs->OTG_HOST_CHANNEL[static_cast<std::uint32_t>(ch)].OTG_HCINT, 
        OTG_HCINT::XFRC | OTG_HCINT::ACK
      )
    );

    return true;
  }

  USB::GRXSTSP USB::read_FIFO(USB_CHANNEL ch)
  {
    USB::GRXSTSP data;
    
    // Test whether new read FIFO data is actually available
    if(!test_bits(usb_regs->OTG_GINTSTS, OTG_GINTSTS::RXFLVL))
      return data;

    std::uint32_t fifo_status = usb_regs->OTG_GRXSTSP;

    data.CHNUM  = fifo_status & static_cast<std::uint32_t>(OTG_GRXSTSP::CHNUM_MASK);
    data.NBYTES = (fifo_status & static_cast<std::uint32_t>(OTG_GRXSTSP::BCNT_MASK)) >> global_vars::FOUR;
    data.DPID   = (fifo_status & static_cast<std::uint32_t>(OTG_GRXSTSP::DPID_MASK)) >> global_vars::FIFTEEN;
    data.PKTSTS = (fifo_status & static_cast<std::uint32_t>(OTG_GRXSTSP::PKTSTS_MASK)) >> global_vars::SEVENTEEN;

    // The start of the channel fifo
    volatile std::uint32_t* ch_fifo_start = reinterpret_cast<volatile std::uint32_t*>(
      addresses::USB_OTG_FS + OFFSET::FIFO + ch * OFFSET::FIFO
    );

    std::uint32_t words_read = data.NBYTES / global_vars::FOUR;
    if(data.NBYTES % global_vars::FOUR != 0)
      words_read++;

    for(std::uint32_t i = 0; i < words_read; i++)
    {
      // read/pop the upper most value of the channels fifo
      data.bytes[i] = *ch_fifo_start;
    }

    return data;
  }

  void USB::connect_to_keyboard()
  {
    // Initialize the setup control OUT channel
    init_channel(
      USB_CHANNEL::CH_0, TRANSFERSIZE::SETUP, PACKETCOUNT::MIN, 
      DATA_PID::SETUP, MAXPACKETSIZE::SETUP, EPNUMBER::ZERO, 
      ENDPOINT_DIRECTION::OUT, ENDPOINT_TYPE::CONTROL, DEVICE_ADDRESS::ZERO
    );

    // Make a setup transaction
    setup_transaction(USB_CHANNEL::CH_0);

    // Initialize the setup control IN channel
    init_channel(
      USB_CHANNEL::CH_1, TRANSFERSIZE::INTERRUPT_IN, PACKETCOUNT::MIN, 
      DATA_PID::DATA1, MAXPACKETSIZE::SETUP, EPNUMBER::ZERO, 
      ENDPOINT_DIRECTION::IN, ENDPOINT_TYPE::CONTROL, DEVICE_ADDRESS::ZERO
    );

    basic_timer_.wait_for(
      DELAY::FS::RESET, 
      basic_timer::DURATION::MILLI_SECONDS
    );

    USB::GRXSTSP setup_response = read_FIFO(USB_CHANNEL::CH_1);


    // Standard Device Descriptor byte 
    std::uint32_t max_pckt_sz = setup_response.bytes[global_vars::ONE] >> global_vars::TWENTY_FOUR;

    // TODO: Send the setup packet to the correct fifo offset 
    // and given the results configure other channels

    // Initialize the interrupt in channel
    //init_channel(USB_CHANNEL::CH_2, /* ... */);

  }

}
