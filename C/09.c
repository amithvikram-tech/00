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
    puts("Term count, then coefficient and x y z exponents per term");
    if(scanf("%d",&n)!=1 || n<0) exit(1);
    while(n--){
        if(scanf("%lf%d%d%d",&c,&x,&y,&z)!=4 || x<0 || y<0 || z<0)
            exit(1);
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
    for(t=h->next;t!=h;t=t->next)
        printf("%+.12g*x^%d*y^%d*z^%d ",t->c,t->x,t->y,t->z);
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
    Term p,a,b,sum;
    double x,y,z;
    init(&p); init(&a); init(&b); init(&sum);
    add(&p,6,2,2,1); add(&p,-4,0,1,5); add(&p,3,3,1,1);
    add(&p,2,1,5,1); add(&p,-2,1,1,3);
    printf("P = "); show(&p);
    puts("Enter x y z");
    if(scanf("%lf%lf%lf",&x,&y,&z)!=3) return 1;
    printf("P(x,y,z) = %.12g\n",eval(&p,x,y,z));
    puts("POLY1"); readPoly(&a);
    puts("POLY2"); readPoly(&b);
    accumulate(&sum,&a); accumulate(&sum,&b);
    printf("POLYSUM = "); show(&sum);
    clearPoly(&p); clearPoly(&a); clearPoly(&b); clearPoly(&sum);
    return 0;
}
