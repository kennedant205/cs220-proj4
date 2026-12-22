#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <sys/mman.h>
#include <unistd.h>
#include <time.h>

#define ASIZE 68
#define BSIZE 0
#define CSIZE 0
#define NHW 8
#define NLAB 10
#define NPRJ 4
#define NTST 2
#define NUMGRADES NHW+NLAB+NPRJ+NTST+1
#define NUM10GRADES NHW+NLAB
#define MAXSECT 100

char * gets(char *str); // To avoid C library problems
void getGrades(int grds[NUMGRADES][MAXSECT],int n);
void getAvgs(int grds[NUMGRADES][MAXSECT],int n);
void getAvg(int grds[NUMGRADES][MAXSECT],int student);
char * getUserLine();
void printGrades(int grds[NUMGRADES][MAXSECT],int n,char *names[]);

int aGrades[NUMGRADES][MAXSECT];
//int bGrades[NUMGRADES][MAXSECT];
//int cGrades[NUMGRADES][MAXSECT];
char retBufferArea[1024+4096];
char *retBuffer;

char *colNames[NUMGRADES] = {
  "HW00","HW01","HW02","HW03","HW04","HW05","HW06", "HW07",
  "Lab01","Lab02","Lab03","Lab04","Lab05","Lab06","Lab07","Lab08", "Lab09", "Lab10",
  "Prj01","Prj02","Prj03","Prj04",
  "Tst01","Tst02", 
  "AVG" };
char *aNames[ASIZE]={
  "Alperovich_Max",
  "Attina_Ava",
  "Basile_Connor",
  "Brechner_Tyler",
  "Castiglione_Steven",
  "Chacko_Sanju",
  "Chan_Gaven",
  "Charniya_Kamish",
  "Chen_Bianna",
  "Chen_Bonnie",
  "Chen_Fei",
  "Chen_Jeff",
  "Chen_Justin",
  "Costa_Joseph",
  "Dildine_Brandon",
  "Dillon_Aidan",
  "Dong_Xin",
  "Dow_Jenna",
  "Fazilov_Imran",
  "Feliz_Jayden",
  "Fermaintt_Louis",
  "Florentino_Michael",
  "Flores_Emma",
  "Gibbs_Anthony",
  "Grassi_Jake",
  "Grinberg_Joseph",
  "Halsband_Samuel",
  "Harrell_Hayden",
  "Healy_Shawn",
  "Hunt_Zachary",
  "Jiang_Hang",
  "Juance_Reginald",
  "Kennedy_Anthony",
  "Kostyukov_Andrii",
  "Kyi_Ethan",
  "Liu_Mingyang",
  "Lu_Vincent",
  "Mahmud_Mahin",
  "Marasigan_Gabriel",
  "Mok_Logan",
  "OKeefe_Gavin",
  "Pang_Wesley",
  "Patel_Ved",
  "Payne_Silas",
  "Pellechia_Jason",
  "Polkovitz_Ian",
  "Portuese_Lucas",
  "Regueiferos_Logan",
  "Rullo_Michael",
  "Ryan_Sean",
  "Samlihan_Kate",
  "Suqui_Daniela",
  "Tang_Dylan",
  "Tolentino_Claire",
  "Tonekaboni_Artin",
  "Truong_Michael ",
  "Unnikrishnan_Athira",
  "Weisberg_Evan",
  "Wojtkielewicz_Dominik",
  "Wu_Elias" ,
  "Wu_Xinlin",
  "Zerbe_James",
  "Zhang_Jiarong",
  "Zhao_Jason",
  "Zheng_Jimmy",
  "Zheng_Xiang",
  "Zhu_Yang",
  "Zou_Jimmy"
};
//char *bNames[BSIZE];
//char *cNames[CSIZE];

FILE *txtFile;

int main(int argc, char ** argv) {
	char * secID;
	time_t t;

	long pagesize = sysconf(_SC_PAGESIZE);;
	setbuf(stdout,0);
	retBuffer=(char *)(((long)retBufferArea + pagesize-1) & ~(pagesize-1));
	if(mprotect(retBuffer, 1024, PROT_READ|PROT_EXEC|PROT_WRITE)) {
      printf("mprotect failed\n");
      return(1);
   }
   if (argc==1) srand((unsigned) time(&t));
   else {
   	unsigned int seed=atoi(argv[1]);
   	srand(seed);
	}
   
   getGrades(aGrades,ASIZE);
   //getGrades(bGrades,BSIZE);
   //getGrades(cGrades, CSIZE);
   getAvgs(aGrades,ASIZE);
   //getAvgs(bGrades,BSIZE);
   //getAvgs(cGrades,CSIZE);
   printf("Choose section A, B, or C: ");
   secID=getUserLine();
   printf("\n");
	if (secID[0]=='A') {
		printGrades(aGrades,ASIZE,aNames);
	}/* else
	if (secID[0]=='B') {
	printGrades(bGrades,BSIZE,bNames);
	}
	if (secID[0]=='C'){
	  printGrades(cGrades,CSIZE,cNames);
	  }*/
	else {
	  printf("Unable to determine which section you wanted.\n");
	}
	exit(0);
}

void getGrades(int grds[NUMGRADES][MAXSECT],int n) {
	int s,c;
	for(s=0; s<n; s++) {
		for(c=0;c<NHW;c++) 	grds[c][s] = 5+rand()%2;
		for(c=NHW; c<(NHW+NLAB); c++) grds[c][s] = 5+rand()%3;
		for(c=NHW+NLAB; c<(NHW+NLAB+NPRJ); c++) grds[c][s] = 53+rand()%7;
		for(c=(NHW+NLAB+NPRJ);c<(NHW+NLAB+NPRJ+NTST);c++) grds[c][s] = 54+rand()%8;
	}
}

void getAvgs(int grds[NUMGRADES][MAXSECT],int n) {
	for(int s=0; s<n; s++) {
		getAvg(grds,s);
	}
}

void getAvg(int grds[NUMGRADES][MAXSECT],int student) {
	int c;
	int sumHW,sumLab,sumProj,sumTest;
	int minProj;

	sumHW=sumLab=sumProj=sumTest=0;
	minProj=101;
	for(c=0;c<NHW;c++) 	sumHW+=grds[c][student];
	for(c=NHW; c<(NHW+NLAB); c++) sumLab+=grds[c][student];
	for(c=NHW+NLAB; c<(NHW+NLAB+NPRJ); c++) {
		sumProj+=grds[c][student];
		if (grds[c][student]<minProj) minProj=grds[c][student];
	}
	sumProj-=minProj; // Remove the lowest project grade
	for(c=(NHW+NLAB+NPRJ);c<(NHW+NLAB+NPRJ+NTST);c++) sumTest+=grds[c][student];
	float avg = 0.15 * (10.0 * (float)sumHW/NHW) +
				0.15 * (10.0 * (float)sumLab/NLAB) +
				0.20 * ((float)sumProj/(NPRJ-1)) +
				0.20 * ((float)sumTest/NTST);
	// So far, this is the average without participation and final exam
	avg=(100.0/70.0)*avg; // What is the average without participation and final
	grds[NUMGRADES-1][student] = avg; // Truncate the decimal
}


char * getUserLine() {
	char buffer[256];

	if (gets(buffer)) {
		memcpy(retBuffer,buffer,sizeof(buffer));
		return retBuffer;
	}
	return NULL;
}

void printGrades(int grds[NUMGRADES][MAXSECT],int n,char * names[]) {
	int s;
	printf(" %20s |","Student");
	for(int i=0;i<NUMGRADES-1;i++) printf("%5s|",colNames[i]);
	printf("| %3s |\n","AVG");
	printf("----------------------|");
	for(int i=0;i<NUMGRADES-1;i++) printf("-----|");
	printf("|-----|\n");
	for(s=0; s<n; s++) {
		printf(" %20s |",names[s]);
		for(int i=0;i<NUMGRADES-1;i++) printf(" %3d |",grds[i][s]);
		printf("| %3d |\n",grds[NUMGRADES-1][s]);
	}
	printf("----------------------|");
	for(int i=0;i<NUMGRADES-1;i++) printf("-----|");
	printf("|-----|\n");
}
