#ifndef VCS_CLIENT_VEHICLE_HPP
#define VCS_CLIENT_VEHICLE_HPP
namespace clean_clients {
typedef unsigned char Byte;
struct Vehicle {Byte pad[86];short model;Byte toSource[0x264-88];Byte source;};
extern "C" Vehicle* previousVehicle;
}
#endif
