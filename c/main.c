#include "test/test.h"
#include "stdio.h"
// typedef struct sut{ //structure under test
//     void (*test_ptr)(int);
// } sut;

// void test_func(int print_int){
//     printf("%i", print_int);
// }

// sut test;

// void sut_const(){
//     test.test_ptr = &test_func;
    
// }

int main(int argc, char const *argv[])
{
    // sut_const();
    // test.test_ptr(3);
    float median[] = {6,12,48};
    int median_index = 0;
	float freq;
    for(int i = 0; i < 3; i++){
		freq = median[i];
		if(freq > median[(i + 1)%3] && freq < median[(i + 2)%3]){
			break;
		} else if (freq < median[(i + 1)%3] && freq > median[(i + 2)%3]){
			break;
		}
	}
    printf("%f\n", freq);
    return 0;
}
