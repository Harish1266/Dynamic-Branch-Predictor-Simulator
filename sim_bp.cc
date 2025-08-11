#include <iostream>
#include <ostream>
#include <cstring>
#include <math.h>
#include "sim_bp.h"
#include <iomanip>

/*  argc holds the number of command line arguments
    argv[] holds the commands themselves

    Example:-
    sim bimodal 6 gcc_trace.txt
    argc = 4
    argv[0] = "sim"
    argv[1] = "bimodal"
    argv[2] = "6"
    ... and so on
*/

bp_params params;

uint32_t gbhr = 0x0;

void branch_pred(uint32_t pc, char p)
{
	uint32_t ind1 = 0, ind2 = 0, ind3 = 0;
	uint32_t i3 = 0, i4 = 0, i5 = 0, i6 = 0, i7 = 0, i8 = 0, chind = 0, m1 = 0, m = 0, m2 = 0, m3 = 0, m5 = 0, m6 = 0, m7 = 0;
	char bimpred, gshpred, hybpred;
	uint32_t sgbhr = 0x0;

	predn++;

	ind2 = (pc >> 2);

	if ((strcmp(params.bp_name, "bimodal") == 0))
	{
		m = (1 << params.M2) - 1;
		ind1 = ((ind2) & (m));

		if (bimodal == NULL)
			std::cout<<"It's Null 1"<<std::endl;

		if (bimodal[ind1] >= 2)
			bimpred = 't';
		else
			bimpred = 'n';

		if(bimpred != p)
		{
			mispred++;
		}

		if (p == 't' && (bimodal[ind1] < 3))
			bimodal[ind1] = bimodal[ind1] + 1;
		else if (p == 'n' && (bimodal[ind1] > 0))
			bimodal[ind1] = bimodal[ind1] - 1;

	}

	else if ((strcmp(params.bp_name, "gshare") == 0) && (params.N == 0))
	{
		m = (1 << params.M1) - 1;
                ind3 = ((ind2) & (m));

                if (bimodal == NULL)
                        std::cout<<"It's Null 1"<<std::endl;

                if (bimodal[ind3] >= 2)
                        bimpred = 't';
                else
                        bimpred = 'n';

                if(bimpred != p)
                {
                        mispred++;
                }

                if (p == 't' && (bimodal[ind3] < 3))
                        bimodal[ind3] = bimodal[ind3] + 1;
                else if (p == 'n' && (bimodal[ind3] > 0))
                        bimodal[ind3] = bimodal[ind3] - 1;

	}

	else if (strcmp(params.bp_name, "gshare") == 0)
	{
		m = (1 << params.M1) - 1;

		m2 = (1 << (params.M1 - params.N)) - 1;

		i3 = ((ind2) & (m));

		i5 = ((i3) & m2);

		i6 = (i3 ^ (gbhr << (params.M1 - params.N)));

		i7 = (i6 | i5);

		if (gshare[i7] >= 2)
                        gshpred = 't';
                else
                        gshpred = 'n';


                if (gshpred != p)
                        mispred++;

                if (p == 't' && (gshare[i7] < 3))
                        gshare[i7] = gshare[i7] + 1;
                else if (p == 'n' && (gshare[i7] > 0))
                        gshare[i7] = gshare[i7] - 1;


		if (p == 't') {
			if (gbhr == 0)
			{
				sgbhr = (1 << (params.N - 1));
                        	gbhr = (((gbhr >> 1) | sgbhr));
			}

			else
			{
				sgbhr = (1 << (params.N - 1));
				gbhr = (((gbhr >> 1) | sgbhr));
			}
		}
		else if (p == 'n') {
			gbhr = ((gbhr >> 1));
		}
	}

	else if (strcmp(params.bp_name, "hybrid") == 0)
	{
		m = (1 << params.K) - 1;
		chind = ((ind2) & (m));

		m5 = (1 << params.M1) - 1;

                m2 = (1 << (params.M1 - params.N)) - 1;

                i3 = ((ind2) & (m5));

                i5 = ((i3) & m2);

                i6 = (i3 ^ (gbhr << (params.M1 - params.N)));

                i7 = (i6 | i5);

                if (gshare[i7] >= 2)
                       	gshpred = 't';
                else
                       	gshpred = 'n';

		m6 = (1 << params.M2) - 1;
                ind1 = ((ind2) & (m6));

                if (bimodal[ind1] >= 2)
                        bimpred = 't';
                else
			bimpred = 'n';

		if (hybrid[chind] >= 2)
		{
			if (gshpred != p)
                                mispred++;

                        if (p == 't' && (gshare[i7] < 3))
                                gshare[i7] = gshare[i7] + 1;
                        else if (p == 'n' && (gshare[i7] > 0))
                                gshare[i7] = gshare[i7] - 1;
		}

		else
		{
			if(bimpred != p)
                        {
                                mispred++;
                        }

                        if (p == 't' && (bimodal[ind1] < 3))
                                bimodal[ind1] = bimodal[ind1] + 1;
                        else if (p == 'n' && (bimodal[ind1] > 0))
                                bimodal[ind1] = bimodal[ind1] - 1;
		}

		if (p == 't') {
                        sgbhr = (1 << (params.N - 1));
                        gbhr = (((gbhr >> 1) | sgbhr));
                }

                else if (p == 'n') {
                        gbhr = ((gbhr >> 1));
                }

		int gs = (gshpred == p);
		int bi = (bimpred == p);

		if (gs != bi) {
			if (gs) {
				if (hybrid[chind] < 3)
					hybrid[chind] = hybrid[chind] + 1;
			}

			else {
				if (hybrid[chind] > 0)
					hybrid[chind] = hybrid[chind] - 1;
			}
		}
	}
}

void print1 (int s1)
{
	std::cout<<"FINAL BIMODAL CONTENTS"<<std::endl;
	for (int i=0; i<s1; i++)
		std::cout<<i<<"		"<<bimodal[i]<<std::endl;
}

void print2(int s2)
{
	if (params.N > 0)
	{
		std::cout<<"FINAL GSHARE CONTENTS"<<std::endl;
		for(int i=0; i<s2; i++)
			std::cout<<i<<"		"<<gshare[i]<<std::endl;
	}
	else
	{
		std::cout<<"FINAL GSHARE CONTENTS"<<std::endl;
		for (int i=0; i<s2; i++)
			std::cout<<i<<"		"<<bimodal[i]<<std::endl;

	}
}

void print3(int s1, int s2, int s3)
{
	std::cout<<"FINAL CHOOSER CONTENTS"<<std::endl;
        for (int i=0; i<s3; i++)
                std::cout<<i<<"		"<<hybrid[i]<<std::endl;

	std::cout<<"FINAL GSHARE CONTENTS"<<std::endl;
        for(int j=0; j<s2; j++)
                std::cout<<j<<"		"<<gshare[j]<<std::endl;
	
	std::cout<<"FINAL BIMODAL CONTENTS"<<std::endl;
	for (int k=0; k<s1; k++)
		std::cout<<k<<"		"<<bimodal[k]<<std::endl;
}

void setgshare(int size2)
{
	gshare = new int[size2];
        for (int i = 0; i < size2; i++)
		gshare[i] = 2;
}

void setbimodal(int size1)
{
        bimodal = new int[size1];
        for (int i = 0; i < size1; i++)
		bimodal[i] = 2;
}

void sethybrid(int size3)
{
	hybrid = new int[size3];
        for (int i = 0; i < size3; i++)
		hybrid[i] = 1;
}

int main (int argc, char* argv[])
{
    FILE *FP;               // File handler
    char *trace_file;       // Variable that holds trace file name;
    char outcome;           // Variable holds branch outcome
    uint32_t addr; // Variable holds the address read from input file
    
    if (!(argc == 4 || argc == 5 || argc == 7))
    {
        printf("Error: Wrong number of inputs:%d\n", argc-1);
        exit(EXIT_FAILURE);
    }
    
    params.bp_name  = argv[1];
    
    // strtoul() converts char* to unsigned long. It is included in <stdlib.h>
    if(strcmp(params.bp_name, "bimodal") == 0)              // Bimodal
    {
        if(argc != 4)
        {
            printf("Error: %s wrong number of inputs:%d\n", params.bp_name, argc-1);
            exit(EXIT_FAILURE);
        }
        params.M2       = strtoul(argv[2], NULL, 10);
        trace_file      = argv[3];
        printf("COMMAND\n%s %s %lu %s\n", argv[0], params.bp_name, params.M2, trace_file);
    }
    else if(strcmp(params.bp_name, "gshare") == 0)          // Gshare
    {
        if(argc != 5)
        {
            printf("Error: %s wrong number of inputs:%d\n", params.bp_name, argc-1);
            exit(EXIT_FAILURE);
        }
        params.M1       = strtoul(argv[2], NULL, 10);
        params.N        = strtoul(argv[3], NULL, 10);
        trace_file      = argv[4];
        printf("COMMAND\n%s %s %lu %lu %s\n", argv[0], params.bp_name, params.M1, params.N, trace_file);

    }
    else if(strcmp(params.bp_name, "hybrid") == 0)          // Hybrid
    {
        if(argc != 7)
        {
            printf("Error: %s wrong number of inputs:%d\n", params.bp_name, argc-1);
            exit(EXIT_FAILURE);
        }
        params.K        = strtoul(argv[2], NULL, 10);
        params.M1       = strtoul(argv[3], NULL, 10);
        params.N        = strtoul(argv[4], NULL, 10);
        params.M2       = strtoul(argv[5], NULL, 10);
        trace_file      = argv[6];
        printf("COMMAND\n%s %s %lu %lu %lu %lu %s\n", argv[0], params.bp_name, params.K, params.M1, params.N, params.M2, trace_file);

    }
    else
    {
        printf("Error: Wrong branch predictor name:%s\n", params.bp_name);
        exit(EXIT_FAILURE);
    }
    
    // Open trace_file in read mode
    FP = fopen(trace_file, "r");
    if(FP == NULL)
    {
        // Throw error and exit if fopen() failed
        printf("Error: Unable to open file");
        exit(EXIT_FAILURE);
    }

    int size1 = pow(2.0,params.M2);
    int size2 = pow(2.0,params.M1);
    int size3 = pow(2.0,params.K);

    if (strcmp(params.bp_name, "bimodal") == 0)
    {
	    setbimodal(size1);
    }

    else if (strcmp(params.bp_name, "gshare") == 0)
    {
	    if (params.N > 0)
		    setgshare(size2);
	    else
		    setbimodal(size2);
    }

    else if (strcmp(params.bp_name, "hybrid") == 0)
    {
            setbimodal(size1);
	    setgshare(size2);
	    sethybrid(size3);
    }

    char str[2];    
    while(fscanf(FP, "%lx %s", &addr, str) != EOF)
    {
	branch_pred(addr, str[0]);
    }

    std::cout<<"OUTPUT"<<std::endl;
    std::cout<<" number of predictions:	"<<(int) predn<<std::endl;
    std::cout<<" number of mispredictions: "<<mispred<<std::endl;
    double mr = ((mispred/predn) * 100);
    std::cout<< std::fixed << std::setprecision(2) <<" misprediction rate:	"<<mr<<"%"<<std::endl;

    if (strcmp(params.bp_name, "bimodal") == 0)
    {
            print1(size1);
    }

    else if (strcmp(params.bp_name, "gshare") == 0)
    {
	    if (params.N > 0)
		    print2(size2);
	    else
		    print2(size2);
    }

    else if (strcmp(params.bp_name, "hybrid") == 0)
    {
            print3(size1, size2, size3);
    }

    deallocate();

    return 0;
}
