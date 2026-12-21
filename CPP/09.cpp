#include <stdio.h>
#include <stdlib.h>

typedef struct Term {
    double c;
    int x,y,z;
    struct Term *next;
} Term;

void init(Term *h){
    h->next=h;
}
void add(Term *h,double c,int x,int y,int z){
    Term *p=h,*t;
    if(c==0) return;
    while(p->next!=h){
        t=p->next;
        if(t->x==x && t->y==y && t->z==z){
            t->c+=c;
            if(t->c==0){
                p->next=t->next;
                free(t);
            }
            return;
        }
        p=t;
    }
    t=(Term*)malloc(sizeof *t);
    if(!t) exit(1);
    t->c=c; t->x=x; t->y=y; t->z=z;
    t->next=h; p->next=t;
}
double power(double a,int n){
    double v=1;
    while(n){
        if(n%2) v*=a;
        n/=2;
        if(n) a*=a;
    }
    return v;
}
double eval(Term *h,double x,double y,double z){
    double total=0;
    Term *t;
    for(t=h->next;t!=h;t=t->next)
        total+=t->c*power(x,t->x)*power(y,t->y)*power(z,t->z);
    return total;
}
void readPoly(Term *h){
    int n,x,y,z;
    double c;
    int i;
    printf("Enter the no of terms in the polynomial:");
    fflush(stdout);
    if(scanf("%d",&n)!=1 || n<0) exit(1);
    for(i=0;i<n;i++){
        printf("\n\tEnter the %d term:\n\t\tCoef =",i+1);
        fflush(stdout);
        if(scanf("%lf",&c)!=1) exit(1);
        printf("\n\t\tEnter Pow(x) Pow(y) and Pow(z):");
        fflush(stdout);
        if(scanf("%d%d%d",&x,&y,&z)!=3 || x<0 || y<0 || z<0) exit(1);
        add(h,c,x,y,z);
    }
}
void accumulate(Term *sum,Term *h){
    Term *t;
    for(t=h->next;t!=h;t=t->next)
        add(sum,t->c,t->x,t->y,t->z);
}
void show(Term *h){
    Term *t;
    if(h->next==h) printf("0");
    for(t=h->next;t!=h;t=t->next){
        if(t!=h->next) printf(t->c<0?" - ":" + ");
        else if(t->c<0) printf("-");
        printf("%.15gx^%dy^%dz^%d",t->c<0?-t->c:t->c,t->x,t->y,t->z);
    }
    puts("");
}
void clearPoly(Term *h){
    while(h->next!=h){
        Term *t=h->next;
        h->next=t->next;
        free(t);
    }
}
int main(void){
    Term a,b,sum;
    double x,y,z;
    int c;
    init(&a); init(&b); init(&sum);
    for(;;){
        puts("~~~Menu~~~\n1.Represent and Evaluate a Polynomial P(x,y,z)");
        puts("2.Find the sum of two polynomials POLY1(x,y,z)");
        printf("3.Exit\nEnter your choice:");
        fflush(stdout);
        if(scanf("%d",&c)!=1 || c==3) break;
        if(c==1){
            puts("~~~~Polynomial evaluation P(x,y,z)~~~");
            readPoly(&a);
            puts("Representation of Polynomial for evaluation:");
            show(&a);
            printf("Enter the value of x,y and z: ");
            fflush(stdout);
            if(scanf("%lf%lf%lf",&x,&y,&z)!=3) return 1;
            printf("Result of polynomial evaluation is : %.15g\n",eval(&a,x,y,z));
        }else if(c==2){
            puts("Enter the POLY1(x,y,z):"); readPoly(&a);
            puts("Polynomial 1 is:"); show(&a);
            puts("Enter the POLY2(x,y,z):"); readPoly(&b);
            puts("Polynomial 2 is:"); show(&b);
            accumulate(&sum,&b); accumulate(&sum,&a);
            puts("Polynomial addition result:"); show(&sum);
        }else puts("Invalid choice");
        clearPoly(&a); clearPoly(&b); clearPoly(&sum);
    }
    return 0;
}
