%{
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

%}

%union {
    int num;
    float fval;
    char *str;
}

%token <num> NUMBER
%token <fval> FLOAT
%token <str> STRING

%token SERVER DATABASE CACHE LOAD_BALANCER APPLICATION
%token NAME HOST PORT TYPE INSTANCES MEMORY CPU ENVIRONMENT VERSION REPLICAS

%type <str> component_type

%%

config_file:
    components { 
        printf("\n=== Deployment Summary ===\n");
        printf("Total components configured: %d\n", config_count);
        printf("All configuration files generated in 'output/' directory\n");
        printf("\nTo deploy, run:\n");
        printf("  cd output/scripts\n");
        printf("  start-*.sh (on Windows) or ./start-*.sh (on Linux)\n");
    }
    ;

components:
    component
    | components component
    ;

component:
    component_type '{' properties '}' {
        validate_config(current_config, $1);
        execute_deployment(current_config, $1);
        config_count++;
        memset(&current_config, 0, sizeof(current_config));
    }
    ;

component_type:
    SERVER { $$ = "server"; }
    | DATABASE { $$ = "database"; }
    | CACHE { $$ = "cache"; }
    | LOAD_BALANCER { $$ = "load_balancer"; }
    | APPLICATION { $$ = "application"; }
    ;

properties:
    property
    | properties property
    ;

property:
    NAME ':' STRING { strncpy(current_config.name, $3, sizeof(current_config.name)-1); free($3); }
    | HOST ':' STRING { strncpy(current_config.host, $3, sizeof(current_config.host)-1); free($3); }
    | PORT ':' NUMBER { current_config.port = $3; }
    | TYPE ':' STRING { strncpy(current_config.type, $3, sizeof(current_config.type)-1); free($3); }
    | INSTANCES ':' NUMBER { current_config.instances = $3; }
    | MEMORY ':' FLOAT { current_config.memory = $3; }
    | CPU ':' FLOAT { current_config.cpu = $3; }
    | ENVIRONMENT ':' STRING { strncpy(current_config.environment, $3, sizeof(current_config.environment)-1); free($3); }
    | VERSION ':' STRING { strncpy(current_config.version, $3, sizeof(current_config.version)-1); free($3); }
    | REPLICAS ':' NUMBER { current_config.replicas = $3; }
    ;

%%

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