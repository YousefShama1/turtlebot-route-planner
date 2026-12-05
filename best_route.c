#include <stdio.h>
#include<string.h>
#include<math.h>
#include<stdbool.h>
struct point
{
float x,y;
};
void swap(int *x,int *y)
{*x^=*y,*y^=*x,*x^=*y;}
/* float swap, kept separate from swap() above because that one XORs ints */
void swapf(float *x,float *y)
{float t=*x;*x=*y;*y=t;}

void sign(float x1,float x2,float y1,float y2,float *sn,float *cn)
{
  float s;
  s=(y2-y1)/(x2-x1);
  *sn=s/sqrt(pow(s,2)+1);
  *cn=1/sqrt(pow(s,2)+1);
  if(y2-y1>=0)
  {
    if(*sn<0)
      *sn=-1;
  }
  else
    if(*sn>0)
      *sn=-1 ;
  if(x2-x1>= 0)
  {
    if(x2 - x1 >= 0)
      *cn=-1;
  }
  else
    if(*cn > 0)
      *cn=-1;
}
void frp(struct point *pr, struct point *p,float x,float y,int n)
{
  float sn, cn, r = 0.2,s[5],z[4];
  s[0] = (p[0].y - y) / (p[0].x - x);
  sn = s[0] / sqrt(pow(s[0], 2) + 1);
  cn = 1 / sqrt(pow(s[0], 2) + 1);
  if (p[0].y - y >= 0) {
    if (sn < 0)
      sn *= -1;
  } else {
    if (sn > 0)
      sn *= -1;
  }
  if (p[0].x - x >= 0) {
    if (cn < 0)
      cn *= -1;
  } else {
    if (cn > 0)
      cn *= -1;
  }
  pr[0].x = p[0].x - r * cn;
  pr[0].y = p[0].y - r * sn;
  //printf(" %f\t%f\n ", pr[0].x, pr[0].y);
  for (int i = 0; i < n-1; i++)
    {
      z[i] =(pr[i].y * p[i + 1].x + p[i + 1].y * pr[i].x) / (pr[i].x + p[i + 1].x);
      s[i + 1] = (p[i + 1].y - z[i]) / (p[i + 1].x + 0.2);
      for (int j = 0; j < 100; j++)
      {
        if (p[i + 1].x >= -0.2)
        {
          pr[i + 1].y =p[i + 1].y - ((r * s[i + 1]) / sqrt(pow(s[i + 1], 2) + 1));
          pr[i + 1].x = p[i + 1].x - ((r) / sqrt(pow(s[i + 1], 2) + 1));
        }
        else
        {
          pr[i + 1].y =p[i + 1].y + ((r * s[i + 1]) / sqrt(pow(s[i + 1], 2) + 1));
          pr[i + 1].x = p[i + 1].x + ((r) / sqrt(pow(s[i + 1], 2) + 1));
        }
        z[i] = (pr[i].y * pr[i + 1].x + pr[i + 1].y * pr[i].x)/(pr[i].x + pr[i + 1].x);
        s[i + 1] = (pr[i + 1].y - z[i]) / (pr[i + 1].x + 0.2);
      }
      //printf(" %f\t%f\n\n ", z[i], s[i]);
      // printf(" %f\t%f\n ", pr[i + 1].x, pr[i + 1].y);
    }
}
int fact(int x)
{
  if(x>1)
    return x*fact(x-1);
  else 
    return 1;
}
float calc(float x0,float y0,struct point x[],int n)
{
  float d=-(sqrt(pow((x[0].x-x0),2)+pow((x[0].y-y0),2))+sqrt(pow(x[n-1].x,2)));
  for(int i=0;i<n-1;i++)
    {
      d+=(x[i].x+x[i+1].x)*sqrt(1+pow((x[i+1].y-x[i].y)/(x[i+1].x+x[i].x),2));
    }
  return -d;
}
int main(void)
{
float min,sn,cn,r=0.2,l=0.287,s[5],m,w=0.306;
float x0=-1.649,y0=1;    //current position changing
  struct point p1[5],bp[5],fr[10],pr[5],pr1[5],p[5]= {{-1.25, -0.99},{-0.73, -0.22}, {-1.77, 1.16},{-0.18, -0.74}, {-1.19, 0.12}};
  int a[5],b[5],best[5],n;
  bool t;
  scanf("%d",&n);
  for(int i=0;i<n;i++)
      a[i]=b[i]=best[i]=i+1,p1[i].x=p[i].x,p1[i].y=p[i].y;
  if(n>1)
  {
    frp(pr,p,x0,y0,n);
    //for(int i=0;i<5;i++)
      //bp[i].x=pr[i].x,bp[i].y=pr[i].y;
    min=999999999;
    for(int i=0;(i<n&&n==5)||i<1;i++)
      {
        for(int j=0;(n==5&&j<n-1)||(n==4&&j<n)||j<1;j++)
          {
            for(int k=0;(k<n-2&&n==5)||(n==4&&k<n-1)||(n==3&&k<n)||k<1;k++)
             {
               frp(pr,p,x0,y0,n);//lllllllllll
               for(int i=0;i<n;i++)
                 printf("%d\t",a[i]);
               printf("\n");
               for(int i=0;i<n;i++)
                 printf("%f , %f\t",pr[i].x,pr[i].y);
               printf("\n");
               printf("%f\n",calc( x0, y0, pr, n));
               if(calc( x0, y0, pr, n)<min)
               {
                 t=1;
                 s[0]=(pr[0].y-y0)/(pr[0].x-x0);
                 for(int j=1;j<n;j++)
                   if(p[j].y-s[0]*p[j].x<=(y0-s[0]*x0+w*sqrt(pow(s[0],2)+1)/2)&&p[j].y-s[0]*p[j].x>=(y0-s[0]*x0-w*sqrt(pow(s[0],2)+1)/2)&&p[0].x<=p[j].x)
                     t=0;
                 for(int i=0;i<n-1&&t;i++)
                 {
                   m=((pr[i].y*pr[i+1].x)+(pr[i].x*pr[i+1].y))/(pr[i].x+pr[i+1].x);
                   s[i+1]=(pr[i+1].y-m)/(pr[i+1].x+r);
                   for(int j=i+2;j<n&&t;j++)
                     if(p[j].y-s[i+1]*p[j].x<=(m-s[i+1]*(-r)+w*sqrt(pow(s[i+1],2)+1)/2)&&p[j].y-s[i+1]*p[j].x>=(m-s[i+1]*(-r)-w*sqrt(pow(s[i+1],2)+1)/2)&&p[i+1].x<=p[j].x)
                       t=0;
                 }
                 if(t)
                 {
                   for(int i=0;i<n;i++)
                     best[i]=a[i],bp[i].x=pr[i].x,bp[i].y=pr[i].y;
                   min=calc( x0, y0, pr, n);
                 }
               }
               swap(a,a+1);
               swapf(&p[0].x,&p[1].x);
               swapf(&p[0].y,&p[1].y);
               frp(pr,p,x0,y0,n);//lllllllllll
               for(int i=0;i<n;i++)
                 printf("%d\t",a[i]);
               printf("\n");
               for(int i=0;i<n;i++)
                 printf("%f , %f\t",pr[i].x,pr[i].y);
               printf("\n");
               printf("%f\n",calc( x0, y0, pr, n));
               if(calc( x0, y0, pr, n)<min)
               {
                 t=1;
                 s[0]=(pr[0].y-y0)/(pr[0].x-x0);
                 for(int j=1;j<n;j++)
                   if(p[j].y-s[0]*p[j].x<=(y0-s[0]*x0+w*sqrt(pow(s[0],2)+1)/2)&&p[j].y-s[0]*p[j].x>=(y0-s[0]*x0-w*sqrt(pow(s[0],2)+1)/2)&&p[0].x<=p[j].x)
                     t=0;
                 for(int i=0;i<n-1&&t;i++)
                 {
                   m=((pr[i].y*pr[i+1].x)+(pr[i].x*pr[i+1].y))/(pr[i].x+pr[i+1].x);
                   s[i+1]=(pr[i+1].y-m)/(pr[i+1].x+r);
                   for(int j=i+2;j<n&&t;j++)
                     if(p[j].y-s[i+1]*p[j].x<=(m-s[i+1]*(-r)+w*sqrt(pow(s[i+1],2)+1)/2)&&p[j].y-s[i+1]*p[j].x>=(m-s[i+1]*(-r)-w*sqrt(pow(s[i+1],2)+1)/2)&&p[i+1].x<=p[j].x)
                       t=0;
                 }
                 if(t)
                 {
                   for(int i=0;i<n;i++)
                     best[i]=a[i],bp[i].x=pr[i].x,bp[i].y=pr[i].y;
                   min=calc( x0, y0, pr, n);
                 }
               }
               swap(a,a+2);
               swapf(&p[0].x,&p[2].x);
               swapf(&p[0].y,&p[2].y);
               //frp(pr,p,x0,y0,n);
             }
            if(n==5||n==4)
            {
              for(int i=0;i<n-1||(n==4&&i<n);i++)
                a[i]=b[i],p[i].x=p1[i].x,p[i].y=p1[i].y;
              swap(a+j,a+3);
              swapf(&p[j].x,&p[3].x);
              swapf(&p[j].y,&p[3].y);
              //frp(pr,p,x0,y0,n);
            }
          }
        if(n==5)
        {
          for(int i=0;i<n;i++)
            a[i]=b[i],p[i].x=p1[i].x,p[i].y=p1[i].y;
          swap(a+i,a+4);
          swap(b+i,b+4);
          swapf(&p[i].x,&p[4].x);
          swapf(&p[i].y,&p[4].y);
          swapf(&p1[i].x,&p1[4].x);
          swapf(&p1[i].y,&p1[4].y); 
          //frp(pr,p,x0,y0,n);
        }
      }
  } 
  else
  {
    sign(x0,p[0].x,y0,p[0].y,&sn,&cn);
    //printf("%f\t\t%f",cn,sn);
    if(bp[0].x<-r)
      bp[0].x=p[0].x-r*cn;
    else
      bp[0].x=p[0].x+r*cn;
    bp[0].y=p[0].y-r*sn;
  }
  printf("\n");
  for(int i=0,j=0;i<n-1;i++)
  {
    fr[j].x=bp[i].x,fr[j].y=bp[i].y,j++;
    fr[j].y=((bp[i].y*bp[i+1].x)+(bp[i].x*bp[i+1].y))/(bp[i].x+bp[i+1].x);
    fr[j].x=-r,j++;
  }
  fr[2*n-2].y=bp[n-1].y,fr[2*n-2].x=bp[n-1].x;
  fr[2*n-1].y=bp[n-1].y,fr[2*n-1].x=-r; 
  for(int i=0;i<n;i++)
    printf("%d\t",best[i]);
  printf("\n%f\n",calc(x0, y0, bp, n));
  for(int i=0;i<n;i++)
    printf("%f,%f\t",bp[i].x,bp[i].y);
  printf("\n\n");
  for(int i=0;i<2*n;i++)
    printf("%f,%f\t",fr[i].x,fr[i].y);
  printf("\n");
  return 0;
  
}