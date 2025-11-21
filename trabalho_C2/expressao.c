#define _USE_MATH_DEFINES
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "expressao.h"


#define MAX 512


typedef struct {
    char itens[MAX][32];
    int topo;
} PilhaStr;

void initPilhaStr(PilhaStr *p) { p->topo = -1; }
int vaziaPilhaStr(PilhaStr *p) { return p->topo == -1; }
int cheiaPilhaStr(PilhaStr *p) { return p->topo == MAX-1; }
void pushStr(PilhaStr *p, const char *item) {
    if (!cheiaPilhaStr(p)) strcpy(p->itens[++p->topo], item);
}
char *popStr(PilhaStr *p) {
    if (!vaziaPilhaStr(p)) return p->itens[p->topo--];
    return NULL;
}
char *topoStr(PilhaStr *p) {
    if (!vaziaPilhaStr(p)) return p->itens[p->topo];
    return NULL;
}


typedef struct {
    float itens[MAX];
    int topo;
} PilhaFloat;

void initPilhaFloat(PilhaFloat *p) { p->topo = -1; }
int vaziaPilhaFloat(PilhaFloat *p) { return p->topo == -1; }
int cheiaPilhaFloat(PilhaFloat *p) { return p->topo == MAX-1; }
void pushFloat(PilhaFloat *p, float item) {
    if (!cheiaPilhaFloat(p)) p->itens[++p->topo] = item;
}
float popFloat(PilhaFloat *p) {
    if (!vaziaPilhaFloat(p)) return p->itens[p->topo--];
    return 0;
}


int prioridade(char *op) {
    if (!strcmp(op, "^")) return 4;
    if (!strcmp(op, "*") || !strcmp(op, "/") || !strcmp(op, "%")) return 3;
    if (!strcmp(op, "+") || !strcmp(op, "-")) return 2;
    return 0;
}

int isOperador(char *s) {
    return !strcmp(s,"+") || !strcmp(s,"-") || !strcmp(s,"*") || !strcmp(s,"/") || !strcmp(s,"%") || !strcmp(s,"^");
}

int isFuncao(char *s) {
    return !strcmp(s,"sen") || !strcmp(s,"cos") || !strcmp(s,"tg") || !strcmp(s,"log") || !strcmp(s,"raiz");
}

int ehNumero(char *s) {
    char *p;
    strtod(s, &p);
    return *p == '\0';
}


static char *infixaParaPosfixa(char *infixa) {
    PilhaStr p;
    initPilhaStr(&p);
    static char posfixa[MAX];
    posfixa[0] = '\0';

    char expr[MAX];
    strcpy(expr, infixa);
    char *token = strtok(expr, " ");
    while (token != NULL) {
        if (ehNumero(token)) {
            strcat(posfixa, token);
            strcat(posfixa, " ");
        } else if (isFuncao(token)) {
            pushStr(&p, token);
        } else if (!strcmp(token, "(")) {
            pushStr(&p, token);
        } else if (!strcmp(token, ")")) {
            while (!vaziaPilhaStr(&p) && strcmp(topoStr(&p), "(")) {
                strcat(posfixa, popStr(&p));
                strcat(posfixa, " ");
            }
            if (!vaziaPilhaStr(&p) && !strcmp(topoStr(&p), "(")) popStr(&p);
            if (!vaziaPilhaStr(&p) && isFuncao(topoStr(&p))) {
                strcat(posfixa, popStr(&p));
                strcat(posfixa, " ");
            }
        } else if (isOperador(token)) {
            while (!vaziaPilhaStr(&p) && ((isOperador(topoStr(&p)) && prioridade(topoStr(&p)) >= prioridade(token)) || isFuncao(topoStr(&p)))) {
                strcat(posfixa, popStr(&p));
                strcat(posfixa, " ");
            }
            pushStr(&p, token);
        } else {
            return NULL;
        }
        token = strtok(NULL, " ");
    }

    while (!vaziaPilhaStr(&p)) {
        if (!strcmp(topoStr(&p),"(")) return NULL; 
        strcat(posfixa, popStr(&p));
        strcat(posfixa, " ");
    }

 
    int len = strlen(posfixa);
    if (len>0 && posfixa[len-1]==' ') posfixa[len-1]='\0';

    return posfixa;
}


char *getFormaInFixa(char *Str) {
    PilhaStr p;
    initPilhaStr(&p);

    char expr[MAX];
    strcpy(expr, Str);
    char *token = strtok(expr, " ");
    while (token != NULL) {
        if (ehNumero(token)) {
            pushStr(&p, token);
        } else if (isOperador(token)) {
            char *b = popStr(&p);
            char *a = popStr(&p);
            if (!a || !b) return NULL;
            char tmp[MAX];
            snprintf(tmp, MAX, "(%s%s%s)", a, token, b);
            pushStr(&p, tmp);
        } else if (isFuncao(token)) {
            char *a = popStr(&p);
            if (!a) return NULL;
            char tmp[MAX];
            snprintf(tmp, MAX, "%s(%s)", token, a);
            pushStr(&p, tmp);
        } else return NULL;
        token = strtok(NULL, " ");
    }
    if (p.topo != 0) return NULL;
    return topoStr(&p);
}


float getValorPosFixa(char *StrPosFixa) {
    PilhaFloat p;

    initPilhaFloat(&p);
    char expr[MAX];
    strcpy(expr, StrPosFixa);
    char *token = strtok(expr, " ");
    while (token != NULL) {
        if (ehNumero(token)) {
            pushFloat(&p, atof(token));
        } else if (isOperador(token)) {
            float b = popFloat(&p);
            float a = popFloat(&p);
            if (!strcmp(token,"+")) pushFloat(&p, a+b);
            else if (!strcmp(token,"-")) pushFloat(&p, a-b);
            else if (!strcmp(token,"*")) pushFloat(&p, a*b);
            else if (!strcmp(token,"/")) pushFloat(&p, a/b);
            else if (!strcmp(token,"%")) pushFloat(&p, fmod(a,b));
            else if (!strcmp(token,"^")) pushFloat(&p, pow(a,b));
        } else if (isFuncao(token)) {
            float a = popFloat(&p);
            if (!strcmp(token,"sen")) pushFloat(&p, sin(a*M_PI/180.0));
            else if (!strcmp(token,"cos")) pushFloat(&p, cos(a*M_PI/180.0));
            else if (!strcmp(token,"tg")) pushFloat(&p, tan(a*M_PI/180.0));
            else if (!strcmp(token,"log")) pushFloat(&p, log10(a));
            else if (!strcmp(token,"raiz")) pushFloat(&p, sqrt(a));
        } else return 0;
        token = strtok(NULL, " ");
    }

    return popFloat(&p);
}

