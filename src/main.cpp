// #include <main.h>
#include <ch32v20x.h>
#include <debug.h>
#include <fm24.h>
#include <my_sys.h>
#include <my_time.h>
#include <my_uarts.h>
#include <stdlib.h>

#include <io.hpp>

// SYSCLK_FREQ_96MHz_HSI !!!

uint32_t ti_A = 0;
uint32_t ti_B = 0;
uint32_t ti_C = 0;

uint8_t test_FF = 1;
uint8_t* p_test_FF = &test_FF;

bool mas_FF[8];
bool* p_mas_FF = mas_FF;
bool* bit = (bool*)&test_FF;

bool EN_write_diag = 0;  // temp

uint32_t my_id_4;

extern "C" void NMI_Handler(void) __attribute__((interrupt("WCH-Interrupt-fast")));
extern "C" void HardFault_Handler(void) __attribute__((interrupt("WCH-Interrupt-fast")));

struct Test_str_t
{
    // битовые поля
    bool bit_0 : 1;  // :1 => 1 бит   :4 => 4 бита(uint8_t)
    bool bit_1 : 1;
    bool bit_2 : 1;
    bool bit_3 : 1;
    bool bit_4 : 1;
    bool bit_5 : 1;
    bool bit_6 : 1;
    bool bit_7 : 1;
    uint8_t ff = 0xFF;    // 1
    uint8_t test = 0x00;  // 1
    uint32_t mls = 0x00;  // 4
} __attribute__((packed));


Test_str_t my_struct;

void var_test_1()
{
    my_struct.bit_0 = true;
    my_struct.bit_7 = true;
    my_struct.mls = millis();

    uint8_t* data = (uint8_t*)&my_struct;

    for (uint8_t i = 0; i < sizeof(Test_str_t); i++)
    {
        U1::UART_printNum(data[i]);
        U1::UART_print((char*)" ");
    }
    U1::UART_println((char*)"!");

    //  output:
    //  129  255 0 234 96 2 0 !
    //  ^^^^^^^^^^^^^^^^^^^^^
    //  bits FF  0 low.....hi(mls)
}

void var_test_2()
{
    static uint8_t cnt_LBL;

    if (cnt_LBL == 128) cnt_LBL = 0;
    if (cnt_LBL == 64) cnt_LBL = 128;
    if (cnt_LBL == 32) cnt_LBL = 64;
    if (cnt_LBL == 16) cnt_LBL = 32;
    if (cnt_LBL == 8) cnt_LBL = 16;
    if (cnt_LBL == 4) cnt_LBL = 8;
    if (cnt_LBL == 2) cnt_LBL = 4;
    if (cnt_LBL == 1) cnt_LBL = 2;
    if (cnt_LBL == 0) cnt_LBL = 1;

    U1::UART_write_byte(cnt_LBL);
    U1::UART_write_byte(192);
    U1::UART_write_byte(168);
    U1::UART_write_byte(0);
}

void var_test_3()
{
    
}

void Read_Print_FRAM_1024(uint16_t print_addr)
{
    uint8_t mBuff[1024];

    for (int i = 0; i < 1024; i++)
        mBuff[i] = 0;
    
    FRAM_ReadBuffer(print_addr, mBuff, 1024);

    for (int i = 0; i < 32; i++)
    {
        printf("%02X ", mBuff[i]);
    }
    printf("\r\n");

    for (int i = 32; i < 64; i++)
    {
        printf("%02X ", mBuff[i]);
    }
    printf("\r\n");

    for (int i = 64; i < 96; i++)
    {
        printf("%02X ", mBuff[i]);
    }
    printf("\r\n");

    for (int i = 96; i < 128; i++)
    {
        printf("%02X ", mBuff[i]);
    }
    printf("\r\n");

    //===================================//
    for (int i = 128; i < 160; i++)
    {
        printf("%02X ", mBuff[i]);
    }
    printf("\r\n");

    for (int i = 160; i < 192; i++)
    {
        printf("%02X ", mBuff[i]);
    }
    printf("\r\n");

    for (int i = 192; i < 224; i++)
    {
        printf("%02X ", mBuff[i]);
    }
    printf("\r\n");

    for (int i = 224; i < 256; i++)
    {
        printf("%02X ", mBuff[i]);
    }
    printf("\r\n");

    //===================================//
    for (int i = 256; i < 288; i++)
    {
        printf("%02X ", mBuff[i]);
    }
    printf("\r\n");

    for (int i = 288; i < 320; i++)
    {
        printf("%02X ", mBuff[i]);
    }
    printf("\r\n");

    for (int i = 320; i < 352; i++)
    {
        printf("%02X ", mBuff[i]);
    }
    printf("\r\n");

    for (int i = 352; i < 384; i++)
    {
        printf("%02X ", mBuff[i]);
    }
    printf("\r\n");

    //===================================//384-512
    for (int i = 384; i < 416; i++)
    {
        printf("%02X ", mBuff[i]);
    }
    printf("\r\n");

    for (int i = 416; i < 448; i++)
    {
        printf("%02X ", mBuff[i]);
    }
    printf("\r\n");

    for (int i = 448; i < 480; i++)
    {
        printf("%02X ", mBuff[i]);
    }
    printf("\r\n");

    for (int i = 480; i < 512; i++)
    {
        printf("%02X ", mBuff[i]);
    }
    printf("\r\n");

    //===================================//512-640
    for (int i = 512; i < 544; i++)
    {
        printf("%02X ", mBuff[i]);
    }
    printf("\r\n");

    for (int i = 544; i < 576; i++)
    {
        printf("%02X ", mBuff[i]);
    }
    printf("\r\n");

    for (int i = 576; i < 608; i++)
    {
        printf("%02X ", mBuff[i]);
    }
    printf("\r\n");

    for (int i = 608; i < 640; i++)
    {
        printf("%02X ", mBuff[i]);
    }
    printf("\r\n");

    //===================================//640-768
    for (int i = 640; i < 672; i++)
    {
        printf("%02X ", mBuff[i]);
    }
    printf("\r\n");

    for (int i = 672; i < 704; i++)
    {
        printf("%02X ", mBuff[i]);
    }
    printf("\r\n");

    for (int i = 704; i < 736; i++)
    {
        printf("%02X ", mBuff[i]);
    }
    printf("\r\n");

    for (int i = 736; i < 768; i++)
    {
        printf("%02X ", mBuff[i]);
    }
    printf("\r\n");

    //===================================//768-896
    for (int i = 768; i < 800; i++)
    {
        printf("%02X ", mBuff[i]);
    }
    printf("\r\n");

    for (int i = 800; i < 832; i++)
    {
        printf("%02X ", mBuff[i]);
    }
    printf("\r\n");

    for (int i = 832; i < 864; i++)
    {
        printf("%02X ", mBuff[i]);
    }
    printf("\r\n");

    for (int i = 864; i < 896; i++)
    {
        printf("%02X ", mBuff[i]);
    }
    printf("\r\n");

    //===================================//896-1024
    for (int i = 896; i < 928; i++)
    {
        printf("%02X ", mBuff[i]);
    }
    printf("\r\n");

    for (int i = 928; i < 960; i++)
    {
        printf("%02X ", mBuff[i]);
    }
    printf("\r\n");

    for (int i = 960; i < 992; i++)
    {
        printf("%02X ", mBuff[i]);
    }
    printf("\r\n");

    for (int i = 992; i < 1024; i++)
    {
        printf("%02X ", mBuff[i]);
    }
    printf("\r\n");

    printf("\r\n");
}

void fram_test_16_Endbegin()
{
    uint8_t WrMass[8];

    WrMass[0] = 1;
    WrMass[1] = 2;
    WrMass[2] = 3;
    WrMass[3] = 4;
    WrMass[4] = 5;
    WrMass[5] = 6;
    WrMass[6] = 7;
    WrMass[7] = 8;

    FRAM_WriteBuffer(0x7FA, WrMass, 8);
    //0x800 - конец (нету) (2048 bytes)
    //4096 = 0x1000
    //8192 = 0x2000 (CL64)
    //end 0x1FFF


    Read_Print_FRAM_1024(0x00);
    printf("\r\n");
    Read_Print_FRAM_1024(0x400);
}

void fram_test_64_Endbegin()
{
    uint8_t WrMass[8];

    WrMass[0] = 1;
    WrMass[1] = 2;
    WrMass[2] = 3;
    WrMass[3] = 4;
    WrMass[4] = 5;
    WrMass[5] = 6;
    WrMass[6] = 7;
    WrMass[7] = 8;

    FRAM_WriteBuffer(0x1FFA, WrMass, 8);
    // 8192 = 0x2000 (CL64)
    // end 0x1FFF

    Read_Print_FRAM_1024(0x00);
    printf("\r\n");
    Read_Print_FRAM_1024(0x1C00);
}

void fram_test_wr2()
{
    uint8_t fff;
    fff = FRAM_ReadByte(0x00);
    printf("00=%02X \r\n", fff);

    fff = FRAM_ReadByte(31);
    printf("31(1)=%02X \r\n", fff);

    fff = FRAM_ReadByte(63);
    printf("63(2)=%02X \r\n", fff);

    fff = FRAM_ReadByte(0x13F);
    printf("0x13F(A)=%02X \r\n", fff);

    fff = FRAM_ReadByte(0x13F);
    printf("0x13F(A)=%02X \r\n", fff);
}

void fram_test_format()
{
    uint8_t WrMass[1024];

    for (int i = 0 ; i < 1024 ; i++)
        WrMass[i] = 0;

    WrMass[31] = 1;
    WrMass[63] = 2;
    WrMass[95] = 3;
    WrMass[127] = 4;
    WrMass[159] = 5;
    WrMass[191] = 6;
    WrMass[223] = 7;
    WrMass[255] = 8;
    WrMass[287] = 9;
    WrMass[319] = 10;
    WrMass[351] = 11;
    WrMass[383] = 12;
    WrMass[415] = 13;
    WrMass[447] = 14;
    WrMass[479] = 15;
    WrMass[511] = 16;
    WrMass[543] = 17;
    WrMass[575] = 18;
    WrMass[607] = 19;
    WrMass[639] = 20;
    WrMass[671] = 21;
    WrMass[703] = 22;
    WrMass[735] = 23;
    WrMass[767] = 24;
    WrMass[799] = 25;
    WrMass[831] = 26;
    WrMass[863] = 27;
    WrMass[895] = 28;
    WrMass[927] = 29;
    WrMass[959] = 30;
    WrMass[991] = 31;
    WrMass[1023] = 32;

    FRAM_WriteBuffer(0x00, WrMass, 1024);
}

void fram_test_format2()
{
    uint8_t WrMass[1024];

    for (int i = 0; i < 1024; i++)
        WrMass[i] = 0;

    WrMass[31] = 33;
    WrMass[63] = 34;
    WrMass[95] = 35;
    WrMass[127] = 36;
    WrMass[159] = 37;
    WrMass[191] = 38;
    WrMass[223] = 39;
    WrMass[255] = 40;
    WrMass[287] = 41;
    WrMass[319] = 42;
    WrMass[351] = 43;
    WrMass[383] = 44;
    WrMass[415] = 45;
    WrMass[447] = 46;
    WrMass[479] = 47;
    WrMass[511] = 48;
    WrMass[543] = 49;
    WrMass[575] = 50;
    WrMass[607] = 51;
    WrMass[639] = 52;
    WrMass[671] = 53;
    WrMass[703] = 54;
    WrMass[735] = 55;
    WrMass[767] = 56;
    WrMass[799] = 57;
    WrMass[831] = 58;
    WrMass[863] = 59;
    WrMass[895] = 60;
    WrMass[927] = 61;
    WrMass[959] = 62;
    WrMass[991] = 63;
    WrMass[1023] = 64;

    FRAM_WriteBuffer(0x400, WrMass, 1024);
}

//== MAIN == == MAIN == == MAIN == == MAIN ==//
    void MAIN_WHILE()
{
    if (millis() - ti_A > 400)
    {
        ti_A = millis();
        IO::ToggleOutput(C_13);
    }

    if (millis() - ti_B > 2000)
    {
        ti_B = millis();

        //static uint8_t cn = 0x00;

        //uint8_t mdta = FRAM_ReadByte(cn++);

        //printf("Cn: %d ", cn);
        //printf("Data: 0x%X \r\n", mdta);


    }
}
//=========== END MAIN ======================//

int main(void)
{
    NVIC_PriorityGroupConfig(NVIC_PriorityGroup_1);
    // SystemCoreClockUpdate();
    my_clock_config_HSE_Q8_96M();
    Delay_Init();
    GPIO_Init();
    // TIM2_Init(); // stepper motor
    TIM3_Init();  // millis() micros()
    U1::UART_Init(115200);
    //SPI_FullDuplex_Init();

    //==================================================================

    WP_WRITE_EN;
    //WP_WRITE_DIS;
    GPIO_WriteBit(GPIOB, GPIO_Pin_4, Bit_SET);//+R
    //GPIO_WriteBit(GPIOB, GPIO_Pin_5, Bit_RESET);

    delay_ms(100);

    //Initialize I2C
    I2C_Init(100000);//100000 100 khz
    delay_ms(100);

    fram_test_64_Endbegin();

    while (1)
    {
        MAIN_WHILE();
        // blink();
    }
}

void NMI_Handler(void) {}

void HardFault_Handler(void)
{
    while (1)
    {
    }
}
