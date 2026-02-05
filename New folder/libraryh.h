#ifndef LIBRARYH_H_INCLUDED
#define LIBRARYH_H_INCLUDED

typedef struct {
    int month;
    int year;

}date;

typedef struct {
    char account_number[11];
    char name[100];
    char email[100];
    char mobile[12];
    float balance;
    date opened_date;
    char status[20];
}accounts;

typedef struct {
    char username[100];
    char pass[100];

}users;
int email_ver(char*);
void sortByName();
void sortByBalance();
void sortByDate();
void sortByStatus(void);
int check_status(int);
int load( users users_array[]);
void login(void);
int load_accounts();
void add1(void);
void delete1(void);
void modify(void);
int search1(int);
void advanced_search(void);
void change_status(void);
float withdraw(void);
void deposit(void);
void transfer(void);
void report(void);
void print_sorted(void);
void quit(int);
struct tm * dates(void);
void save(accounts, int );
void menu(int);
void setcolor(int);
void delete_multiple();
void delete_by_status();
void delet_by_date();




#endif // LIBRARYH_H_INCLUDED
