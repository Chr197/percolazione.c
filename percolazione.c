#include<stdio.h>
#include<stdlib.h>
#include<math.h>

int main(int argc, char*argv[]){

  int i, j, k, h, pr, l, n, M, isPerc, numchanges, Mmax, Mmin, dM, smax, sum2, cas;
  double nsamples, dp, pmin, pmax, seed;
  FILE *fdr;
  int *label, *cloustersize, *holes;
  char nomefile[20];
  FILE*f;

    if(argc!=6){
      fprintf(stderr,"\n\nI dati sulla linea di comando sono: \n1) %s,\n2) Lunghezza del lato,\n3) Numero di cicli,\n4) Minima probabilità,\n5) Massima probabilità,\n6) Incremento di probabilità.\n\n", argv[0]);
      exit(EXIT_FAILURE);
    }
    
    l=atoi(argv[1]);
    nsamples=atoi(argv[2]);
    pmin=atof(argv[3]); ;
    pmax=atof(argv[4]); 
    dp=atof(argv[5]);
    
    if(pmin<0 || pmax>1 || pmin>pmax || l<=5){
      fprintf(stderr,"\n\nLa probabilità minima deve essere maggiore di 0 e minore di quella massima. La probabilità massima deve essere maggiore della minima e minore di 1. L più grande.\n\n");
      exit(EXIT_FAILURE);
    };
  
  n=l*l;
  
  label=(int*)calloc(n,sizeof(int));
  cloustersize=(int*)calloc(n,sizeof(int));  
  if(label==NULL || cloustersize==NULL){
    fprintf(stderr,"\nErrore nella prenotazione dinamica di memoria.\n");
    exit(EXIT_FAILURE);
  }
  
  fdr=fopen("/dev/random","r");
  if(fdr==NULL){
    fprintf(stderr,"\nErrore nell'apertura di /dev/random.\n"); 
    exit(EXIT_FAILURE);
  }
  fread(&seed,sizeof(unsigned int),1,fdr);
  srand(seed);
  fclose(fdr);

  sprintf(nomefile, "percolazione_L_%d.dat", l);
  f=fopen(nomefile,"w");
  if(f==NULL){
    fprintf(stderr,"\nErrore nell'apertura del file.\n");
    exit(EXIT_FAILURE);
  }

  Mmin=(int)(n*pmin);
  Mmax=(int)(n*pmax);
  dM=(int)(n*dp);

  fprintf(f,"#N    Num_Buchi    isPerc  Smax    Sum2\n\n");
  
  for(M=Mmin;M<=Mmax;M+=dM){
    for(i=0;i<nsamples;i++){
      holes=(int*)calloc(M,sizeof(int));  
      if(holes==NULL){
	fprintf(stderr,"\nErrore nella prenotazione dinamica di memoria.\n");
	exit(EXIT_FAILURE);
      }
      for(k=0;k<M;k++){
	cas=rand()%n;
	do{
	  for(h=0;h<k;h++){
	    if(cas==holes[h]){
	      pr=1;
	      cas=rand()%n;
	      break;
	    }else{
	      pr=0;
	    }
	  }
	}while(pr!=0);
	holes[k]=cas;
      }
      
	for(j=0;j<n;j++){
	  label[j]=-1;
	  for(h=0;h<M;h++){
	    if(j==holes[h]){
	      label[j]=j;
	    }
	  }
	}

	do{
	  numchanges=0;
	  for(j=0;j<n;j++){
	    if(label[j]>=0){
	        if(((j+1)<n) && (label[j+1]>=0) && (label[j+1]!=label[j])){
		  numchanges++;
		  if(label[j+1]>label[j]){
		    label[j+1]=label[j];
		  }else{
		    label[j]=label[j+1];
		  }
		}
		if(((j+l)<n) && (label[j+l]>=0) && (label[j+l]!=label[j])){
		  numchanges++;
		  if(label[j+l]>label[j]){
		    label[j+l]=label[j];
		  }else{
		    label[j]=label[j+l];
		  }
		}
	    }
	  }
	}while(numchanges!=0);
		
	isPerc=0;
	
	for(i=(l*(l-1));i<n && !isPerc;i++){
	  if((label[i]<l) && (label[i]!=-1)){
	    isPerc=1;
	  }
	}

	for(i=0;i<n;i++){
	  cloustersize[i]=0;
	}

	for(i=0;i<n;i++){
	  if(label[i]>=0){
	    cloustersize[label[i]]++;
	  }
	}
	
	smax=0;
	sum2=0;

	for(i=0;i<n;i++){
	  if(cloustersize[i]>smax){
	    smax=cloustersize[i];
	  }
	  sum2+=cloustersize[i]*cloustersize[i];
	}

	fprintf(f,"%d     %d               %d      %d     %d\n",n,M,isPerc,smax,sum2);
	free(holes);
      }
    }

  free(label);
  free(cloustersize);
  fclose(f);
  
  return 0;
}
