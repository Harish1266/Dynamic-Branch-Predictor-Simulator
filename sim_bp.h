#ifndef SIM_BP_H
#define SIM_BP_H


typedef struct bp_params{
    unsigned long int K;
    unsigned long int M1;
    unsigned long int M2;
    unsigned long int N;
    char*             bp_name;
}bp_params;


int* bimodal;
int* hybrid;
int* gshare;


long double mispred = 0.00;
long double predn = 0.00;

void setgshare(int size2);

void setbimodal(int size1);

void sethybrid(int size3);

void branch_pred(uint32_t pc, char p);

void print1(int s1);

void print2(int s2);

void print3(int s1, int s2, int s3);

void deallocate()
{
	delete[] gshare;
	delete[] bimodal;
	delete[] hybrid;
}

// Put additional data structures here as per your requirement

#endif
