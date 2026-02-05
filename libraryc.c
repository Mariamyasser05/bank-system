#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <time.h>
#include "libraryh.h"
#include <windows.h>
#define red 12
#define green 10
#define blue 9
#define defaultw 7

int email_ver( char *email)
{
    int len = strlen(email);
    return len >= 4 && strcmp(email + len - 4, ".com") == 0;
}
void setcolor(int color)
{
    HANDLE new_color = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(new_color, color);
}
accounts account_array[100];
int day=-1,month=-1;

float sum[100] = {0};
int number_account;
char *months[] =
{
    "January", "February", "March", "April",
    "May", "June", "July", "August",
    "September", "October", "November", "December"
};



void delet_by_date()
{
    char datess[100];
    int month,year,i,j,deleted=0;

    printf("Enter the date (PLease use this format: YYYY-MM-DD) \n");
    fgets(datess,sizeof(datess),stdin);
    char*token=strtok(datess,"-");
    if(token==NULL)
    {
        setcolor(red);
        printf("Invalid date format! Please use YYYY-MM-DD\n");
        setcolor(defaultw);
        quit(2);
    }
    year=atoi(token);
    token=strtok(NULL,"-");
    if(token==NULL)
    {
        setcolor(red);
        printf("Invalid date format! Please use YYYY-MM-DD");
        setcolor(defaultw);
        quit(2);
    }
    month=atoi(token);
    for(i=0; i<number_account; i++)
    {
        if(account_array[i].opened_date.month==month&&account_array[i].opened_date.year==year&&account_array[i].balance==0)
        {
            setcolor(green);
            printf("Deletion completed.\n");
            setcolor(defaultw);
            ++deleted;
            for(j=i; j<number_account-1; j++)
            {
                account_array[j] = account_array[j+1];
            }
            --number_account;
            i--;
        }
    }
    if(deleted==0)
    {
        setcolor(red);
        printf("No accounts deleted\n");
        setcolor(defaultw);
    }
    FILE * f=fopen("accounts.txt","w");
    if(f==NULL)
    {
        printf("ERROR! File not found.");
        exit(1);
    }

    for (i = 0; i < number_account; i++)
    {
        fprintf(f, "%s,%s,%s,%.2f,%s,%d-%d,%s\n",
                account_array[i].account_number,account_array[i].name,account_array[i].email,account_array[i].balance,account_array[i].mobile,  account_array[i].opened_date.month,account_array[i].opened_date.year,account_array[i].status);
    }

    fclose(f);
    quit(2);

}

void delete_by_status()
{
    int i,j,deleted2=0;
    time_t current = time(NULL);
    struct tm*today= localtime(&current);
    for(i=0; i<number_account; i++)
    {
        if(account_array[i].balance==0&&strcmp(account_array[i].status,"inactive")==0)
        {
            struct tm opened;
            opened.tm_year= account_array[i].opened_date.year-1900;
            opened.tm_mon= account_array[i].opened_date.month-1;
            time_t opened_time = mktime(&opened);
            if(((difftime(current,opened_time))/60/60/24)>90)
            {
                deleted2++;
                setcolor(green);
                printf("Deletion completed. \n");
                setcolor(defaultw);
                for(j=i; j<number_account-1; j++)
                {
                    account_array[j] = account_array[j+1];

                }
                --number_account;
                i--;
            }
        }
    }
    if(deleted2==0)
    {
        setcolor(blue);
        printf("No accounts deleted\n");
        setcolor(defaultw);
    }
    FILE * f=fopen("accounts.txt","w");
    if(f==NULL)
    {
        setcolor(red);
        printf("ERROR! File not found");
        setcolor(defaultw);
        exit(1);
    }

    for (i = 0; i < number_account; i++)
    {
        fprintf(f, "%s,%s,%s,%.2f,%s,%d-%d,%s\n",
                account_array[i].account_number,account_array[i].name,account_array[i].email,account_array[i].balance,account_array[i].mobile,  account_array[i].opened_date.month,account_array[i].opened_date.year,account_array[i].status);
    }

    fclose(f);
    quit(2);

}



void delete_multiple ()
{
    float ans;
    number_account=load_accounts();
    while(1)
    {
        printf("Delete by? choose corresponding number.\n 1)Opened date\n 2)Status\n");
        char ans1[20];
        fgets(ans1,sizeof(ans1),stdin);
        if(strchr(ans1,'\n')==NULL)
        {
            int c;
            while((c=getchar())!='\n'&&c!=EOF);
        }
        ans1[strcspn(ans1,"\n")]='\0';
        if(strlen(ans1)==0)continue;
        ans=strtof(ans1,NULL);

        switch((int)ans)
        {
        case 1:
            delet_by_date();
            break;
        case 2:
            delete_by_status();
            break;
        default :
            setcolor(red);
            printf("please enter a valid number\n");
            setcolor(defaultw);
            continue;
        }
    }
}
void report()
{
    int valid=0;
    printf("Please enter account number.\n");
    char number[100];
    fgets(number,sizeof(number),stdin);
    if(strcspn(number,"\n")==NULL)
    {
        int c;
        while((c=getchar())!='\n'&&c!=EOF);
    }

    number[strcspn(number, "\n")]='\0';
    int n= load_accounts();
    int m;
    for(m=0; m<n; m++)
    {
        if(strcmp(account_array[m].account_number,number)==0)
        {
            valid=1;
            break;
        }
    }
    if(valid==0)
    {
        printf("account not found\n");
        quit(2);
    }
    char* filename=strcat(number,".txt");
    FILE * f = fopen(filename,"r");
    if(f==NULL)
    {
        printf("No history transactions for this account.\n");
        fclose(f);
        quit(2);
    }
    char array [100][100] ;
    int i=0,j;
    char line[100];
    while(fgets(line,sizeof(line),f))
    {
        strcpy(array[i],line);
        i++;
    }
    for(j=i-1; j>i-6&&j>=0; j--)
    {
        printf("%s",array[j]);
    }
    fclose(f);
    quit(2);



}


int compare(void*a, void*b)
{
    accounts* p1=a;
    accounts* p2 =b;
    return strcmp(p1->name,p2->name);
}

int compare_digit (void*a, void*b)
{
    accounts*p1=a;
    accounts*p2=b;
    return((p1->balance)-(p2->balance));
}

int compare_date(void*a,void*b)
{
    accounts* p1=a;
    accounts* p2 =b;
    if(p1->opened_date.year==p2->opened_date.year) return((p1->opened_date.month)-(p2->opened_date.month));
    else return (p1->opened_date.year-p2->opened_date.year);
}


void sortByName()
{
    int i;
    number_account=load_accounts();
    accounts copy[100];
    for(i=0; i<number_account; i++)
    {
        copy[i] = account_array[i];
    }
    qsort(copy,number_account,sizeof(accounts),compare);
    for(i=0; i<number_account; i++)
    {
        printf("Account number: %s\nName: %s\nEmail: %s\nBalance: %.2f\nMobile: %ld\nDate opened: %d-%d\nStatus: %s\n\n",copy[i].account_number,copy[i].name,
               copy[i].email,copy[i].balance,copy[i].mobile,copy[i].opened_date.month,copy[i].opened_date.year,copy[i].status);
    }
}

void sortByBalance()
{
    int i;
    number_account=load_accounts();
    accounts copy[100];
    for(i=0; i<number_account; i++)
    {
        copy[i] = account_array[i];
    }
    qsort(copy,number_account,sizeof(accounts),compare_digit);
    for(i=0; i<number_account; i++)
    {
        printf("Account number: %s\nName: %s\nEmail: %s\nBalance: %.2f\nMobile: %ld\nDate opened: %d-%d\nStatus: %s\n\n",copy[i].account_number,copy[i].name,
               copy[i].email,copy[i].balance,copy[i].mobile,copy[i].opened_date.month,copy[i].opened_date.year,copy[i].status);
    }

}

void sortByDate()
{
    int i;
    number_account=load_accounts();
    accounts copy[100];
    for(i=0; i<number_account; i++)
    {
        copy[i] = account_array[i];
    }
    qsort(copy,number_account,sizeof(accounts),compare_date);
    for(i=0; i<number_account; i++)
    {
        printf("Account number: %s\nName: %s\nEmail: %s\nBalance: %.2f\nMobile: %ld\nDate opened: %d-%d\nStatus: %s\n\n",copy[i].account_number,copy[i].name,
               copy[i].email,copy[i].balance,copy[i].mobile,copy[i].opened_date.month,copy[i].opened_date.year,copy[i].status);
    }
}

void sortByStatus()
{
    int i;
    number_account=load_accounts();
    for(i=0; i<number_account; i++)
    {
        if(strcmp(account_array[i].status,"active")==0)
        {
            printf("Account number: %s\nName: %s\nEmail: %s\nBalance: %.2f\nMobile: %ld\nDate opened: %d-%d\nStatus: %s\n\n",account_array[i].account_number,account_array[i].name,
                   account_array[i].email,account_array[i].balance,account_array[i].mobile,account_array[i].opened_date.month,account_array[i].opened_date.year,account_array[i].status);
        }
    }
    for(i=0; i<number_account; i++)
    {
        if(strcmp(account_array[i].status,"inactive")==0)
        {
            printf("Account number: %s\nName: %s\nEmail: %s\nBalance: %.2f\nMobile: %ld\nDate opened: %d-%d\nStatus: %s\n\n",account_array[i].account_number,account_array[i].name,
                   account_array[i].email,account_array[i].balance,account_array[i].mobile,account_array[i].opened_date.month,account_array[i].opened_date.year,account_array[i].status);
        }
    }



}
void print_sorted ()
{
    number_account= load(account_array);
    float choice;
    while(1)
    {
        printf("Sort by? choose corresponding number:\n");
        printf("1)Name\n");
        printf("2)Balance\n");
        printf("3)Date opened\n");
        printf("4)Status\n");
        char choice1[10];
        fgets(choice1,sizeof(choice1),stdin);
        if(strchr(choice1,'\n')==NULL)
        {
            int c ;
            while((c=getchar())!='\n'&&c!=EOF);
        }
        choice1[strcspn(choice1,"\n")]='\0';
        if(strlen(choice1)==0)continue;
        choice=strtof(choice1,NULL);
        accounts*sorted;
        int i;
        switch ((int)choice)
        {
        case 1:
            sortByName();
            quit(2);
            break;

        case 2:
            sortByBalance();
            quit(2);
            break;

        case 3:
            sortByDate();
            quit(2);
            break;

        case 4:
            sortByStatus();
            quit(2);
            break;

        default:
            setcolor(red);
            printf("Invalid choice\n");
            setcolor(defaultw);


        }
    }

}


void modify ()
{
    int index=search1(0);
    float choice;
    accounts modified_account;
    int j;
    modified_account=account_array[index];
    while(1)
    {
        printf("what would you like to modify? choose corresponding number.\n");
        printf("1)Name \n2)E-mail \n3)mobile \n ");
        char choice1[10];
        fgets(choice1,sizeof(choice1),stdin);
        if(strchr(choice1,'\n')==NULL)
        {
            int c ;
            while((c=getchar())!='\n'&&c!=EOF);
        }
        choice1[strcspn(choice1,"\n")]='\0';
        if(strlen(choice1)==0)continue;
        choice=strtof(choice1,NULL);
        switch((int)choice)
        {
        case 1:
            while(1){
            printf("Enter new name:\n");
            fgets(modified_account.name,sizeof(modified_account.name),stdin);
            modified_account.name[strcspn(modified_account.name,"\n")]='\0';
            if(strlen(modified_account.name)==0){
                    setcolor(red);
                printf("please enter valid name \n");
            setcolor(defaultw);
                continue;
            }
            break;
            }
            break;


        case 2:
            while(1)
            {
                printf("Enter new E-mail adress:\n");
                fgets(modified_account.email,sizeof(modified_account.email),stdin);
                modified_account.email[strcspn(modified_account.email,"\n")]='\0';
                if(strchr(modified_account.email,'@')==NULL ||email_ver(modified_account.email)==0)
                {
                    setcolor(red);
                    printf("ERROR! E-mail adress must contain @ symbol and end with (.com).\n");
                    setcolor(defaultw);
                    continue;
                }

                break;
            }
            break;
        case 3:

            while(1)
            {
                int j,valid1=1;
                printf("Enter new mobile number :\n");
                if(fgets(modified_account.mobile,sizeof(modified_account.mobile),stdin)==NULL)continue;
                if (strchr(modified_account.mobile, '\n') == NULL)
                {
                    char b ;
                    int c;
                    b=getchar();
                    if(b!='\n' && b!=EOF)
                    {
                        while ((c = getchar()) != '\n' && c != EOF);
                        setcolor(red);
                        printf("Invalid input! Please enter 11 digits. \n");
                        setcolor(defaultw);
                        continue;
                    }


                }

                modified_account.mobile[strcspn(modified_account.mobile, "\n")] = '\0';

                for(j=0; modified_account.mobile[j]!='\0'; j++)
                {
                    if (!isdigit(modified_account.mobile[j]))
                    {
                        setcolor(red);
                        printf("Invalid input! Please enter numeric digits.\n");
                        setcolor(defaultw);
                        valid1 =0;
                        break;
                    }
                }
                if(strlen(modified_account.mobile)!=11 ||valid1==0)
                {
                    setcolor(red);
                    printf("Ivalid input! Please enter exactly 11 digits.\n");
                    setcolor(defaultw);
                    continue;
                }

                break;


            }
        default :
            printf("invalid number\n");
            continue;
        }

        while (1)
        {
            printf("Save s or Discard d \n");
            char ans[10];
            fgets(ans,sizeof(ans),stdin);
            if(strchr(ans,'\n')==NULL)
            {
                int c;
                while((c=getchar())!='\n'&&c!=EOF);
            }



            ans[0]=tolower(ans[0]);

            if(ans[0]=='s')
            {
                save(modified_account,index);
                break;

            }
            else if(ans[0]=='d')
            {
                printf("the change is not saved\n");
                break;
            }
            else
            {
                setcolor(red);
                printf("Invalid input! Please press S to save and D to discard.\n");
                setcolor(defaultw);
            }
        }
        while(1)
        {
            printf("do you want to change somthing else for the same account (y/n) \n");
            char m[10];
            fgets(m,sizeof(m),stdin);
            if(strchr(m,'\n')==NULL)
            {
                int c;
                while((c=getchar())!='\n'&&c!=EOF);
            }
            m[0]=tolower(m[0]);
            if(m[0]=='y')
            {
                break;
            }
            else if(m[0]=='n')
            {
                quit(2);
            }

            else continue;

        }

    }
}


void transfer()
{
    char amount1[100];
    float amount;
    printf("Enter the sender's details: ");
    int i=search1(0);
    int x=check_status(i);
    printf("Enter the receiver's details:");
    int j=search1(0);
    int y=check_status(j);
    if(x==0||y==0)
    {
        setcolor(red);
        printf("ERROR! Transfer cannot be completed.Sender or receiver account is inactive.\n");
        setcolor(defaultw);
        quit(2);
    }
    else if (i==-1||j==-1)
    {
        setcolor(red);
        printf("ERROR! Sender or receiver account is not found.");
        setcolor(defaultw);
        quit(2);
    }
    else
    {
        printf("Transfer amount: \n");
        fgets(amount1,sizeof(amount1),stdin);
        float amount=strtof(amount1,NULL);

        if(amount<=0)
        {
            setcolor(red);
            printf("Invalid transfer amount.\n");
            setcolor(defaultw);
            quit(2);
        }
        else if(amount>account_array[i].balance)
        {
            setcolor(red);
            printf("ERROR! Insufficient funds in sender's balance.\n");
            printf("Available balance %.2f\n",account_array[i].balance);
            setcolor(defaultw);
            quit(2);
        }

        else
        {
            account_array[i].balance -= amount;
            save(account_array[i],i);
            char copy[50];
            strcpy(copy,account_array[i].account_number);
            copy[strcspn(copy, "\n")]='\0';
            char* filename=strcat(copy,".txt");
            FILE * f=fopen(filename,"r");
            if(f==NULL)
            {
                fclose(f);
                f=fopen(filename,"w");
                fprintf(f,"%.2f was transfered out.\n",amount);
                fclose(f);
            }
            else
            {
                fclose(f);
                f=fopen(filename,"a");
                fprintf(f,"%.2f was transfered out.\n",amount);
                fclose(f);
            }


            account_array[j].balance += amount;
            save(account_array[j],j);
            char copy1[100];
            strcpy(copy1,account_array[j].account_number);
            copy1[strcspn(copy1, "\n")]='\0';
            char* filename1=strcat(copy1,".txt");
            FILE * f1=fopen(filename1,"r");
            if(f1==NULL)
            {
                fclose(f1);
                f1=fopen(filename1,"w");
                fprintf(f1,"%.2f was transfered in.\n",amount);
                fclose(f1);
            }
            else
            {
                fclose(f1);
                f1=fopen(filename1,"a");
                fprintf(f1,"%.2f was transfered in.\n",amount);
                fclose(f1);
            }

            setcolor(green);
            printf("Transaction succesful. Amount transferred is %f. \n", amount);
            setcolor(defaultw);
            quit(2);
        }

    }
}

void deposit()
{
    int i=search1(0);
    float amount;

    int valid=check_status(i);
    if (valid==0)
    {
        setcolor(red);
        printf("ERROR! This account is not active.\n");
        setcolor(defaultw);
        quit(2);
    }

    printf("Amount to deposit:\n");
    char amount1[100];
    fgets(amount1,sizeof(amount1),stdin);
    amount=strtof(amount1,NULL);

    if(amount>10000)
    {
        setcolor(red);
        printf("ERROR! Deposit rejected. Maximum deposit per transaction is 10000\n");
        setcolor(defaultw);
        quit(2);
    }

    if (amount <= 0)
    {
        setcolor(red);
        printf("ERROR! Invalid deposit amount\n");
        setcolor(defaultw);
        quit(2);
    }

    account_array[i].balance += amount;
    setcolor(green);
    printf("Deposit succesful! Your new balance is %f\n", account_array[i].balance);
    setcolor(defaultw);

    save(account_array[i], i);
    char copy[100];
    strcpy(copy,account_array[i].account_number);
    copy[strcspn(copy, "\n")]='\0';
    char* filename=strcat(copy,".txt");
    FILE * f=fopen(filename,"r");
    if(f==NULL)
    {
        fclose(f);
        f=fopen(filename,"w");
        fprintf(f,"Amount deposited %.2f \n",amount);
        fclose(f);
    }
    else
    {
        fclose(f);
        f=fopen(filename,"a");
        fprintf(f,"Amount deposited %.2f\n",amount);
        fclose(f);
    }

    quit(2);
}


int daily_limit(float amount,int i,struct  tm *time)
{
    int j;
    if(day==time->tm_mday&&month==time->tm_mon)
    {
        if(sum[i]+amount>=50000.0 )
        {
            printf("Transaction declined\nDaily withdrawal limit of 50000 exceeded\n");
            return 0;
        }

        else
        {
            sum[i]+=amount;
            return 1;
        }
    }

    else
    {
        for(j=0; j<number_account; j++)
        {
            sum[j]=0;
        }
        if(sum[i]+amount>=50000.0 )
        {
            setcolor(red);
            printf("Transaction declined\nDaily withdrawal limit of 50000 exceeded\n");
            setcolor(defaultw);
            return 0;
        }
        sum[i]+=amount;
        day=time->tm_mday;
        month=time->tm_mon;
        return 1;

    }


}



float withdraw()
{
    int i =search1(0);
    float amount;
    int valid=check_status(i);
    if(valid==0)
    {
        setcolor(red);
        printf("ERROR! This account is not active.\n");
        setcolor(defaultw);
        quit(2);
    }
    printf("Withdrawal amount:\n");
    char amount1[100];
    fgets(amount1,sizeof(amount1),stdin);
    amount=strtof(amount1,NULL);

    while (1)
    {
        printf("Confirm withdrawal of %.2f? (Y/N) \n",amount);
        char m[10];
        fgets(m,sizeof(m),stdin);
        if(strchr(m,'\n')==NULL)
        {
            int c;
            while((c=getchar())!='\n'&&c!=EOF);
        }
        m[0]=tolower(m[0]);
        if(m[0]=='y')
        {
            if(amount>account_array[i].balance)
            {
                setcolor(red);
                printf("ERROR! Insufficient funds\n");
                printf("Current balance is %.2f\n",account_array[i].balance);
                setcolor(defaultw);
                quit(2);
            }
            struct tm* time=dates();
            int limit =daily_limit(amount,i,time);
            if(limit==1)
            {
                account_array[i].balance-=amount;
                setcolor(green);
                printf("Withdrawal successful\nYour new balance is %f\n",account_array[i].balance);
                setcolor(defaultw);
                save(account_array[i],i);
                char copy[100];
                strcpy(copy,account_array[i].account_number);
                copy[strcspn(copy, "\n")]='\0';
                char* filename=strcat(copy,".txt");
                FILE * f=fopen(filename,"r");
                if(f==NULL)
                {
                    fclose(f);
                    f=fopen(filename,"w");
                    fprintf(f,"%.2f was withdrawn\n",amount);
                    fclose(f);
                }
                else
                {
                    fclose(f);
                    f=fopen(filename,"a");
                    fprintf(f,"%.2f was withdrawn\n",amount);
                    fclose(f);
                }
                quit(2);

            }
            else if (limit==0)
            {
                quit(2);
            }


        }
        else if(m[0]=='n')
        {
            quit(2);
        }
        else
        {
            setcolor(red);
            printf("Invalid input.Please enter Y or N.\n");
            setcolor(defaultw);

        }
    }


}

int check_status(int i)
{
    if(strcmp(account_array[i].status,"active")==0)
    {
        return 1;
    }
    else return 0;
}



void change_status()
{
    int i= search1(0);
    if(strcmp(account_array[i].status,"active")==0)
    {
        strcpy(account_array[i].status,"inactive");
    }
    else   strcpy(account_array[i].status,"active");

    printf("New account status: %s\n",account_array[i].status);
    while(1)
    {
        setcolor(blue);
        printf("Save new status or revert to old status? (N/O)\n");
        setcolor(defaultw);
        char res[10];
        fgets(res,sizeof(res),stdin);
        if(strchr(res,'\n')==NULL)
        {
            int c ;
            while((c=getchar())!='\n' && c!=EOF);
        }
        res[0]=tolower(res[0]);


        if(res[0]=='n')
        {
            save(account_array[i],i);
            quit(2);
        }
        else if(res[0]=='o')
            quit(2);
        else
        {
            setcolor(red);
            printf("Invalid input. Please enter N to save or O to discard.\n");
            setcolor(defaultw);

        }
    }
}

void advanced_search()
{
    int i,flag=0;
    char key_word[50];
    printf("Search keyword:\n");
    fgets(key_word,sizeof(key_word),stdin);
    key_word[strcspn(key_word,"\n")]='\0';
        int f;
        for(f=0;key_word[f]!='\0';f++){
            key_word[f]=tolower(key_word[f]);
        }
char copy[100];
    number_account=load_accounts();
    for(i=0; i<number_account; i++){
strcpy(copy,account_array[i].name);
int k;
for(k=0;copy[k]!='\0';k++){
    copy[k]=tolower(copy[k]);
}
        if(strstr(copy,key_word)!=NULL)
        {
            flag=1;
            printf( "Account number :%s\n Name :%s\n E-mail:%s\n Balance:%.2f\n Mobile :%s\n Date opened:%s-%d\n Status: %s\n",
                    account_array[i].account_number,account_array[i].name,account_array[i].email,account_array[i].balance,account_array[i].mobile,months[account_array[i].opened_date.month-1],account_array[i].opened_date.year,account_array[i].status);
            printf("\n");
        }
    }



    if(flag==0)
    {
        setcolor(red);
        printf("ERROR! Account not found.\n");
        setcolor(defaultw);
    }
    quit(2);


}

void delete1()
{
    int j;
    int n=search1(2);

    if((int)account_array[n].balance!=0)
    {
        setcolor(red);
        printf("Deletion error!\nAccount balance must be zero.\n");
        printf("Current balance is %.2f\n", account_array[n].balance);
        setcolor(defaultw);
        quit(2);
    }
    else
    {
        while(1)
        {
            setcolor(blue);
            printf("Are you sure you want to delete this account?(y/n)\n");
            setcolor(defaultw);
            char m[10];
            fgets(m,sizeof(m),stdin);
            if(strchr(m,'\n')==NULL)
            {
                int c;
                while((c=getchar())!='\n'&&c!=EOF);
            }
            m[0]=tolower(m[0]);
            if(m[0]=='y')
            {
                FILE * f=fopen("accounts.txt","w");
                if(f==NULL)
                {
                    setcolor(red);
                    printf("ERROR! File not found.\n");
                    setcolor(defaultw);
                    exit(1);
                }
                //starting from the account index till the number accounts _1 and decrementing the number_accounts by 1 and save it to the file
                for(j=n; j<number_account-1; j++)
                {
                    account_array[j] = account_array[j+1];
                }
                --number_account;
                for(j=0; j<number_account; j++)
                {
                    fprintf(f, "%s,%s,%s,%.2f,%s,%d-%d,%s\n",
                            account_array[j].account_number,account_array[j].name,account_array[j].email,account_array[j].balance,account_array[j].mobile,  account_array[j].opened_date.month,account_array[j].opened_date.year,account_array[j].status);
                }
                fclose(f);
                setcolor(green);
                printf("Account deleted succesfully.\n");
                setcolor(defaultw);
                quit(2);
            }
            else if(m[0]=='n')
            {
                quit(2);
            }
            else
            {
                setcolor(red);
                printf("Invalid input. Please enter y or n. \n");
                setcolor(defaultw);
            }

        }
    }
}



int search1(int x)
{

    number_account=load_accounts();
    char acc[100];
    while(1)
    {
        printf("Account number: \n");
        fgets(acc,sizeof(acc),stdin);
        acc[strcspn(acc,"\n")]='\0';

        int i;
        for(i=0; i<number_account; i++)
        {
            if(strcmp(account_array[i].account_number,acc)==0)
            {
                if (x==1)
                {
                    printf( "Account number :%s\n Name :%s\n E-mail:%s\n Balance:%.2f\n Mobile :%s\n Date opened:%s-%d\n Status: %s\n",
                            account_array[i].account_number,account_array[i].name,account_array[i].email,account_array[i].balance,account_array[i].mobile,months[account_array[i].opened_date.month-1],account_array[i].opened_date.year,account_array[i].status);
                }


                return i;
            }

        }
        setcolor(red);

        printf("ERROR! Account not found.\n");
        setcolor(defaultw);
        quit(2);
        return -1;
    }
}

void quit(int i)
{

    while(1)
    {

        if(i==1) menu(1);
        else if (i==2)
        {
            setcolor(blue);
            printf("Press m to return to menu or e to exit.\n");
            setcolor(defaultw);
            char y[10];
            fgets(y,sizeof(y),stdin);
            if(strchr(y,'\n')==NULL)
            {
                int c;
                while((c=getchar())!='\n'&&c!=EOF);
            }
            y[strcspn(y,"\n")]='\0';
            if(strlen(y)==0)
                continue;

            y[0]=tolower(y[0]);
            if(y[0]=='m')
            {
                menu(2);
                break;
            }
            else if (y[0]=='e')
            {
                setcolor(blue);

                printf("Quiting...");
                setcolor(defaultw);
                exit(1);
            }

            else
            {
                setcolor(red);
                printf("Invalid input.please enter m or e.\n");
                setcolor(defaultw);

            }
        }

    }
}

struct tm * dates()
{
    time_t t;
    time(&t);
    struct tm * day_date;
    day_date=localtime(&t);
    day_date->tm_mon+=1;
    day_date->tm_year+=1900;

    return day_date;
}

void save(accounts account, int n)
{
    int i;
    account_array[n]=account;
    if(n>=100)
    {
        setcolor(red);
        printf("ERROR! Maximum accounts limit reached. Cannot save more accounts.\n");
        setcolor(defaultw);
        quit(2);
    }
    FILE * f=fopen("accounts.txt","w");
    if(f==NULL)
    {
        setcolor(red);
        printf("ERROR! File not found.\n");
        setcolor(defaultw);
        exit(1);
    }

    for (i = 0; i < number_account; i++)
    {
        fprintf(f, "%s,%s,%s,%.2f,%s,%d-%d,%s\n",
                account_array[i].account_number,account_array[i].name,account_array[i].email,account_array[i].balance,account_array[i].mobile,  account_array[i].opened_date.month,account_array[i].opened_date.year,account_array[i].status);
    }

    fclose(f);
    setcolor(green);
    printf("Account saved succesfully.\n ");
    setcolor(defaultw);
}

int load_accounts()
{
    char line[500];


    FILE * f=fopen("accounts.txt","r");
    if(f==NULL)
    {
        setcolor(red);
        printf("ERROR! File not found.");
        setcolor(defaultw);
        fclose(f);
        exit(1);
    }
    int i=0;
    while(fgets(line,500,f))
    {
        if(i>=100)
            break;

        char* token=strtok(line,"-,\n");
        if(token==NULL)
        {
            continue;
        }
        strcpy(account_array[i].account_number,token);


        token=strtok(NULL,"-,\n");
        if(token==NULL)
        {
            continue;
        }
        if(strlen(token)+1>100)
        {
            printf("ERROR! A name in this file exceeds the maximum allowed length.\n");
            fclose(f);
            exit(1);
        }
        strcpy(account_array[i].name,token);


        token=strtok(NULL,"-,\n");
        if(token==NULL)
        {
            continue;
        }
        strcpy(account_array[i].email,token);

        token=strtok(NULL,"-,\n");
        if(token==NULL)
        {
            continue;
        }
        account_array[i].balance=atof(token);

        token=strtok(NULL,"-,\n");
        if(token==NULL)
        {
            continue;
        }
        strcpy(account_array[i].mobile,token);

        token=strtok(NULL,"-,\n");
        if(token==NULL)
        {
            continue;
        }
        account_array[i].opened_date.month=atoi(token);

        token=strtok(NULL,"-,\n");
        if(token==NULL)
        {
            continue;
        }
        account_array[i].opened_date.year=atoi(token);

        token=strtok(NULL,"-,\n");
        if(token==NULL)
        {
            continue;
        }
        if(token[0]==' ')token++;
        strcpy(account_array[i].status,token);
        i++;
    }

    fclose(f);

    return i;
}


void add1(void)
{
    int j,flag=0;
    accounts new_account;
    // loading the accounts
    number_account=load_accounts();
    // account number
    while(1)
    {
        flag=0;
// checking if account number is 10 digits and if its unique
        while(1)
        {
            int j,valid1=1;
            printf("Please enter the account number:\n");
            if(fgets(new_account.account_number,sizeof(new_account.account_number),stdin)==NULL)continue;
            if (strchr(new_account.account_number, '\n') == NULL)
            {
                int c;
                char b;
                b=getchar();
                if(b!='\n' && b!=EOF)
                {
                    while ((c = getchar()) != '\n' && c != EOF);
                    setcolor(red);
                    printf("Invalid account number. Please enter 10 digits \n");
                    setcolor(defaultw);
                    continue;
                }


            }

            new_account.account_number[strcspn(new_account.account_number, "\n")] = '\0';

            for(j=0; new_account.account_number[j]!='\0'; j++)
            {
                if (!isdigit(new_account.account_number[j]))
                {
                    setcolor(red);
                    printf("Invalid number, please enter digit numbers!\n");
                    setcolor(defaultw);
                    valid1 =0;
                    break;
                }
            }
            if(strlen(new_account.account_number)!=10)
            {
                setcolor(red);
                printf("Invalid number, please enter 10 digits!\n");
                setcolor(defaultw);
                continue;
            }
            if(valid1==0)
            {
                continue;
            }

            break;


        }

        for(j = 0; j < number_account; j++)
        {
            if(strcmp(new_account.account_number, account_array[j].account_number) == 0)
            {
                setcolor(blue);
                printf("ERROR! An account with this number already exists.\n");
                setcolor(defaultw);
                char res_str[10];

                while(1)
                {
                    printf("Continue with a new number or Go back to menu?(c/m)\n");
                    if(fgets(res_str, sizeof(res_str), stdin) == NULL) continue;
                    res_str[strcspn(res_str, "\n")] = '\0';
                    char res = tolower(res_str[0]);
                    if(res == 'm') menu(2);
                    else if(res=='c')
                    {
                        flag = 1;
                        break;
                    }

                }
            }
            if(flag == 1) break;

        }

        if (flag==0) break;
    }

    //account name is not null
    while(1)
    {
        printf("PLease enter the account name:\n");
        if(fgets(new_account.name,sizeof(new_account.name),stdin)==NULL)
        {
            continue;
        }
        if(strchr(new_account.name,'\n')==NULL)
        {
            int c;
            while(c=getchar()!='\n'&&c!=EOF);
            setcolor(red);
            printf("Name too long!\n");
            setcolor(defaultw);
            continue;

        }
        new_account.name[strcspn(new_account.name,"\n")]='\0';
        if(strlen(new_account.name)==0)
        {
            setcolor(red);
            printf("ERROR! Name cannot be empty.\n");
            setcolor(defaultw);
            continue;
        }
        break;

    }
    //checking the email and the @
    while(1)
    {
        printf("Please enter E-mail adress:\n");
        if(fgets(new_account.email,sizeof(new_account.email),stdin)==NULL)
        {
            continue;
        }
        if(strchr(new_account.email,'\n')==NULL)
        {
            int c;
            while(c=getchar()!='\n'&&c!=EOF);
            setcolor(red);
            printf("Email too long!\n");
            setcolor(defaultw);
        }

        new_account.email[strcspn(new_account.email,"\n")]='\0';
        if(strlen(new_account.email)==0)
        {
            setcolor(red);
            printf("ERROR! E-mail cannot be empty\n");
            setcolor(defaultw);
            continue;
        }
        if(strchr(new_account.email,'@')==NULL ||email_ver(new_account.email)==0 )
        {
            setcolor(red);
            printf("Invalid E-mail format! E-mail must contain @ symbol and end with (.com). \n") ;
            setcolor(defaultw);
            continue;

        }
        break;

    }
    // check if the mobile is 11 digit
    while(1)
    {
        int j,valid1=1;
        printf("Please enter mobile number (11 digits):\n");
        if(fgets(new_account.mobile,sizeof(new_account.mobile),stdin)==NULL)continue;
        if (strchr(new_account.mobile, '\n') == NULL)
        {
            char b ;
            int c;
            b=getchar();
            if(b!='\n' && b!=EOF)
            {
                while ((c = getchar()) != '\n' && c != EOF);
                setcolor(red);
                printf("Invalid input! Mobile number must contain 11 digits. \n");
                setcolor(defaultw);
                continue;
            }


        }

        new_account.mobile[strcspn(new_account.mobile, "\n")] = '\0';

        for(j=0; new_account.mobile[j]!='\0'; j++)
        {
            if (!isdigit(new_account.mobile[j]))
            {
                setcolor(red);
                printf("Invalid input! Please enter numeric digits only.\n");
                setcolor(defaultw);
                valid1 =0;
                break;
            }
        }
        if(strlen(new_account.mobile)!=11)
        {
            setcolor(red);
            printf("Invalid input! Please enter exactly 11 digits\n");
            setcolor(defaultw);
            continue;
        }
        if(valid1==0)continue;

        break;


    }
    // check for deposit if not digit and make it float
    while(1)
    {
        char line [100];
        int valid2=1;
        char*end;
        printf("Initial deposit amount:\n");
        fgets(line,sizeof(line),stdin);
        line[strcspn(line,"\n")]='\0';
        for(j=0; line[j]!='\0'; j++)
        {
            if (!isdigit(line[j])&& line[j]!='.')
            {
                setcolor(red);
                printf("Invalid input! please enter a valid numeric value\n");
                setcolor(defaultw);
                valid2 =0;
                break;
            }
        }

        if(valid2==0)
        {
            continue;
        }
        new_account.balance=strtof(line,&end);
        if((int)new_account.balance==0){
                setcolor(red);
            printf("enter a valid deposit \n");
        setcolor(defaultw);
        continue;
        }



        if(new_account.balance!=0)
            break;
    }

    // date
    struct tm *day_date=dates();
    new_account.opened_date.month=day_date->tm_mon;
    new_account.opened_date.year=day_date->tm_year;
    //always active
    strcpy(new_account.status," active");
    //saving the new account
    while(1)
    {

        setcolor(blue);
        printf("Would you like to save this account?(y/n)\n ");
        setcolor(defaultw);
        char res1[10];
        fgets(res1,sizeof(res1),stdin);
        if(strchr(res1,'\n')==NULL)
        {
            int c;
            while((c=getchar())!='\n'&&c!=EOF);
        }
        res1[strcspn(res1,"\n")]='\0';
        if(strlen(res1)==0)continue;
        res1[0]=tolower(res1[0]);
        if(res1[0]=='y')
        {
            int n=number_account;
            number_account++;
            save(new_account,n);
            quit(2);
        }
        else if(res1[0]=='n')
        {
            quit(2);
        }

        else
        {
            setcolor(red);
            printf("Invalid input.please enter y or n\n");
            setcolor(defaultw);
        }

    }



}

void menu (int x)
{
    int i;
    char number[10];
    while (1)
    {
        switch(x)
        {
        case 1 :
            while (1)
            {
                printf("Pease select an option:\n");
                printf("l-Login to your account\n");
                printf("q-Quit application\n");
                char res[10];
                if(fgets(res,sizeof(res),stdin)==NULL)continue;
                if(strchr(res,'\n')==NULL)
                {
                    int c;
                    while((c=getchar())!='\n'&&c != EOF);
                }
                res[strcspn(res,"\n")]='\0';
                if(strlen(res)==0)continue;
                res[0]=tolower(res[0]);
                if(res[0]=='q')
                {
                    setcolor(blue);
                    printf("Quiting....\n");
                    setcolor(defaultw);
                    exit(1);
                }
                else if(res[0]=='l')
                {
                    login();
                    break;

                }
                else
                {
                    setcolor(red);
                    printf("ERROR! Please enter a valid letter.\n");
                    setcolor(defaultw);

                }
            }
        case 2:
            while(1)
            {
                printf("Please select service by entering the corresponding number:\n");
                printf("1)Add\n");
                printf("2)Delete\n");
                printf("3)Modify\n");
                printf("4)Search\n");
                printf("5)Advanced search\n");
                printf("6)Change status\n");
                printf("7)Withdraw\n");
                printf("8)Deposit\n");
                printf("9)Transfer\n");
                printf("10)Report\n");
                printf("11)Print\n");
                printf("12)Quit\n");
                printf("13)Delete multiple\n");
                if (fgets(number,sizeof(number),stdin)==NULL)continue;
                if(strchr(number,'\n')==NULL)
                {
                    int c;
                    while( c=getchar()!='\n'&& c!=EOF);
                }
                number[strcspn(number,"\n")]='\0';
                if(strlen(number)==0)
                {
                    setcolor(red);
                    printf("please enter a valid number\n");
                    setcolor(defaultw);
                    continue;
                }
                int number1=strtof(number,NULL);
                if(number1>=14)
                {
                    setcolor(red);
                    printf("please enter a valid number\n");
                    setcolor(defaultw);
                }

                switch((int)number1)
                {
                case 1:
                    add1();
                    break;
                case 2:
                    delete1();
                    break;
                case 3:
                    modify();
                    break;
                case 4:
                    i= search1(1);
                    quit(2);
                    break;
                case 5:
                    advanced_search();
                    break;
                case 6 :
                    change_status();
                    break;
                case 7:
                    withdraw();
                    break;
                case 8:
                    deposit();
                    break;
                case 9:
                    transfer();
                    break;
                case 10:
                    report();

                    break;
                case 11:
                    print_sorted();
                    break;
                case 12:
                    quit(2);
                    break;
                case 13:
                    delete_multiple();
                    break;
                }



            }


        }
    }



}

int load( users users_array[])
{
    int i=0;
    char line[100];
    FILE* f=fopen("users.txt","r");
    if(f==NULL)
    {
        setcolor(red);
        printf("ERROR! File not found\n");
        setcolor(defaultw);
        exit(1) ;
    }
    while(fgets(line,sizeof(line),f))
    {

        char * token= strtok(line," ,\n");
        if(token==NULL)continue;
        strcpy(users_array[i].username,token);
        token=strtok(NULL," \n");
        if(token==NULL)continue;
        strcpy(users_array[i].pass,token);
        i++;
        if(i >= 50) break;

    }
    fclose(f);

    return i;

}



void login(void)
{
    setcolor(defaultw);
    int i;
    int flag=0;

    users users_struct[50];
    char username[100];
    char password[100];
    int number_of_users=load(users_struct);
    printf("Please enter your username\n");
    fgets(username,sizeof(username),stdin);
    username[strcspn(username,"\n")]='\0';
    printf("Please enter your password\n");
    fgets(password,sizeof(password),stdin);
    password[strcspn(password,"\n")]='\0';
    for(i=0; i<number_of_users; i++)
    {
        if(strcmp(username,users_struct[i].username)==0)
        {
            if(strcmp(password,users_struct[i].pass)==0)
            {
                setcolor(green);
                printf("Logged in successfully\n");
                setcolor(defaultw);
                flag=1;
                return;
            }

        }
    }
    if(flag==0)
    {
        setcolor(red);
        printf("Incorrect username or password\n");
        setcolor(defaultw);

    }
    quit(1);

}
