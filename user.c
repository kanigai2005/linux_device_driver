#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/ioctl.h>
#include <string.h>

#include "ioctl.h"

int main()
{
    int fd;
    char buff[100];
    int temp;

    fd = open("/dev/my_device1", O_RDWR);

    if (fd < 0)
    {
        perror("Failed to open device");
        return 1;
    }

    printf("=====================================\n");
    printf(" Mock Platform Driver Test Program\n");
    printf("=====================================\n\n");

    /* ---------------- EEPROM WRITE ---------------- */

    printf("Enter string to write into EEPROM: ");
    scanf("%99s", buff);

    if (write(fd, buff, strlen(buff)) < 0)
    {
        perror("Write failed");
    }
    else
    {
        printf("EEPROM Write Successful\n\n");
    }

    /* ---------------- EEPROM READ ---------------- */

    lseek(fd, 0, SEEK_SET);

    memset(buff, 0, sizeof(buff));

    int ret = read(fd, buff, sizeof(buff) - 1);

    if (ret < 0)
    {
        perror("Read failed");
    }
    else
    {
        buff[ret] = '\0';
        printf("EEPROM Data : %s\n\n", buff);
    }

    /* ---------------- LED TEST ---------------- */

    printf("Turning LED ON...\n");
    ioctl(fd, ON);

    sleep(2);

    printf("Turning LED OFF...\n");
    ioctl(fd, OFF);

    printf("\n");

    /* ---------------- GET TEMP ---------------- */

    if (ioctl(fd, GET_TEMP, &temp) == 0)
    {
        printf("Current Temperature = %d\n", temp);
    }
    else
    {
        perror("GET_TEMP failed");
    }

    /* ---------------- SET TEMP ---------------- */

    printf("\nEnter new temperature: ");
    scanf("%d", &temp);

    if (ioctl(fd, SET_TEMP, &temp) == 0)
    {
        printf("Temperature Updated\n");
    }
    else
    {
        perror("SET_TEMP failed");
    }

    /* ---------------- VERIFY TEMP ---------------- */

    temp = 0;

    if (ioctl(fd, GET_TEMP, &temp) == 0)
    {
        printf("Updated Temperature = %d\n", temp);
    }
    else
    {
        perror("GET_TEMP failed");
    }

    /* ---------------- CLEAR EEPROM ---------------- */

    printf("\nClearing EEPROM...\n");

    ioctl(fd, CLEAR_EEPROM);

    lseek(fd, 0, SEEK_SET);

    memset(buff, 0, sizeof(buff));

    ret = read(fd, buff, sizeof(buff) - 1);

    if (ret > 0)
    {
        buff[ret] = '\0';

        if (strlen(buff) == 0)
            printf("EEPROM Successfully Cleared\n");
        else
            printf("EEPROM Still Contains : %s\n", buff);
    }

    close(fd);

    printf("\nAll Tests Completed Successfully.\n");

    return 0;
}