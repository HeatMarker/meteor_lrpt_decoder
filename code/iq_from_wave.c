#include <stdio.h>
#include <stdint.h>
#include <string.h> 
#include <stdbool.h>   

#define HEADER_RIFF_LEN 12
#define HEADER_FMT_LEN 8
#define DEBUG true

uint32_t read_u32_le(const uint8_t *data){
    return ((uint32_t)data[0]) | ((uint32_t)data[1] << 8) | ((uint32_t)data[2] << 16) | ((uint32_t)data[3] << 24);
}

uint16_t read_u16_le(const uint8_t *data){
    return (uint16_t)data[0] | (uint16_t)data[1] << 8;
}

int main(void){
    FILE *wave_file = fopen("../data/aang23_m23_baseband_137100000Hz_10-38-27_09-08-2023.wav", "rb");
    if(wave_file == NULL){ perror("fopen"); return 1; }
    uint8_t buffer_file_wave[HEADER_RIFF_LEN] = {0};
    size_t n = fread(buffer_file_wave, 1, HEADER_RIFF_LEN, wave_file);

#if DEBUG 
    fprintf(stderr, "{RIFF}: \r\n");
    fprintf(stderr, "n = %zu \r\n", n);
    for(uint8_t cpt = 0; cpt <= HEADER_RIFF_LEN - 1; cpt++){
        fprintf(stderr, "value %d = 0x%02X \r\n", cpt + 1, buffer_file_wave[cpt]);
    }
#endif

    uint32_t file_size = read_u32_le(buffer_file_wave + 4);

    if( (memcmp(buffer_file_wave, "RIFF", 4) == 0) && (memcmp(buffer_file_wave + 8, "WAVE", 4) == 0) ){
        
        fprintf(stderr, "RIFF + len[%u] + WAVE \r\n", file_size);
    }
    else{
        fprintf(stderr, "not_a_wave_file \r\n");
        return 1;
    }

    ////////////////////////////////////////////////////
    
    uint32_t cursor = ftell(wave_file);
    n = fread(buffer_file_wave, 1, HEADER_FMT_LEN, wave_file);

#if DEBUG 
    fprintf(stderr, "\r\n");
    fprintf(stderr, "{fmt }: \r\n");
    fprintf(stderr, "n = %zu \r\n", n);
    for(uint8_t cpt = 0; cpt <= HEADER_FMT_LEN - 1; cpt++){
        fprintf(stderr, "value %d = 0x%02X \r\n", cpt + 1, buffer_file_wave[cpt]);
    }
#endif

    if((memcmp(buffer_file_wave, "fmt ", 4) == 0)){
        
        uint32_t bloc_size = read_u16_le(buffer_file_wave + 4);
        fprintf(stderr, "fmt + bloc_len[%d]\r\n", bloc_size);
    }











    fclose(wave_file);
    return 0;
}
