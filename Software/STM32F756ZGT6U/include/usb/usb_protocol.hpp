#pragma once

namespace usb
{

  namespace FieldOffset
  {
    constexpr std::uint8_t bRequest = 8u;
    constexpr std::uint8_t wValueLowByte = 16u;
    constexpr std::uint8_t wValueHighByte = 24u;
    constexpr std::uint8_t wLength = 16u;
  }

  // USB revision 9.0 table 9-3: bmRequestType values used by standard requests
  enum class bmRequestType : std::uint32_t 
  {
    SetDevice    = 0x00, // Host->Device, Standard, Device
    SetInterface = 0x01, // Host->Device, Standard, Interface
    SetEndpoint  = 0x02, // Host->Device, Standard, Endpoint
    GetDevice    = 0x80, // Device->Host, Standard, Device
    GetInterface = 0x81, // Device->Host, Standard, Interface
    GetEndpoint  = 0x82, // Device->Host, Standard, Endpoint
  };
  
  // USB revision 9.0 t able 9-4: Standard request codes (bRequest)
  enum class bRequest : std::uint32_t 
  {
    GetStatus        = 0x00 << FieldOffset::bRequest,
    ClearFeature     = 0x01 << FieldOffset::bRequest,
    // 0x02 reserved
    SetFeature       = 0x03 << FieldOffset::bRequest,
    // 0x04 reserved
    SetAddress       = 0x05 << FieldOffset::bRequest,
    GetDescriptor    = 0x06 << FieldOffset::bRequest,
    SetDescriptor    = 0x07 << FieldOffset::bRequest,
    GetConfiguration = 0x08 << FieldOffset::bRequest,
    SetConfiguration = 0x09 << FieldOffset::bRequest,
    GetInterface     = 0x0A << FieldOffset::bRequest,
    SetInterface     = 0x0B << FieldOffset::bRequest,
    SynchFrame       = 0x0C << FieldOffset::bRequest,
  };
  
  // USB revision 9.0 t able 9-5: Descriptor types (high byte of wValue for Get/SetDescriptor)
  enum class DescriptorType : std::uint32_t 
  {
    Device           = 0x01 << FieldOffset::wValueHighByte,
    Configuration    = 0x02 << FieldOffset::wValueHighByte,
    String           = 0x03 << FieldOffset::wValueHighByte,
    Interface        = 0x04 << FieldOffset::wValueHighByte,
    Endpoint         = 0x05 << FieldOffset::wValueHighByte,
    DeviceQualifier  = 0x06 << FieldOffset::wValueHighByte,
    OtherSpeedConfig = 0x07 << FieldOffset::wValueHighByte,
    InterfacePower   = 0x08 << FieldOffset::wValueHighByte,
  };
  
  // USB revision 9.0 table 9-6: Standard feature selectors
  enum class FeatureSelector : std::uint8_t 
  {
    EndpointHalt       = 0u,
    DeviceRemoteWakeup = 1u << 0,
    TestMode           = 1u << 1,
  };
  
  enum class wLenghtConsts : std::uint32_t
  {
    MIN = static_cast<std::uint64_t>(8u)   << FieldOffset::wLength,
    MAX = static_cast<std::uint64_t>(255u) << FieldOffset::wLength,
  };
  
  constexpr std::uint32_t EMPTY_REQUEST_WORD = 0u;

  namespace MAX_PACKET_SIZE
  {
    constexpr std::uint32_t FS = 16;
    constexpr std::uint32_t HS = 256;
  }
}