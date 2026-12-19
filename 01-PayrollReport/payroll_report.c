#include <stdio.h>
#include <string.h>

struct Employee{
	int id;
	char name[30];
	int hours;
	float rate;
	float totalPay;
};



int main() {
	
	struct Employee s[50];
	int i = 0;
	int ppl=0;
	float total = 0;
	int id_;
	char name_[30];
	int hours_;
	float rate_;
	
	FILE *f = fopen("timesheet.txt","r");
	if(f==NULL){
		printf("Does not exist\n");
		return 1;
	}
	else{
		printf("Does exist\n");
		while(i < 50 && fscanf(f,"%d %s %d %f",&id_,name_,&hours_,&rate_)==4){
			s[i].id = id_;
			strcpy(s[i].name,name_);
			s[i].hours = hours_;
			s[i].rate = rate_;
			s[i].totalPay = (hours_ > 40) ? ((hours_-40)*1.5*rate_ + 40*rate_) : (hours_*rate_);
			total += s[i].totalPay;
			i++; 
			ppl++;
		}
		fclose(f);
	}
	
	int j;
	
	FILE *ff = fopen("payroll_report.txt","w");
	if(ff==NULL){
		printf("File doesnot exist\n");
		
	}
	else{
		printf("Exist\n");
		fprintf(ff,"---TechCorp Payroll Report---\n\n");
		for(j=0;j<ppl;j++){
			fprintf(ff,"ID: %-3d | Name: %-10s | Pay: %10.2f TL\n",s[j].id,s[j].name,s[j].totalPay);
		}
		fprintf(ff,"-------------------------\n");
		fprintf(ff,"Total Company Payout: %.2f\n",total);
		fclose(ff);
	}
	
	
	
	return 0;
}
