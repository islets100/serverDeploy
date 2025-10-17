
/*  A Bison parser, made from serverdeploy.y
    by GNU Bison version 1.28  */

#define YYBISON 1  /* Identify Bison output.  */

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

#line 1 "serverdeploy.y"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// 跨平台目录操作
#ifdef _WIN32
    #include <direct.h>  // Windows 的 mkdir
#else
    #include <sys/stat.h>
    #include <unistd.h>
#endif

int yylex(void);
int yyerror(const char *s);

// 配置结构体
typedef struct {
    char name[50];
    char host[100];
    int port;
    char type[20];
    int instances;
    float memory;
    float cpu;
    char environment[20];
    char version[10];
    int replicas;
} ServerConfig;

ServerConfig current_config;
int config_count = 0;

// 创建目录（跨平台兼容）
void create_directory(const char* path) {
#ifdef _WIN32
    // Windows 版本
    if (_mkdir(path) == 0) {
        printf("[DIR] Created directory: %s\n", path);
    }
#else
    // Linux/Unix 版本
    struct stat st = {0};
    if (stat(path, &st) == -1) {
        mkdir(path, 0755);
        printf("[DIR] Created directory: %s\n", path);
    }
#endif
}

// 生成 Nginx 配置文件
void generate_nginx_config(ServerConfig config) {
    char filename[100];
    snprintf(filename, sizeof(filename), "output/nginx/%s.conf", config.name);
    
    FILE *file = fopen(filename, "w");
    if (file) {
        fprintf(file, "# Auto-generated Nginx config for %s\n", config.name);
        fprintf(file, "server {\n");
        fprintf(file, "    listen %d;\n", config.port);
        fprintf(file, "    server_name %s;\n", config.host);
        fprintf(file, "    \n");
        fprintf(file, "    location / {\n");
        fprintf(file, "        proxy_pass http://localhost:3000;\n");
        fprintf(file, "        proxy_set_header Host $host;\n");
        fprintf(file, "    }\n");
        fprintf(file, "    \n");
        fprintf(file, "    # Resources: %.1fGB memory, %.1f CPU cores\n", config.memory, config.cpu);
        fprintf(file, "    # Instances: %d\n", config.instances);
        fprintf(file, "}\n");
        fclose(file);
        printf("[CONFIG] Generated Nginx config: %s\n", filename);
    }
}

// 生成 Dockerfile
void generate_dockerfile(ServerConfig config) {
    char filename[100];
    snprintf(filename, sizeof(filename), "output/docker/%s.Dockerfile", config.name);
    
    FILE *file = fopen(filename, "w");
    if (file) {
        fprintf(file, "# Auto-generated Dockerfile for %s\n", config.name);
        fprintf(file, "FROM %s:%s\n", config.type, config.version);
        fprintf(file, "\n");
        fprintf(file, "# Resource limits\n");
        fprintf(file, "# Memory: %.1fGB\n", config.memory);
        fprintf(file, "# CPU: %.1f cores\n", config.cpu);
        fprintf(file, "\n");
        fprintf(file, "EXPOSE %d\n", config.port);
        fprintf(file, "\n");
        fprintf(file, "CMD [\"start.sh\"]\n");
        fclose(file);
        printf("[DOCKER] Generated Dockerfile: %s\n", filename);
    }
}

// 生成 Kubernetes 部署文件
void generate_kubernetes_config(ServerConfig config) {
    char filename[100];
    snprintf(filename, sizeof(filename), "output/kubernetes/%s-deployment.yaml", config.name);
    
    FILE *file = fopen(filename, "w");
    if (file) {
        fprintf(file, "# Auto-generated Kubernetes deployment for %s\n", config.name);
        fprintf(file, "apiVersion: apps/v1\n");
        fprintf(file, "kind: Deployment\n");
        fprintf(file, "metadata:\n");
        fprintf(file, "  name: %s\n", config.name);
        fprintf(file, "  labels:\n");
        fprintf(file, "    app: %s\n", config.name);
        fprintf(file, "spec:\n");
        fprintf(file, "  replicas: %d\n", config.replicas > 0 ? config.replicas : config.instances);
        fprintf(file, "  selector:\n");
        fprintf(file, "    matchLabels:\n");
        fprintf(file, "      app: %s\n", config.name);
        fprintf(file, "  template:\n");
        fprintf(file, "    metadata:\n");
        fprintf(file, "      labels:\n");
        fprintf(file, "        app: %s\n", config.name);
        fprintf(file, "    spec:\n");
        fprintf(file, "      containers:\n");
        fprintf(file, "      - name: %s\n", config.name);
        fprintf(file, "        image: %s:%s\n", config.type, config.version);
        fprintf(file, "        ports:\n");
        fprintf(file, "        - containerPort: %d\n", config.port);
        fprintf(file, "        resources:\n");
        fprintf(file, "          requests:\n");
        fprintf(file, "            memory: \"%.0fMi\"\n", config.memory * 1024);
        fprintf(file, "            cpu: \"%.0fm\"\n", config.cpu * 1000);
        fprintf(file, "          limits:\n");
        fprintf(file, "            memory: \"%.0fMi\"\n", config.memory * 1024);
        fprintf(file, "            cpu: \"%.0fm\"\n", config.cpu * 1000);
        fprintf(file, "---\n");
        fprintf(file, "apiVersion: v1\n");
        fprintf(file, "kind: Service\n");
        fprintf(file, "metadata:\n");
        fprintf(file, "  name: %s-service\n", config.name);
        fprintf(file, "spec:\n");
        fprintf(file, "  selector:\n");
        fprintf(file, "    app: %s\n", config.name);
        fprintf(file, "  ports:\n");
        fprintf(file, "  - port: %d\n", config.port);
        fprintf(file, "    targetPort: %d\n", config.port);
        fclose(file);
        printf("[K8S] Generated Kubernetes config: %s\n", filename);
    }
}

// 生成启动脚本
void generate_startup_script(ServerConfig config) {
    char filename[100];
    snprintf(filename, sizeof(filename), "output/scripts/start-%s.sh", config.name);
    
    FILE *file = fopen(filename, "w");
    if (file) {
        fprintf(file, "#!/bin/bash\n");
        fprintf(file, "# Auto-generated startup script for %s\n", config.name);
        fprintf(file, "echo 'Starting %s...'\n", config.name);
        fprintf(file, "echo 'Environment: %s'\n", config.environment);
        fprintf(file, "echo 'Port: %d'\n", config.port);
        fprintf(file, "echo 'Instances: %d'\n", config.instances);
        fprintf(file, "\n");
        
        if (strcmp(config.type, "nginx") == 0) {
            fprintf(file, "nginx -g 'daemon off;'\n");
        } else if (strcmp(config.type, "nodejs") == 0) {
            fprintf(file, "npm start\n");
        } else if (strcmp(config.type, "postgresql") == 0) {
            fprintf(file, "docker run --name %s -p %d:5432 -e POSTGRES_PASSWORD=password -d postgres:%s\n", 
                    config.name, config.port, config.version);
        } else if (strcmp(config.type, "redis") == 0) {
            fprintf(file, "redis-server --port %d\n", config.port);
        }
        
        fclose(file);
        
        // 使脚本可执行（在 Unix 系统上）
#ifndef _WIN32
        char command[150];
        snprintf(command, sizeof(command), "chmod +x %s", filename);
        system(command);
#endif
        
        printf("[SCRIPT] Generated startup script: %s\n", filename);
    }
}

// 执行实际部署操作
void execute_deployment(ServerConfig config, const char* component_type) {
    printf("\n[DEPLOY] Deploying %s: %s\n", component_type, config.name);
    printf("[INFO] Host: %s:%d\n", config.host, config.port);
    printf("[INFO] Resources: %.1fGB memory, %.1f CPU cores\n", config.memory, config.cpu);
    printf("[INFO] Instances: %d\n", config.instances);
    
    // 创建输出目录
    create_directory("output");
    create_directory("output/nginx");
    create_directory("output/docker");
    create_directory("output/kubernetes");
    create_directory("output/scripts");
    
    // 根据组件类型生成不同的配置文件
    if (strcmp(component_type, "server") == 0) {
        generate_nginx_config(config);
        generate_startup_script(config);
    } else if (strcmp(component_type, "database") == 0) {
        generate_dockerfile(config);
        generate_kubernetes_config(config);
    } else if (strcmp(component_type, "cache") == 0) {
        generate_dockerfile(config);
        generate_startup_script(config);
    } else if (strcmp(component_type, "application") == 0) {
        generate_dockerfile(config);
        generate_kubernetes_config(config);
        generate_startup_script(config);
    }
    
    printf("[SUCCESS] %s deployment configuration generated! \n\n", config.name);
}

void validate_config(ServerConfig config, const char* type) {
    if(strlen(config.name) == 0) {
        yyerror("Component name is required");
    }
    if(config.port < 1 || config.port > 65535) {
        yyerror("Port must be between 1 and 65535");
    }
    if(config.instances < 1) {
        yyerror("At least 1 instance is required");
    }
    if(config.memory < 0.1) {
        yyerror("Memory must be at least 0.1GB");
    }
    if(config.cpu < 0.1) {
        yyerror("CPU must be at least 0.1 cores");
    }
    
    printf("[VALIDATE] Validated %s: %s", type, config.name);
}


#line 244 "serverdeploy.y"
typedef union {
    int num;
    float fval;
    char *str;
} YYSTYPE;
#include <stdio.h>

#ifndef __cplusplus
#ifndef __STDC__
#define const
#endif
#endif



#define	YYFINAL		47
#define	YYFLAG		-32768
#define	YYNTBASE	24

#define YYTRANSLATE(x) ((unsigned)(x) <= 274 ? yytranslate[x] : 30)

static const char yytranslate[] = {     0,
     2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
     2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
     2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
     2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
     2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
     2,     2,     2,     2,     2,     2,     2,    23,     2,     2,
     2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
     2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
     2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
     2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
     2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
     2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
     2,     2,    21,     2,    22,     2,     2,     2,     2,     2,
     2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
     2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
     2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
     2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
     2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
     2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
     2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
     2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
     2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
     2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
     2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
     2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
     2,     2,     2,     2,     2,     1,     3,     4,     5,     6,
     7,     8,     9,    10,    11,    12,    13,    14,    15,    16,
    17,    18,    19,    20
};

#if YYDEBUG != 0
static const short yyprhs[] = {     0,
     0,     2,     4,     7,    12,    14,    16,    18,    20,    22,
    24,    27,    31,    35,    39,    43,    47,    51,    55,    59,
    63
};

static const short yyrhs[] = {    25,
     0,    26,     0,    25,    26,     0,    27,    21,    28,    22,
     0,     6,     0,     7,     0,     8,     0,     9,     0,    10,
     0,    29,     0,    28,    29,     0,    11,    23,     5,     0,
    12,    23,     5,     0,    13,    23,     3,     0,    14,    23,
     5,     0,    15,    23,     3,     0,    16,    23,     4,     0,
    17,    23,     4,     0,    18,    23,     5,     0,    19,    23,
     5,     0,    20,    23,     3,     0
};

#endif

#if YYDEBUG != 0
static const short yyrline[] = { 0,
   261,   272,   274,   277,   286,   288,   289,   290,   291,   294,
   296,   299,   301,   302,   303,   304,   305,   306,   307,   308,
   309
};
#endif


#if YYDEBUG != 0 || defined (YYERROR_VERBOSE)

static const char * const yytname[] = {   "$","error","$undefined.","NUMBER",
"FLOAT","STRING","SERVER","DATABASE","CACHE","LOAD_BALANCER","APPLICATION","NAME",
"HOST","PORT","TYPE","INSTANCES","MEMORY","CPU","ENVIRONMENT","VERSION","REPLICAS",
"'{'","'}'","':'","config_file","components","component","component_type","properties",
"property", NULL
};
#endif

static const short yyr1[] = {     0,
    24,    25,    25,    26,    27,    27,    27,    27,    27,    28,
    28,    29,    29,    29,    29,    29,    29,    29,    29,    29,
    29
};

static const short yyr2[] = {     0,
     1,     1,     2,     4,     1,     1,     1,     1,     1,     1,
     2,     3,     3,     3,     3,     3,     3,     3,     3,     3,
     3
};

static const short yydefact[] = {     0,
     5,     6,     7,     8,     9,     1,     2,     0,     3,     0,
     0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     0,    10,     0,     0,     0,     0,     0,     0,     0,     0,
     0,     0,     4,    11,    12,    13,    14,    15,    16,    17,
    18,    19,    20,    21,     0,     0,     0
};

static const short yydefgoto[] = {    45,
     6,     7,     8,    21,    22
};

static const short yypact[] = {    16,
-32768,-32768,-32768,-32768,-32768,    16,-32768,     6,-32768,     1,
   -13,     5,     7,     8,     9,    10,    11,    12,    13,    14,
   -11,-32768,    24,    33,    36,    35,    38,    39,    40,    37,
    41,    42,-32768,-32768,-32768,-32768,-32768,-32768,-32768,-32768,
-32768,-32768,-32768,-32768,    47,    48,-32768
};

static const short yypgoto[] = {-32768,
-32768,    43,-32768,-32768,    29
};


#define	YYLAST		50


static const short yytable[] = {    11,
    12,    13,    14,    15,    16,    17,    18,    19,    20,    23,
    33,    11,    12,    13,    14,    15,    16,    17,    18,    19,
    20,     1,     2,     3,     4,     5,    10,    24,    35,    25,
    26,    27,    28,    29,    30,    31,    32,    36,    37,    38,
    39,    42,    40,    41,    44,    43,    46,    47,     9,    34
};

static const short yycheck[] = {    11,
    12,    13,    14,    15,    16,    17,    18,    19,    20,    23,
    22,    11,    12,    13,    14,    15,    16,    17,    18,    19,
    20,     6,     7,     8,     9,    10,    21,    23,     5,    23,
    23,    23,    23,    23,    23,    23,    23,     5,     3,     5,
     3,     5,     4,     4,     3,     5,     0,     0,     6,    21
};
/* -*-C-*-  Note some compilers choke on comments on `#line' lines.  */
#line 3 "/usr/local/share/bison.simple"
/* This file comes from bison-1.28.  */

/* Skeleton output parser for bison,
   Copyright (C) 1984, 1989, 1990 Free Software Foundation, Inc.

   This program is free software; you can redistribute it and/or modify
   it under the terms of the GNU General Public License as published by
   the Free Software Foundation; either version 2, or (at your option)
   any later version.

   This program is distributed in the hope that it will be useful,
   but WITHOUT ANY WARRANTY; without even the implied warranty of
   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
   GNU General Public License for more details.

   You should have received a copy of the GNU General Public License
   along with this program; if not, write to the Free Software
   Foundation, Inc., 59 Temple Place - Suite 330,
   Boston, MA 02111-1307, USA.  */

/* As a special exception, when this file is copied by Bison into a
   Bison output file, you may use that output file without restriction.
   This special exception was added by the Free Software Foundation
   in version 1.24 of Bison.  */

/* This is the parser code that is written into each bison parser
  when the %semantic_parser declaration is not specified in the grammar.
  It was written by Richard Stallman by simplifying the hairy parser
  used when %semantic_parser is specified.  */

#ifndef YYSTACK_USE_ALLOCA
#ifdef alloca
#define YYSTACK_USE_ALLOCA
#else /* alloca not defined */
#ifdef __GNUC__
#define YYSTACK_USE_ALLOCA
#define alloca __builtin_alloca
#else /* not GNU C.  */
#if (!defined (__STDC__) && defined (sparc)) || defined (__sparc__) || defined (__sparc) || defined (__sgi) || (defined (__sun) && defined (__i386))
#define YYSTACK_USE_ALLOCA
#include <alloca.h>
#else /* not sparc */
/* We think this test detects Watcom and Microsoft C.  */
/* This used to test MSDOS, but that is a bad idea
   since that symbol is in the user namespace.  */
#if (defined (_MSDOS) || defined (_MSDOS_)) && !defined (__TURBOC__)
#if 0 /* No need for malloc.h, which pollutes the namespace;
	 instead, just don't use alloca.  */
#include <malloc.h>
#endif
#else /* not MSDOS, or __TURBOC__ */
#if defined(_AIX)
/* I don't know what this was needed for, but it pollutes the namespace.
   So I turned it off.   rms, 2 May 1997.  */
/* #include <malloc.h>  */
 #pragma alloca
#define YYSTACK_USE_ALLOCA
#else /* not MSDOS, or __TURBOC__, or _AIX */
#if 0
#ifdef __hpux /* haible@ilog.fr says this works for HPUX 9.05 and up,
		 and on HPUX 10.  Eventually we can turn this on.  */
#define YYSTACK_USE_ALLOCA
#define alloca __builtin_alloca
#endif /* __hpux */
#endif
#endif /* not _AIX */
#endif /* not MSDOS, or __TURBOC__ */
#endif /* not sparc */
#endif /* not GNU C */
#endif /* alloca not defined */
#endif /* YYSTACK_USE_ALLOCA not defined */

#ifdef YYSTACK_USE_ALLOCA
#define YYSTACK_ALLOC alloca
#else
#define YYSTACK_ALLOC malloc
#endif

/* Note: there must be only one dollar sign in this file.
   It is replaced by the list of actions, each action
   as one case of the switch.  */

#define yyerrok		(yyerrstatus = 0)
#define yyclearin	(yychar = YYEMPTY)
#define YYEMPTY		-2
#define YYEOF		0
#define YYACCEPT	goto yyacceptlab
#define YYABORT 	goto yyabortlab
#define YYERROR		goto yyerrlab1
/* Like YYERROR except do call yyerror.
   This remains here temporarily to ease the
   transition to the new meaning of YYERROR, for GCC.
   Once GCC version 2 has supplanted version 1, this can go.  */
#define YYFAIL		goto yyerrlab
#define YYRECOVERING()  (!!yyerrstatus)
#define YYBACKUP(token, value) \
do								\
  if (yychar == YYEMPTY && yylen == 1)				\
    { yychar = (token), yylval = (value);			\
      yychar1 = YYTRANSLATE (yychar);				\
      YYPOPSTACK;						\
      goto yybackup;						\
    }								\
  else								\
    { yyerror ("syntax error: cannot back up"); YYERROR; }	\
while (0)

#define YYTERROR	1
#define YYERRCODE	256

#ifndef YYPURE
#define YYLEX		yylex()
#endif

#ifdef YYPURE
#ifdef YYLSP_NEEDED
#ifdef YYLEX_PARAM
#define YYLEX		yylex(&yylval, &yylloc, YYLEX_PARAM)
#else
#define YYLEX		yylex(&yylval, &yylloc)
#endif
#else /* not YYLSP_NEEDED */
#ifdef YYLEX_PARAM
#define YYLEX		yylex(&yylval, YYLEX_PARAM)
#else
#define YYLEX		yylex(&yylval)
#endif
#endif /* not YYLSP_NEEDED */
#endif

/* If nonreentrant, generate the variables here */

#ifndef YYPURE

int	yychar;			/*  the lookahead symbol		*/
YYSTYPE	yylval;			/*  the semantic value of the		*/
				/*  lookahead symbol			*/

#ifdef YYLSP_NEEDED
YYLTYPE yylloc;			/*  location data for the lookahead	*/
				/*  symbol				*/
#endif

int yynerrs;			/*  number of parse errors so far       */
#endif  /* not YYPURE */

#if YYDEBUG != 0
int yydebug;			/*  nonzero means print parse trace	*/
/* Since this is uninitialized, it does not stop multiple parsers
   from coexisting.  */
#endif

/*  YYINITDEPTH indicates the initial size of the parser's stacks	*/

#ifndef	YYINITDEPTH
#define YYINITDEPTH 200
#endif

/*  YYMAXDEPTH is the maximum size the stacks can grow to
    (effective only if the built-in stack extension method is used).  */

#if YYMAXDEPTH == 0
#undef YYMAXDEPTH
#endif

#ifndef YYMAXDEPTH
#define YYMAXDEPTH 10000
#endif

/* Define __yy_memcpy.  Note that the size argument
   should be passed with type unsigned int, because that is what the non-GCC
   definitions require.  With GCC, __builtin_memcpy takes an arg
   of type size_t, but it can handle unsigned int.  */

#if __GNUC__ > 1		/* GNU C and GNU C++ define this.  */
#define __yy_memcpy(TO,FROM,COUNT)	__builtin_memcpy(TO,FROM,COUNT)
#else				/* not GNU C or C++ */
#ifndef __cplusplus

/* This is the most reliable way to avoid incompatibilities
   in available built-in functions on various systems.  */
static void
__yy_memcpy (to, from, count)
     char *to;
     char *from;
     unsigned int count;
{
  register char *f = from;
  register char *t = to;
  register int i = count;

  while (i-- > 0)
    *t++ = *f++;
}

#else /* __cplusplus */

/* This is the most reliable way to avoid incompatibilities
   in available built-in functions on various systems.  */
static void
__yy_memcpy (char *to, char *from, unsigned int count)
{
  register char *t = to;
  register char *f = from;
  register int i = count;

  while (i-- > 0)
    *t++ = *f++;
}

#endif
#endif

#line 217 "/usr/local/share/bison.simple"

/* The user can define YYPARSE_PARAM as the name of an argument to be passed
   into yyparse.  The argument should have type void *.
   It should actually point to an object.
   Grammar actions can access the variable by casting it
   to the proper pointer type.  */

#ifdef YYPARSE_PARAM
#ifdef __cplusplus
#define YYPARSE_PARAM_ARG void *YYPARSE_PARAM
#define YYPARSE_PARAM_DECL
#else /* not __cplusplus */
#define YYPARSE_PARAM_ARG YYPARSE_PARAM
#define YYPARSE_PARAM_DECL void *YYPARSE_PARAM;
#endif /* not __cplusplus */
#else /* not YYPARSE_PARAM */
#define YYPARSE_PARAM_ARG
#define YYPARSE_PARAM_DECL
#endif /* not YYPARSE_PARAM */

/* Prevent warning if -Wstrict-prototypes.  */
#ifdef __GNUC__
#ifdef YYPARSE_PARAM
int yyparse (void *);
#else
int yyparse (void);
#endif
#endif

int
yyparse(YYPARSE_PARAM_ARG)
     YYPARSE_PARAM_DECL
{
  register int yystate;
  register int yyn;
  register short *yyssp;
  register YYSTYPE *yyvsp;
  int yyerrstatus;	/*  number of tokens to shift before error messages enabled */
  int yychar1 = 0;		/*  lookahead token as an internal (translated) token number */

  short	yyssa[YYINITDEPTH];	/*  the state stack			*/
  YYSTYPE yyvsa[YYINITDEPTH];	/*  the semantic value stack		*/

  short *yyss = yyssa;		/*  refer to the stacks thru separate pointers */
  YYSTYPE *yyvs = yyvsa;	/*  to allow yyoverflow to reallocate them elsewhere */

#ifdef YYLSP_NEEDED
  YYLTYPE yylsa[YYINITDEPTH];	/*  the location stack			*/
  YYLTYPE *yyls = yylsa;
  YYLTYPE *yylsp;

#define YYPOPSTACK   (yyvsp--, yyssp--, yylsp--)
#else
#define YYPOPSTACK   (yyvsp--, yyssp--)
#endif

  int yystacksize = YYINITDEPTH;
  int yyfree_stacks = 0;

#ifdef YYPURE
  int yychar;
  YYSTYPE yylval;
  int yynerrs;
#ifdef YYLSP_NEEDED
  YYLTYPE yylloc;
#endif
#endif

  YYSTYPE yyval;		/*  the variable used to return		*/
				/*  semantic values from the action	*/
				/*  routines				*/

  int yylen;

#if YYDEBUG != 0
  if (yydebug)
    fprintf(stderr, "Starting parse\n");
#endif

  yystate = 0;
  yyerrstatus = 0;
  yynerrs = 0;
  yychar = YYEMPTY;		/* Cause a token to be read.  */

  /* Initialize stack pointers.
     Waste one element of value and location stack
     so that they stay on the same level as the state stack.
     The wasted elements are never initialized.  */

  yyssp = yyss - 1;
  yyvsp = yyvs;
#ifdef YYLSP_NEEDED
  yylsp = yyls;
#endif

/* Push a new state, which is found in  yystate  .  */
/* In all cases, when you get here, the value and location stacks
   have just been pushed. so pushing a state here evens the stacks.  */
yynewstate:

  *++yyssp = yystate;

  if (yyssp >= yyss + yystacksize - 1)
    {
      /* Give user a chance to reallocate the stack */
      /* Use copies of these so that the &'s don't force the real ones into memory. */
      YYSTYPE *yyvs1 = yyvs;
      short *yyss1 = yyss;
#ifdef YYLSP_NEEDED
      YYLTYPE *yyls1 = yyls;
#endif

      /* Get the current used size of the three stacks, in elements.  */
      int size = yyssp - yyss + 1;

#ifdef yyoverflow
      /* Each stack pointer address is followed by the size of
	 the data in use in that stack, in bytes.  */
#ifdef YYLSP_NEEDED
      /* This used to be a conditional around just the two extra args,
	 but that might be undefined if yyoverflow is a macro.  */
      yyoverflow("parser stack overflow",
		 &yyss1, size * sizeof (*yyssp),
		 &yyvs1, size * sizeof (*yyvsp),
		 &yyls1, size * sizeof (*yylsp),
		 &yystacksize);
#else
      yyoverflow("parser stack overflow",
		 &yyss1, size * sizeof (*yyssp),
		 &yyvs1, size * sizeof (*yyvsp),
		 &yystacksize);
#endif

      yyss = yyss1; yyvs = yyvs1;
#ifdef YYLSP_NEEDED
      yyls = yyls1;
#endif
#else /* no yyoverflow */
      /* Extend the stack our own way.  */
      if (yystacksize >= YYMAXDEPTH)
	{
	  yyerror("parser stack overflow");
	  if (yyfree_stacks)
	    {
	      free (yyss);
	      free (yyvs);
#ifdef YYLSP_NEEDED
	      free (yyls);
#endif
	    }
	  return 2;
	}
      yystacksize *= 2;
      if (yystacksize > YYMAXDEPTH)
	yystacksize = YYMAXDEPTH;
#ifndef YYSTACK_USE_ALLOCA
      yyfree_stacks = 1;
#endif
      yyss = (short *) YYSTACK_ALLOC (yystacksize * sizeof (*yyssp));
      __yy_memcpy ((char *)yyss, (char *)yyss1,
		   size * (unsigned int) sizeof (*yyssp));
      yyvs = (YYSTYPE *) YYSTACK_ALLOC (yystacksize * sizeof (*yyvsp));
      __yy_memcpy ((char *)yyvs, (char *)yyvs1,
		   size * (unsigned int) sizeof (*yyvsp));
#ifdef YYLSP_NEEDED
      yyls = (YYLTYPE *) YYSTACK_ALLOC (yystacksize * sizeof (*yylsp));
      __yy_memcpy ((char *)yyls, (char *)yyls1,
		   size * (unsigned int) sizeof (*yylsp));
#endif
#endif /* no yyoverflow */

      yyssp = yyss + size - 1;
      yyvsp = yyvs + size - 1;
#ifdef YYLSP_NEEDED
      yylsp = yyls + size - 1;
#endif

#if YYDEBUG != 0
      if (yydebug)
	fprintf(stderr, "Stack size increased to %d\n", yystacksize);
#endif

      if (yyssp >= yyss + yystacksize - 1)
	YYABORT;
    }

#if YYDEBUG != 0
  if (yydebug)
    fprintf(stderr, "Entering state %d\n", yystate);
#endif

  goto yybackup;
 yybackup:

/* Do appropriate processing given the current state.  */
/* Read a lookahead token if we need one and don't already have one.  */
/* yyresume: */

  /* First try to decide what to do without reference to lookahead token.  */

  yyn = yypact[yystate];
  if (yyn == YYFLAG)
    goto yydefault;

  /* Not known => get a lookahead token if don't already have one.  */

  /* yychar is either YYEMPTY or YYEOF
     or a valid token in external form.  */

  if (yychar == YYEMPTY)
    {
#if YYDEBUG != 0
      if (yydebug)
	fprintf(stderr, "Reading a token: ");
#endif
      yychar = YYLEX;
    }

  /* Convert token to internal form (in yychar1) for indexing tables with */

  if (yychar <= 0)		/* This means end of input. */
    {
      yychar1 = 0;
      yychar = YYEOF;		/* Don't call YYLEX any more */

#if YYDEBUG != 0
      if (yydebug)
	fprintf(stderr, "Now at end of input.\n");
#endif
    }
  else
    {
      yychar1 = YYTRANSLATE(yychar);

#if YYDEBUG != 0
      if (yydebug)
	{
	  fprintf (stderr, "Next token is %d (%s", yychar, yytname[yychar1]);
	  /* Give the individual parser a way to print the precise meaning
	     of a token, for further debugging info.  */
#ifdef YYPRINT
	  YYPRINT (stderr, yychar, yylval);
#endif
	  fprintf (stderr, ")\n");
	}
#endif
    }

  yyn += yychar1;
  if (yyn < 0 || yyn > YYLAST || yycheck[yyn] != yychar1)
    goto yydefault;

  yyn = yytable[yyn];

  /* yyn is what to do for this token type in this state.
     Negative => reduce, -yyn is rule number.
     Positive => shift, yyn is new state.
       New state is final state => don't bother to shift,
       just return success.
     0, or most negative number => error.  */

  if (yyn < 0)
    {
      if (yyn == YYFLAG)
	goto yyerrlab;
      yyn = -yyn;
      goto yyreduce;
    }
  else if (yyn == 0)
    goto yyerrlab;

  if (yyn == YYFINAL)
    YYACCEPT;

  /* Shift the lookahead token.  */

#if YYDEBUG != 0
  if (yydebug)
    fprintf(stderr, "Shifting token %d (%s), ", yychar, yytname[yychar1]);
#endif

  /* Discard the token being shifted unless it is eof.  */
  if (yychar != YYEOF)
    yychar = YYEMPTY;

  *++yyvsp = yylval;
#ifdef YYLSP_NEEDED
  *++yylsp = yylloc;
#endif

  /* count tokens shifted since error; after three, turn off error status.  */
  if (yyerrstatus) yyerrstatus--;

  yystate = yyn;
  goto yynewstate;

/* Do the default action for the current state.  */
yydefault:

  yyn = yydefact[yystate];
  if (yyn == 0)
    goto yyerrlab;

/* Do a reduction.  yyn is the number of a rule to reduce with.  */
yyreduce:
  yylen = yyr2[yyn];
  if (yylen > 0)
    yyval = yyvsp[1-yylen]; /* implement default value of the action */

#if YYDEBUG != 0
  if (yydebug)
    {
      int i;

      fprintf (stderr, "Reducing via rule %d (line %d), ",
	       yyn, yyrline[yyn]);

      /* Print the symbols being reduced, and their result.  */
      for (i = yyprhs[yyn]; yyrhs[i] > 0; i++)
	fprintf (stderr, "%s ", yytname[yyrhs[i]]);
      fprintf (stderr, " -> %s\n", yytname[yyr1[yyn]]);
    }
#endif


  switch (yyn) {

case 1:
#line 262 "serverdeploy.y"
{ 
        printf("\n=== Deployment Summary ===\n");
        printf("Total components configured: %d\n", config_count);
        printf("All configuration files generated in 'output/' directory\n");
        printf("\nTo deploy, run:\n");
        printf("  cd output/scripts\n");
        printf("  start-*.sh (on Windows) or ./start-*.sh (on Linux)\n");
    ;
    break;}
case 4:
#line 278 "serverdeploy.y"
{
        validate_config(current_config, yyvsp[-3].str);
        execute_deployment(current_config, yyvsp[-3].str);
        config_count++;
        memset(&current_config, 0, sizeof(current_config));
    ;
    break;}
case 5:
#line 287 "serverdeploy.y"
{ yyval.str = "server"; ;
    break;}
case 6:
#line 288 "serverdeploy.y"
{ yyval.str = "database"; ;
    break;}
case 7:
#line 289 "serverdeploy.y"
{ yyval.str = "cache"; ;
    break;}
case 8:
#line 290 "serverdeploy.y"
{ yyval.str = "load_balancer"; ;
    break;}
case 9:
#line 291 "serverdeploy.y"
{ yyval.str = "application"; ;
    break;}
case 12:
#line 300 "serverdeploy.y"
{ strncpy(current_config.name, yyvsp[0].str, sizeof(current_config.name)-1); free(yyvsp[0].str); ;
    break;}
case 13:
#line 301 "serverdeploy.y"
{ strncpy(current_config.host, yyvsp[0].str, sizeof(current_config.host)-1); free(yyvsp[0].str); ;
    break;}
case 14:
#line 302 "serverdeploy.y"
{ current_config.port = yyvsp[0].num; ;
    break;}
case 15:
#line 303 "serverdeploy.y"
{ strncpy(current_config.type, yyvsp[0].str, sizeof(current_config.type)-1); free(yyvsp[0].str); ;
    break;}
case 16:
#line 304 "serverdeploy.y"
{ current_config.instances = yyvsp[0].num; ;
    break;}
case 17:
#line 305 "serverdeploy.y"
{ current_config.memory = yyvsp[0].fval; ;
    break;}
case 18:
#line 306 "serverdeploy.y"
{ current_config.cpu = yyvsp[0].fval; ;
    break;}
case 19:
#line 307 "serverdeploy.y"
{ strncpy(current_config.environment, yyvsp[0].str, sizeof(current_config.environment)-1); free(yyvsp[0].str); ;
    break;}
case 20:
#line 308 "serverdeploy.y"
{ strncpy(current_config.version, yyvsp[0].str, sizeof(current_config.version)-1); free(yyvsp[0].str); ;
    break;}
case 21:
#line 309 "serverdeploy.y"
{ current_config.replicas = yyvsp[0].num; ;
    break;}
}
   /* the action file gets copied in in place of this dollarsign */
#line 543 "/usr/local/share/bison.simple"

  yyvsp -= yylen;
  yyssp -= yylen;
#ifdef YYLSP_NEEDED
  yylsp -= yylen;
#endif

#if YYDEBUG != 0
  if (yydebug)
    {
      short *ssp1 = yyss - 1;
      fprintf (stderr, "state stack now");
      while (ssp1 != yyssp)
	fprintf (stderr, " %d", *++ssp1);
      fprintf (stderr, "\n");
    }
#endif

  *++yyvsp = yyval;

#ifdef YYLSP_NEEDED
  yylsp++;
  if (yylen == 0)
    {
      yylsp->first_line = yylloc.first_line;
      yylsp->first_column = yylloc.first_column;
      yylsp->last_line = (yylsp-1)->last_line;
      yylsp->last_column = (yylsp-1)->last_column;
      yylsp->text = 0;
    }
  else
    {
      yylsp->last_line = (yylsp+yylen-1)->last_line;
      yylsp->last_column = (yylsp+yylen-1)->last_column;
    }
#endif

  /* Now "shift" the result of the reduction.
     Determine what state that goes to,
     based on the state we popped back to
     and the rule number reduced by.  */

  yyn = yyr1[yyn];

  yystate = yypgoto[yyn - YYNTBASE] + *yyssp;
  if (yystate >= 0 && yystate <= YYLAST && yycheck[yystate] == *yyssp)
    yystate = yytable[yystate];
  else
    yystate = yydefgoto[yyn - YYNTBASE];

  goto yynewstate;

yyerrlab:   /* here on detecting error */

  if (! yyerrstatus)
    /* If not already recovering from an error, report this error.  */
    {
      ++yynerrs;

#ifdef YYERROR_VERBOSE
      yyn = yypact[yystate];

      if (yyn > YYFLAG && yyn < YYLAST)
	{
	  int size = 0;
	  char *msg;
	  int x, count;

	  count = 0;
	  /* Start X at -yyn if nec to avoid negative indexes in yycheck.  */
	  for (x = (yyn < 0 ? -yyn : 0);
	       x < (sizeof(yytname) / sizeof(char *)); x++)
	    if (yycheck[x + yyn] == x)
	      size += strlen(yytname[x]) + 15, count++;
	  msg = (char *) malloc(size + 15);
	  if (msg != 0)
	    {
	      strcpy(msg, "parse error");

	      if (count < 5)
		{
		  count = 0;
		  for (x = (yyn < 0 ? -yyn : 0);
		       x < (sizeof(yytname) / sizeof(char *)); x++)
		    if (yycheck[x + yyn] == x)
		      {
			strcat(msg, count == 0 ? ", expecting `" : " or `");
			strcat(msg, yytname[x]);
			strcat(msg, "'");
			count++;
		      }
		}
	      yyerror(msg);
	      free(msg);
	    }
	  else
	    yyerror ("parse error; also virtual memory exceeded");
	}
      else
#endif /* YYERROR_VERBOSE */
	yyerror("parse error");
    }

  goto yyerrlab1;
yyerrlab1:   /* here on error raised explicitly by an action */

  if (yyerrstatus == 3)
    {
      /* if just tried and failed to reuse lookahead token after an error, discard it.  */

      /* return failure if at end of input */
      if (yychar == YYEOF)
	YYABORT;

#if YYDEBUG != 0
      if (yydebug)
	fprintf(stderr, "Discarding token %d (%s).\n", yychar, yytname[yychar1]);
#endif

      yychar = YYEMPTY;
    }

  /* Else will try to reuse lookahead token
     after shifting the error token.  */

  yyerrstatus = 3;		/* Each real token shifted decrements this */

  goto yyerrhandle;

yyerrdefault:  /* current state does not do anything special for the error token. */

#if 0
  /* This is wrong; only states that explicitly want error tokens
     should shift them.  */
  yyn = yydefact[yystate];  /* If its default is to accept any token, ok.  Otherwise pop it.*/
  if (yyn) goto yydefault;
#endif

yyerrpop:   /* pop the current state because it cannot handle the error token */

  if (yyssp == yyss) YYABORT;
  yyvsp--;
  yystate = *--yyssp;
#ifdef YYLSP_NEEDED
  yylsp--;
#endif

#if YYDEBUG != 0
  if (yydebug)
    {
      short *ssp1 = yyss - 1;
      fprintf (stderr, "Error: state stack now");
      while (ssp1 != yyssp)
	fprintf (stderr, " %d", *++ssp1);
      fprintf (stderr, "\n");
    }
#endif

yyerrhandle:

  yyn = yypact[yystate];
  if (yyn == YYFLAG)
    goto yyerrdefault;

  yyn += YYTERROR;
  if (yyn < 0 || yyn > YYLAST || yycheck[yyn] != YYTERROR)
    goto yyerrdefault;

  yyn = yytable[yyn];
  if (yyn < 0)
    {
      if (yyn == YYFLAG)
	goto yyerrpop;
      yyn = -yyn;
      goto yyreduce;
    }
  else if (yyn == 0)
    goto yyerrpop;

  if (yyn == YYFINAL)
    YYACCEPT;

#if YYDEBUG != 0
  if (yydebug)
    fprintf(stderr, "Shifting error token, ");
#endif

  *++yyvsp = yylval;
#ifdef YYLSP_NEEDED
  *++yylsp = yylloc;
#endif

  yystate = yyn;
  goto yynewstate;

 yyacceptlab:
  /* YYACCEPT comes here.  */
  if (yyfree_stacks)
    {
      free (yyss);
      free (yyvs);
#ifdef YYLSP_NEEDED
      free (yyls);
#endif
    }
  return 0;

 yyabortlab:
  /* YYABORT comes here.  */
  if (yyfree_stacks)
    {
      free (yyss);
      free (yyvs);
#ifdef YYLSP_NEEDED
      free (yyls);
#endif
    }
  return 1;
}
#line 312 "serverdeploy.y"


int main() {
    printf("=== ServerDeploy Configuration Parser ===\n");
    printf("This tool will parse your config and generate actual deployment files!\n\n");
    
    // 清理旧的输出目录（跨平台）
#ifdef _WIN32
    system("rmdir /s /q output 2>nul");
#else
    system("rm -rf output");
#endif
    
    yyparse();
    
    return 0;
}

int yyerror(const char *s) {
    fprintf(stderr, "[ERROR] Configuration Error: %s\n", s);
    return 0;
}