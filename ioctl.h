// ioctl.h

#ifndef IOCTL_H
#define IOCTL_H
#define ON _IO('L', 1)
#define OFF _IO('L', 2)
#define GET_TEMP _IOR('L', 3, int)
#define SET_TEMP _IOW('L', 4, int)
#define CLEAR_EEPROM _IO('L', 5)
#endif