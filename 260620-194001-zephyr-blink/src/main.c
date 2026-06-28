#define SIM_SCGC5      (*((volatile unsigned int*)0x40048038)) // Clock das portas
#define SIM_SCGC6      (*((volatile unsigned int*)0x4004803C)) // Clock do ADC0

#define PORTB_PCR0     (*((volatile unsigned int*)0x4004A000)) // PTB0 (Entrada ADC0_SE8)
#define PORTB_PCR19    (*((volatile unsigned int*)0x4004A04C)) // PTB19 (LED Verde)
#define PORTD_PCR1     (*((volatile unsigned int*)0x4004C004)) // PTD1 (LED Azul)

//Porta B (LED Verde)
#define GPIOB_PDOR     (*((volatile unsigned int*)0x400FF040))
#define GPIOB_PSOR     (*((volatile unsigned int*)0x400FF044))
#define GPIOB_PCOR     (*((volatile unsigned int*)0x400FF048))
#define GPIOB_PDDR     (*((volatile unsigned int*)0x400FF054))

//Porta D (LED Azul)
#define GPIOD_PDOR     (*((volatile unsigned int*)0x400FF0C0))
#define GPIOD_PSOR     (*((volatile unsigned int*)0x400FF0C4))
#define GPIOD_PCOR     (*((volatile unsigned int*)0x400FF0C8))
#define GPIOD_PDDR     (*((volatile unsigned int*)0x400FF0D4))

//Registradores do ADC0
#define ADC0_SC1A      (*((volatile unsigned int*)0x4003B000))
#define ADC0_CFG1      (*((volatile unsigned int*)0x4003B008)) 
#define ADC0_CFG2      (*((volatile unsigned int*)0x4003B00C)) 
#define ADC0_RA        (*((volatile unsigned int*)0x4003B010)) 
#define ADC0_SC2       (*((volatile unsigned int*)0x4003B020)) 
#define ADC0_SC3       (*((volatile unsigned int*)0x4003B024)) 

void ID_Init(void);
void ADC0_Init(void);
unsigned int ADC0_Read(unsigned char canal);

int main(void) {
    unsigned int valor_adc = 0;

    ID_Init();
    ADC0_Init();

    while (1) {
        valor_adc = ADC0_Read(8); 
        
        if (valor_adc >= 900) { 
            // Próximo de 3.3V -> Acende Azul, Apaga Verde
            GPIOD_PCOR = (1 << 1);
            GPIOB_PSOR = (1 << 19);
        } 
        else if (valor_adc <= 100) { 
            // Próximo de 0V -> Acende Verde, Apaga Azul
            GPIOB_PCOR = (1 << 19);
            GPIOD_PSOR = (1 << 1);
        } 
        else {
            // Excessão apaga os LEDs
            GPIOB_PSOR = (1 << 19);
            GPIOD_PSOR = (1 << 1);
        }
    }
    return 0;
}

void ID_Init(void) {
    // Habilita o clock B e D
    SIM_SCGC5 |= (1 << 10) | (1 << 12);

    // Configura os pinos dos LEDs
    PORTB_PCR19 = (1 << 8); // LED Verde
    PORTD_PCR1  = (1 << 8); // LED Azul

    // Configura a direção dos pinos como SAÍDA
    GPIOB_PDDR |= (1 << 19);
    GPIOD_PDDR |= (1 << 1);

    // Inicializa os LEDs desligados
    GPIOB_PSOR = (1 << 19);
    GPIOD_PSOR = (1 << 1);

    // Configura o pino PTB0 como entrada analógica
    PORTB_PCR0 &= ~((1 << 8) | (1 << 9) | (1 << 10)); 
}

void ADC0_Init(void) {
    // 1. Habilita o sinal de clock para o módulo ADC0
    SIM_SCGC6 |= (1 << 27);

    ADC0_CFG1 = 0x08; // Binário: 0000 1000

    ADC0_CFG2 &= ~(1 << 4);

    ADC0_SC2 &= ~(1 << 6);

    ADC0_SC3 = 0x00; 
}

unsigned int ADC0_Read(unsigned char canal) {
    // Inicia a conversão escrevendo o número do canal no registrador SC1A
    ADC0_SC1A = (canal & 0x1F); 

    // Aguarda o fim da conversão
    while (!(ADC0_SC1A & (1 << 7))) {}

    // Retorna o resultado lendo o registrador de dados RA
    return ADC0_RA;
}