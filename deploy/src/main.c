#include "common_io.h"

int main(int argc, char **argv) {
    if (help(argc,argv,"CARBON COPY / school print room, terminal 04","last.spool")) return 0;
    size_t size=0;
    unsigned char *p=asset(argv[0],argc>2?argv[2]:NULL,"last.spool",&size);
    if (!p || size<16 || memcmp(p,"CCP2",4) || p[4]!=1 || p[5]<16 || p[5]>96 ||
        size!=(size_t)16+p[5] || !p[6] || p[6]>=p[5] || p[7]>=p[5] || le32(p+12)>255) {
        puts("Spool damaged or missing."); free(p); return 2;
    }
    unsigned n=p[5], step=p[6], a=n, b=step;
    while (b) { unsigned t=a%b; a=b; b=t; }
    if (a!=1) { free(p); puts("Spool transport jammed."); return 2; }
    puts("The top sheet is blank. The carbon copy is still in the drum.");
    char line[256]; const char *flag=input_flag(argc,argv,line,sizeof(line));
    if (strlen(flag)!=n) { free(p); puts("Ticket rejected."); return 1; }
    uint32_t seed=le32(p+8);
    unsigned char carry=(unsigned char)le32(p+12);
    unsigned char wheel[256];
    for (unsigned i=0;i<256;i++) wheel[i]=(unsigned char)i;
    uint32_t wheel_seed=seed^UINT32_C(0x70617072);
    for (unsigned i=255;i>0;i--) {
        wheel_seed=xs32(wheel_seed); unsigned j=wheel_seed%(i+1);
        unsigned char tmp=wheel[i]; wheel[i]=wheel[j]; wheel[j]=tmp;
    }
    unsigned diff=0;
    for (unsigned k=0;k<n;k++) {
        seed=xs32(seed);
        unsigned char x=(unsigned char)flag[(p[7]+step*k)%n];
        unsigned char y=rol8(wheel[(x+carry+13*k)&255],k%7+1) ^ (unsigned char)seed;
        diff |= y ^ p[16+k];
        unsigned u=(carry+k)&255,v=(y+x)&255;
        unsigned char tmp=wheel[u]; wheel[u]=wheel[v]; wheel[v]=tmp;
        carry=(unsigned char)(y+x+7*k);
    }
    free(p);
    puts(diff?"Ticket rejected.":"Ticket restored. Hand this flag to the organizers.");
    return diff?1:0;
}
