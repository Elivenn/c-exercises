#include <stdio.h>

#define MAX 50

enum MaterialType{
	ASPHALT,
	CONCRETE,
	STEEL
}; 

union TestData{
	float aggregate_gradation;
	float compressive_strength;
	int tensile_strength;
};

struct MaterialSample{
	int id;
    char batchName[30];
    enum MaterialType type;
    union TestData data;
};

int main(){
	
	FILE *f = fopen("Material.txt","r");
	FILE *ff = fopen("asphalt_report.txt","w");
	if(f==NULL || ff==NULL){
		printf("DNE");
		return -1;
	}
	
	struct MaterialSample s[MAX];
	int i = 0;
	int TypeCode;
	
	while(fscanf(f,"%d %s %d",&s[i].id,s[i].batchName,&TypeCode)==3){
		s[i].type = (enum MaterialType)TypeCode;
		switch(s[i].type){
			case ASPHALT:
				fscanf(f,"%f",&s[i].data.aggregate_gradation);
				break;
			case CONCRETE:
				fscanf(f,"%f",&s[i].data.compressive_strength);
				break;
			case STEEL:
				fscanf(f,"%d",&s[i].data.tensile_strength);
				break;
		} 
		i++;
		if(i>=MAX){
			break;
		}
	}
	
	int j = 0;
	for(;j<i;j++){
		printf("ID: %d | Name: %-20s | ",s[j].id,s[j].batchName);
		switch(s[j].type){
			case ASPHALT:
				printf("Gradation: %.2f\n",s[j].data.aggregate_gradation);
				fprintf(ff,"%d %-20s Type:ASPHALT Gradation: %.2f\n",s[j].id,s[j].batchName,s[j].data.aggregate_gradation);
				break;
			case CONCRETE:
				printf("Compressive Strength: %.2f\n",s[j].data.compressive_strength);
				break;
			case STEEL:
				printf("Tensile Strength: %d\n",s[j].data.tensile_strength);
				break;
		}
		
	}
	fclose(f);
	fclose(ff);
	return 0;
}
