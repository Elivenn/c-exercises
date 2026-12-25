#include <stdio.h>

struct CharStack{
	char items[500];
	int top;
};

void initStack(struct CharStack *s){
	s->top = -1;
}

void push(struct CharStack *s, char c){
	s->top++;
	s->items[s->top]=c;
}

int isEmpty(struct CharStack *s){
	if(s->top==-1){
		return 1;
	}else{
		return 0;
	}
}

char pop(struct CharStack *s){
	if(isEmpty(s)){
		return '\0';
	}else{
		char a = s->items[s->top];
		s->top--;
	    return a; 
	}
}

int main(){
	
	struct CharStack s;
	initStack(&s);
	
	FILE *f = fopen("code.txt","r");
	if(f==NULL){
		printf("DNE");
		return -1;
	}
	
	int error = 0;
	int ch;
	int line=1;
	while( (ch = fgetc(f)) !=EOF){
		if(ch=='\n'){
			line++;
		}
		else if(ch=='(' || ch=='[' || ch=='{'){
			push(&s,ch);
		}
		else if(ch==')' || ch==']' || ch=='}'){
			if(isEmpty(&s)){
				printf("Error: Unexpected closing bracket at line %d\n",line);
				error = 1;
				break;
			}else{
				char b = pop(&s);
				if((ch==')' && b!='(') ||
			         (ch==']' && b!='[') ||
					 (ch=='}' && b!='{')){
					     printf("Error: Mismatched bracket at line %d\n",line);
					     error = 1;
					     break;
					 }
			}
		}
	}
	if(!error){
	if(!isEmpty(&s)){
		printf( "Error: Missing closing bracket(s)\n");
	}else{
		printf("Syntax Analysis Passed: Code is perfectly balanced.");
	}
}
	fclose(f);
	return 0;
}
