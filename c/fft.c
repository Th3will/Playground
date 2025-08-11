#include <stdio.h>
#include <math.h>
#include <stdint.h>
#include <string.h>
#include "test_fft.h"

#define SAMPLE_SIZE 512
#define SAMPLE_LOG 9

#ifndef _USE_MATH_DEFINES
#define _USE_MATH_DEFINES
#endif

static int COS_LUT[SAMPLE_SIZE];
static int SIN_LUT[SAMPLE_SIZE];

static int bitswap[SAMPLE_SIZE];
static int reordered[SAMPLE_SIZE];

typedef struct complex{
    float real, imaginary;
};

void calc_LUT()
{
    for (int i = 0; i < SAMPLE_SIZE; i++)
    {
        COS_LUT[i] = cos(-2 * M_PI * i / SAMPLE_SIZE);
        // precompute as negative
        SIN_LUT[i] = -sin(-2 * M_PI * i / SAMPLE_SIZE);
    }
}

int bit_reversal(int input, int log_points)
{
    int reversed = 0;
    for (int i = 0; i < log_points - 1; i++)
    {
        reversed |= (input & 0b1);
        reversed <<= 1;
        input >>= 1;
    }
    reversed |= input;
    return reversed;
}

void fft_setup()
{
    for (int i = 0; i < SAMPLE_SIZE; i++)
    {
        bitswap[i] = bit_reversal(i, 9);
    }
}

void butterfly()
{

}

void fft(int *input)
{
    for (int i = 0; i < SAMPLE_SIZE; i++)
    {
        reordered[i] = input[bitswap[i]];
    }
    for (int i = 0; i < SAMPLE_LOG; i++)
    {
        butterfly();
    }
}
#define SAMPLE_FIFO_SIZE 512
int main(int argc, char const *argv[])
{
    int64_t q[512];
    int n = 512;
    int decimation = 16;
    int log_decimation = 4;
    memset(q, 0, 512 * sizeof(int64_t));
    if(n * decimation > SAMPLE_FIFO_SIZE){
        //calc zero pad parameters
        int64_t floor = 0;
        // stream_grabber_wait_enough_samples(SAMPLE_FIFO_SIZE);

        for (int i = 0; i < SAMPLE_FIFO_SIZE; i++)
        {
            if ((i & (decimation-1)) == 0 || decimation == 1)
            {
                q[i >> log_decimation] = test_sample[i];
            }
            else
            {
                q[i >> log_decimation] += test_sample[i];
            }
            //log of SAMPLE_FIFO_SIZE = 12
            floor += q[i] >> 9;
        }
        //same as floor divided by number of effective samples: floor/(4096/decimation)
        for(int i = SAMPLE_FIFO_SIZE/decimation; i < SAMPLE_FIFO_SIZE; i++){
            q[i] = floor;
        }
        // memset(q+(SAMPLE_FIFO_SIZE >> log_decimation), floor, (512-(SAMPLE_FIFO_SIZE >> log_decimation)) * sizeof(int64_t));
    }
    return 0;
}
