#include<stdio.h>
#include<stdlib.h>
void convert(char *infix,char *postfix){
    char s[20];
    char ch;
    int top=-1;
    int i=0,j=0;
    push(s,&top,'#');
    while(infix[i]!='\0'){
        ch=infix[i];
        while(stkprec(peek(s,top))>ipprec(ch)){
            postfix[j++]=pop(s,&top);
        }
        if(stkprec(peek(s,top))!=ipprec(ch)){
            push(s,&top,ch);
            i++;
        }else{
            pop(s,&top);
            i++;
        }
    }
    while(peek(s,&top)!='#')
    pop(s,&top);
}



int stkprec(char ch){
    switch(ch){
    case '+':
    case '-':return 2;
    case '*':
    case '/':return 4;
    case '^':
}
}
int main(){
    return 0;
}