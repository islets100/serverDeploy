typedef union {
    int num;
    float fval;
    char *str;
} YYSTYPE;
#define	NUMBER	257
#define	FLOAT	258
#define	STRING	259
#define	SERVER	260
#define	DATABASE	261
#define	CACHE	262
#define	LOAD_BALANCER	263
#define	APPLICATION	264
#define	NAME	265
#define	HOST	266
#define	PORT	267
#define	TYPE	268
#define	INSTANCES	269
#define	MEMORY	270
#define	CPU	271
#define	ENVIRONMENT	272
#define	VERSION	273
#define	REPLICAS	274


extern YYSTYPE yylval;
