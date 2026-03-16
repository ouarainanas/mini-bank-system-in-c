#include <stdio.h>
#include <string.h>
#include <ctype.h>
/*admin user: admin
  admin pass: 1234*/
struct customer{
    int id;
    char name[50];
    char pass[50];
    float balance;
};

struct worker{
    int id;
    char name[50];
    char pass[50];
};

struct customer customers[100];
struct worker workers[100];

int ccount=0;
int wcount=0;

void clear(){
    int c;
    while((c=getchar())!='\n' && c!=EOF);
}

int read_int(){
    int x;
    while(scanf("%d",&x)!=1){
        printf("enter number: ");
        clear();
    }
    clear();
    return x;
}

float read_float(){
    float x;
    while(scanf("%f",&x)!=1){
        printf("enter number: ");
        clear();
    }
    clear();
    return x;
}

void read_text(char s[]){
    fgets(s,50,stdin);
    s[strcspn(s,"\n")]=0;
}

int check_admin_pass(){
    char p[50];
    printf("admin password required: ");
    read_text(p);
    return strcmp(p,"1234")==0;
}

int find_customer_by_id(int id){
    int i;
    for(i=0;i<ccount;i++){
        if(customers[i].id==id) return i;
    }
    return -1;
}

int id_exists_customer(int id){
    return find_customer_by_id(id)!=-1;
}

int id_exists_worker(int id){
    int i;
    for(i=0;i<wcount;i++){
        if(workers[i].id==id) return 1;
    }
    return 0;
}

void add_customer(){
    struct customer c;
    int id;

    printf("id: ");
    id=read_int();

    if(id_exists_customer(id)){
        printf("id already used\n");
        return;
    }

    c.id=id;

    printf("name: ");
    read_text(c.name);

    printf("password: ");
    read_text(c.pass);

    printf("balance: ");
    c.balance=read_float();

    if(c.balance<0){
        printf("balance cannot be negative\n");
        return;
    }

    customers[ccount]=c;
    ccount++;

    printf("customer added\n");
}

void show_customers(){
    int i;

    if(ccount==0){
        printf("no customers\n");
        return;
    }

    for(i=0;i<ccount;i++){
        printf("id:%d name:%s balance:%.2f\n",
        customers[i].id,
        customers[i].name,
        customers[i].balance);
    }
}

void delete_customer(){
    int id,i,j;

    printf("customer id: ");
    id=read_int();

    for(i=0;i<ccount;i++){
        if(customers[i].id==id){
            for(j=i;j<ccount-1;j++){
                customers[j]=customers[j+1];
            }
            ccount--;
            printf("customer deleted\n");
            return;
        }
    }

    printf("not found\n");
}

void add_worker(){
    struct worker w;
    int id;

    printf("id: ");
    id=read_int();

    if(id_exists_worker(id)){
        printf("id already used\n");
        return;
    }

    w.id=id;

    printf("name: ");
    read_text(w.name);

    printf("password: ");
    read_text(w.pass);

    workers[wcount]=w;
    wcount++;

    printf("worker added\n");
}

void show_workers(){
    int i;

    if(wcount==0){
        printf("no workers\n");
        return;
    }

    for(i=0;i<wcount;i++){
        printf("id:%d name:%s\n",workers[i].id,workers[i].name);
    }
}

void delete_worker(){
    int id,i,j;

    printf("worker id: ");
    id=read_int();

    for(i=0;i<wcount;i++){
        if(workers[i].id==id){
            for(j=i;j<wcount-1;j++){
                workers[j]=workers[j+1];
            }
            wcount--;
            printf("worker deleted\n");
            return;
        }
    }

    printf("not found\n");
}

void transfer(){
    int from,to,a,b;
    float amount;

    printf("from id: ");
    from=read_int();

    printf("to id: ");
    to=read_int();

    if(from==to){
        printf("cannot transfer to same account\n");
        return;
    }

    printf("amount: ");
    amount=read_float();

    if(amount<=0){
        printf("amount must be positive\n");
        return;
    }

    a=find_customer_by_id(from);
    b=find_customer_by_id(to);

    if(a==-1 || b==-1){
        printf("account not found\n");
        return;
    }

    if(amount>10000){
        printf("transfers above 10000 require admin approval\n");
        if(!check_admin_pass()){
            printf("transfer denied\n");
            return;
        }
    }

    if(customers[a].balance<amount){
        printf("not enough money\n");
        return;
    }

    customers[a].balance-=amount;
    customers[b].balance+=amount;

    printf("transfer done\n");
}

void deposit(){
    int id,i;
    float amount;

    printf("customer id: ");
    id=read_int();

    i=find_customer_by_id(id);

    if(i==-1){
        printf("account not found\n");
        return;
    }

    printf("amount: ");
    amount=read_float();

    if(amount<=0){
        printf("amount must be positive\n");
        return;
    }

    customers[i].balance+=amount;
    printf("deposit done, new balance: %.2f\n",customers[i].balance);
}

void admin_menu(){
    int ch;

    while(1){

        printf("\n1 add customer\n");
        printf("2 show customers\n");
        printf("3 delete customer\n");
        printf("4 add worker\n");
        printf("5 show workers\n");
        printf("6 delete worker\n");
        printf("7 transfer\n");
        printf("8 deposit\n");
        printf("9 logout\n");

        printf("choice: ");
        ch=read_int();

        if(ch==1) add_customer();
        else if(ch==2) show_customers();
        else if(ch==3) delete_customer();
        else if(ch==4) add_worker();
        else if(ch==5) show_workers();
        else if(ch==6) delete_worker();
        else if(ch==7) transfer();
        else if(ch==8) deposit();
        else if(ch==9) break;
    }
}

void worker_menu(){
    int ch;

    while(1){

        printf("\n1 add customer\n");
        printf("2 show customers\n");
        printf("3 delete customer [admin only]\n");
        printf("4 add worker [admin only]\n");
        printf("5 show workers\n");
        printf("6 delete worker [admin only]\n");
        printf("7 transfer\n");
        printf("8 deposit\n");
        printf("9 logout\n");

        printf("choice: ");
        ch=read_int();

        if(ch==1) add_customer();
        else if(ch==2) show_customers();
        else if(ch==3){
            printf("this action is restricted to admins\n");
            if(check_admin_pass()) delete_customer();
            else printf("access denied\n");
        }
        else if(ch==4){
            printf("this action is restricted to admins\n");
            if(check_admin_pass()) add_worker();
            else printf("access denied\n");
        }
        else if(ch==5) show_workers();
        else if(ch==6){
            printf("this action is restricted to admins\n");
            if(check_admin_pass()) delete_worker();
            else printf("access denied\n");
        }
        else if(ch==7) transfer();
        else if(ch==8) deposit();
        else if(ch==9) break;
    }
}

void worker_login(){
    char name[50];
    char pass[50];
    int i;

    printf("name: ");
    read_text(name);

    printf("password: ");
    read_text(pass);

    for(i=0;i<wcount;i++){
        if(strcmp(name,workers[i].name)==0 &&
           strcmp(pass,workers[i].pass)==0){
            worker_menu();
            return;
        }
    }

    printf("login failed\n");
}

void customer_menu(int index){
    int ch;

    while(1){

        printf("\n1 check balance\n");
        printf("2 deposit\n");
        printf("3 transfer\n");
        printf("4 logout\n");

        printf("choice: ");
        ch=read_int();

        if(ch==1){
            printf("balance: %.2f\n",customers[index].balance);
        }
        else if(ch==2){
            float amount;
            printf("amount: ");
            amount=read_float();
            if(amount<=0){
                printf("amount must be positive\n");
            }else{
                customers[index].balance+=amount;
                printf("deposit done, new balance: %.2f\n",customers[index].balance);
            }
        }
        else if(ch==3){
            int to,b;
            float amount;

            printf("to id: ");
            to=read_int();

            if(to==customers[index].id){
                printf("cannot transfer to same account\n");
                continue;
            }

            printf("amount: ");
            amount=read_float();

            if(amount<=0){
                printf("amount must be positive\n");
                continue;
            }

            b=find_customer_by_id(to);

            if(b==-1){
                printf("account not found\n");
                continue;
            }

            if(amount>10000){
                printf("transfers above 10000 require admin approval\n");
                if(!check_admin_pass()){
                    printf("transfer denied\n");
                    continue;
                }
            }

            if(customers[index].balance<amount){
                printf("not enough money\n");
                continue;
            }

            customers[index].balance-=amount;
            customers[b].balance+=amount;

            printf("transfer done\n");
        }
        else if(ch==4){
            break;
        }
    }
}

void customer_login(){
    char name[50];
    char pass[50];
    int i;

    printf("name: ");
    read_text(name);

    printf("password: ");
    read_text(pass);

    for(i=0;i<ccount;i++){
        if(strcmp(name,customers[i].name)==0 &&
           strcmp(pass,customers[i].pass)==0){
            customer_menu(i);
            return;
        }
    }

    printf("login failed\n");
}

int main(){

    int type;
    char user[50];
    char pass[50];

    while(1){

        printf("\nmini bank system\n");
        printf("1 admin\n");
        printf("2 worker\n");
        printf("3 customer\n");
        printf("4 exit\n");

        printf("choice: ");
        type=read_int();

        if(type==1){

            printf("admin user: ");
            read_text(user);

            printf("admin pass: ");
            read_text(pass);

            if(strcmp(user,"admin")==0 && strcmp(pass,"1234")==0){
                admin_menu();
            }else{
                printf("wrong login\n");
            }

        }

        else if(type==2){
            worker_login();
        }

        else if(type==3){
            customer_login();
        }

        else if(type==4){
            break;
        }
    }

    return 0;
}

