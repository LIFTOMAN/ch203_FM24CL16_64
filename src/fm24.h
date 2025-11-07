#ifndef FM24_H_
#define FM24_H_
/* FM24CL16 FRAM */

/*===================================
CH32V203 <-> 24CL16 FRAM
________________________
B7(SDA)  <-> SDA
B6(SCL)  <-> SCL
B5       <-> WP
B4       <-> VCC (3.3V)
B3       <-> GND
====================================*/

#include "ch32v20x.h"
#include "debug.h"

#define FRAM_ADDRESS 0xA0  // >A0< FRAM address (1 0 1 0 A2 A1 A0)
#define INT_ADDR_BYTES 1      // FM24CL16=>1 FM24CL64=>2
// на маленьких ПЗУ старшие биты uint_16t плюсуются к адресу 0xA0
// внутренний адрес задаётся 1 байтом
//
// на больших ПЗУ 0xA0 плюсуется с пинами адреса на камне
// внутренний адрес занимает 2 байтами

#define WP_WRITE_EN GPIO_WriteBit(GPIOB, 5, Bit_RESET);
#define WP_WRITE_DIS GPIO_WriteBit(GPIOB, 5, Bit_SET);

#define FM24_POWER_ON GPIO_WriteBit(GPIOB, 4, Bit_SET);
#define FM24_POWER_OFF GPIO_WriteBit(GPIOB, 4, Bit_RESET);

uint16_t phy_addr;

void I2C_Init(uint32_t speed)
{
    GPIO_InitTypeDef GPIO_InitStructure = {0};
    I2C_InitTypeDef I2C_InitStructure = {0};

    // Enable clocks
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_I2C1, ENABLE);

    // Configure FM24 pins: WP
    // GPIO_InitStructure.GPIO_Pin = GPIO_Pin_4 | GPIO_Pin_5;
    // GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    // GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
    // GPIO_Init(GPIOB, &GPIO_InitStructure);

    // Configure I2C pins: PA2(SCL), PA3(SDA)
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_6 | GPIO_Pin_7;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_OD;  // Open drain
    GPIO_Init(GPIOB, &GPIO_InitStructure);

    // I2C configuration
    I2C_InitStructure.I2C_ClockSpeed = speed;
    I2C_InitStructure.I2C_Mode = I2C_Mode_I2C;
    I2C_InitStructure.I2C_DutyCycle = I2C_DutyCycle_2;  // 2
    I2C_InitStructure.I2C_OwnAddress1 = 0x00;
    I2C_InitStructure.I2C_Ack = I2C_Ack_Disable;
    I2C_InitStructure.I2C_AcknowledgedAddress = I2C_AcknowledgedAddress_7bit;

    I2C_Init(I2C1, &I2C_InitStructure);
    I2C_Cmd(I2C1, ENABLE);
}

uint8_t I2C_WaitReady(void)
{
    uint32_t timeout = 100000;
    while (I2C_GetFlagStatus(I2C1, I2C_FLAG_BUSY))
    {
        if (timeout-- == 0) return 0;
    }
    return 1;
}

uint8_t I2C_Start(void)
{
    I2C_GenerateSTART(I2C1, ENABLE);
    uint32_t timeout = 100000;
    while (!I2C_CheckEvent(I2C1, I2C_EVENT_MASTER_MODE_SELECT))
    {
        if (timeout-- == 0) return 0;
    }
    return 1;
}

void I2C_Stop(void)
{
    I2C_GenerateSTOP(I2C1, ENABLE);
}

uint8_t I2C_Address(uint8_t direction)
{
    //debug page info
    // if (direction == I2C_Direction_Receiver)
    //     printf("RS-");
    // uint8_t diag_addr = phy_addr + FRAM_ADDRESS;
    // printf("%02X \r\n", diag_addr);

    if (INT_ADDR_BYTES == 1)
        I2C_Send7bitAddress(I2C1, phy_addr + FRAM_ADDRESS, direction);
    //I2C_Send7bitAddress(I2C1, FRAM_ADDRESS + phy_addr, direction);

    if (INT_ADDR_BYTES == 2)
        I2C_Send7bitAddress(I2C1, FRAM_ADDRESS, direction);

    uint32_t timeout = 100000;
    if (direction == I2C_Direction_Transmitter)
    {
        while (!I2C_CheckEvent(I2C1, I2C_EVENT_MASTER_TRANSMITTER_MODE_SELECTED))
        {
            if (timeout-- == 0) return 0;
        }
    }
    else
    {
        while (!I2C_CheckEvent(I2C1, I2C_EVENT_MASTER_RECEIVER_MODE_SELECTED))
        {
            if (timeout-- == 0) return 0;
        }
    }

    return 1;
}

uint8_t I2C_Write(uint8_t data)
{
    I2C_SendData(I2C1, data);
    uint32_t timeout = 100000;
    while (!I2C_CheckEvent(I2C1, I2C_EVENT_MASTER_BYTE_TRANSMITTED))
    {
        if (timeout-- == 0) return 0;
    }
    return 1;
}

uint8_t I2C_Read_ACK(void)
{
    I2C_AcknowledgeConfig(I2C1, ENABLE);
    uint32_t timeout = 100000;
    while (!I2C_CheckEvent(I2C1, I2C_EVENT_MASTER_BYTE_RECEIVED))
    {
        if (timeout-- == 0) return 0;
    }
    return I2C_ReceiveData(I2C1);
}

uint8_t I2C_Read_NACK(void)
{
    I2C_AcknowledgeConfig(I2C1, DISABLE);
    uint32_t timeout = 100000;
    while (!I2C_CheckEvent(I2C1, I2C_EVENT_MASTER_BYTE_RECEIVED))
    {
        if (timeout-- == 0) return 0;
    }
    return I2C_ReceiveData(I2C1);
}

uint8_t FRAM_HandWriteByte(uint16_t addr, uint8_t data)
{
    I2C_Start();
    I2C_Address(I2C_Direction_Transmitter);
    I2C_Write(0);  // addr 
    I2C_Write(0);  // data
    I2C_Stop();
    return 1;
}

uint8_t FRAM_WriteByte(uint16_t addr, uint8_t data)
{
    if (!I2C_Start()) return 0;
    
    if (INT_ADDR_BYTES == 1)
    {
        phy_addr = addr >> 7;  // addr MSB
        I2C_Address(I2C_Direction_Transmitter);
        I2C_Write(addr & 0xFF);  // addr LSB
    }

    if (INT_ADDR_BYTES == 2)
    {
        I2C_Address(I2C_Direction_Transmitter);
        I2C_Write(addr >> 8);    // addr MSB
        I2C_Write(addr & 0xFF);  // addr LSB
    }

    I2C_Write(data);

    I2C_Stop();
    return 1;
}

uint8_t FRAM_Clear_Page(uint16_t addr)
{
    if (!I2C_Start()) return 0;

    if (INT_ADDR_BYTES == 1)
    {
        phy_addr = addr >> 7;    // addr MSB
        I2C_Address(I2C_Direction_Transmitter);
        I2C_Write(0x00);  // addr LSB
    }

    if (INT_ADDR_BYTES == 2)
    {
        I2C_Address(I2C_Direction_Transmitter);
        I2C_Write(addr >> 8);    // addr MSB
        I2C_Write(addr & 0xFF);  // addr LSB
    }

    for (int i = 0; i < 256; i++)
        I2C_Write(0xFF);

    I2C_Stop();
    return 1;
}

uint8_t FRAM_ReadByte(uint16_t addr)
{
    uint8_t data = 0;

    if (!I2C_WaitReady()) return 0;

    // Write address first
    I2C_Start();

    if (INT_ADDR_BYTES == 1)
    {
        phy_addr = addr >> 7;    // addr MSB
        I2C_Address(I2C_Direction_Transmitter);
        I2C_Write(addr & 0xFF);  // addr LSB
    }

    if (INT_ADDR_BYTES == 2)
    {
        I2C_Address(I2C_Direction_Transmitter);
        I2C_Write(addr >> 8);    // addr MSB
        I2C_Write(addr & 0xFF);  // addr LSB
    }

    // Restart for read
    if (!I2C_Start()) return 0;
    if (!I2C_Address(I2C_Direction_Receiver)) return 0;

    data = I2C_Read_NACK();
    I2C_Stop();

    return data;
}

uint16_t FRAM_WriteBuffer(uint16_t addr, uint8_t* data, uint16_t len)
{
    uint16_t i;

    if (!I2C_WaitReady()) return 0;

    if (!I2C_Start()) return 0;

    if (INT_ADDR_BYTES == 1)
    {
        phy_addr = addr >> 7;    // addr MSB
        I2C_Address(I2C_Direction_Transmitter);
        I2C_Write(addr & 0xFF);  // addr LSB
    }

    if (INT_ADDR_BYTES == 2)
    {
        I2C_Address(I2C_Direction_Transmitter);
        I2C_Write(addr >> 8);    // addr MSB
        I2C_Write(addr & 0xFF);  // addr LSB
    }

    //if (!I2C_Address(I2C_Direction_Transmitter)) return 0;

    for (i = 0; i < len; i++)
    {
        if (!I2C_Write(data[i]))
        {
            I2C_Stop();
            return i;  // Return number of bytes written
        }
    }

    I2C_Stop();
    return len;
}

uint16_t FRAM_ReadBuffer(uint16_t addr, uint8_t* buffer, uint16_t len)
{
    uint16_t i;
    
    if (!I2C_WaitReady()) return 0;

    // Write address first
    if (!I2C_Start()) return 0;

    if (INT_ADDR_BYTES == 1)
    {
        phy_addr = addr >> 7;    // addr MSB
        I2C_Address(I2C_Direction_Transmitter);
        I2C_Write(addr & 0xFF);  // addr LSB
    }

    if (INT_ADDR_BYTES == 2)
    {
        I2C_Address(I2C_Direction_Transmitter);
        I2C_Write(addr >> 8);    // addr MSB
        I2C_Write(addr & 0xFF);  // addr LSB
    }
    I2C_Stop();///test

    // Restart for read
    if (!I2C_Start()) return 0;
    if (!I2C_Address(I2C_Direction_Receiver)) return 0;

    for (i = 0; i < len; i++)
    {
        if (i == (len - 1))
            buffer[i] = I2C_Read_NACK();
        else
            buffer[i] = I2C_Read_ACK();
    }

    I2C_Stop();
    return len;
}

void FRAM_Test(void)
{
    uint8_t write_data[256];
    uint8_t read_data[256];
    uint16_t i;
    uint32_t start_time, end_time;

    printf("FRAM Test Start...\r\n");

    // Test single byte write/read
    printf("Testing single byte...\r\n");
    start_time = SysTick->CNT;
    FRAM_WriteByte(0x00, 0x55);
    end_time = SysTick->CNT;
    printf("Write: 0x55 to address 0x00 (Time: %lu cycles)\r\n", start_time - end_time);

    start_time = SysTick->CNT;
    uint8_t read_byte = FRAM_ReadByte(0x00);
    end_time = SysTick->CNT;
    printf("Read: 0x%02X from address 0x00 (Time: %lu cycles)\r\n", read_byte, start_time - end_time);

    // Test sequential write performance
    printf("Testing sequential write (256 bytes)...\r\n");
    for (i = 0; i < sizeof(write_data); i++)
    {
        write_data[i] = i & 0xFF;
    }

    start_time = SysTick->CNT;
    uint16_t written = FRAM_WriteBuffer(0x100, write_data, sizeof(write_data));
    end_time = SysTick->CNT;
    printf("Written %d bytes (Time: %lu cycles)\r\n", written, start_time - end_time);

    // Test sequential read performance
    printf("Testing sequential read (256 bytes)...\r\n");
    start_time = SysTick->CNT;
    uint16_t read_count = FRAM_ReadBuffer(0x100, read_data, sizeof(read_data));
    end_time = SysTick->CNT;
    printf("Read %d bytes (Time: %lu cycles)\r\n", read_count, start_time - end_time);

    // Verify data
    uint8_t errors = 0;
    for (i = 0; i < read_count; i++)
    {
        if (write_data[i] != read_data[i])
        {
            errors++;
            if (errors < 5)  // Show first 5 errors
            {
                printf("Data mismatch at %d: wrote 0x%02X, read 0x%02X\r\n",
                       i, write_data[i], read_data[i]);
            }
        }
    }

    if (errors == 0)
    {
        printf("FRAM test PASSED! No errors detected.\r\n");
    }
    else
    {
        printf("FRAM test FAILED! %d errors found.\r\n", errors);
    }

    // Endurance test demonstration
    printf("Starting endurance test (1000 rapid writes)...\r\n");
    uint32_t endurance_errors = 0;
    for (i = 0; i < 1000; i++)
    {
        FRAM_WriteByte(0x200, (uint8_t)i);
        if (FRAM_ReadByte(0x200) != (uint8_t)i)
        {
            endurance_errors++;
        }
    }
    printf("Endurance test complete. Errors: %lu/1000\r\n", endurance_errors);
}

typedef struct
{
    uint32_t serial_number;
    uint8_t device_name[16];
    float calibration_factor;
    uint32_t boot_count;
    uint8_t config_data[32];
} DeviceConfig_t;

/* Save configuration to FRAM */
uint8_t FRAM_SaveConfig(uint16_t base_addr, DeviceConfig_t* config)
{
    return FRAM_WriteBuffer(base_addr, (uint8_t*)config, sizeof(DeviceConfig_t)) == sizeof(DeviceConfig_t);
}

/* Load configuration from FRAM */
uint8_t FRAM_LoadConfig(uint16_t base_addr, DeviceConfig_t* config)
{
    return FRAM_ReadBuffer(base_addr, (uint8_t*)config, sizeof(DeviceConfig_t)) == sizeof(DeviceConfig_t);
}

#endif /* FM24_H_ */