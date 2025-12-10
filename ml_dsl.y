%{
/*
 * ML-DSL Enhanced Parser - FIXED VERSION
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "ml_dsl.h"

extern int yylex();
extern int yylineno;
extern FILE *yyin;
void yyerror(const char *s);

FILE *output_file;
PipelineConfig config;
SymbolTable *symbol_table;
IRCode *ir_code;
int error_count = 0;
int warning_count = 0;
%}

%union {
    char *str;
    int num;
    double fnum;
}

/* Declare ALL tokens - THIS IS CRITICAL */
%token DATASET MODEL TRAIN EVALUATE DEPLOY TEST_SIZE RANDOM_STATE
%token CROSS_VALIDATE FOLDS OPTIMIZE COMPARE_MODELS VISUALIZE DOCKER
%token FEATURES TARGET PREPROCESS NORMALIZE STANDARD MINMAX
%token <str> MODEL_TYPE METRIC STRING IDENTIFIER VISUALIZATION
%token <num> NUMBER
%token <fnum> FLOAT
%token SEMICOLON EQUALS COLON COMMA LBRACE RBRACE LBRACKET RBRACKET

%%

pipeline: statements {
        check_unused_symbols(symbol_table);
        
        OptimizationStats opt_stats = {0};
        optimize_ir(ir_code, &opt_stats);
        print_optimization_stats(&opt_stats);
        
        generate_python_code(&config, ir_code, output_file);
        
        if (error_count == 0) {
            printf("✓ Compilation successful!\n");
            printf("  Errors: %d, Warnings: %d\n", error_count, warning_count);
        }
    }
    ;

statements: 
    | statements statement
    ;

statement:
      dataset_stmt
    | model_stmt
    | train_stmt
    | evaluate_stmt
    | deploy_stmt
    | config_stmt
    | cross_validate_stmt
    | optimize_stmt
    | compare_stmt
    | visualize_stmt
    | features_stmt
    | preprocess_stmt
    ;

dataset_stmt: DATASET STRING SEMICOLON {
        config.dataset_path = strdup($2);
        insert_symbol(symbol_table, $2, SYM_DATASET, yylineno);
        add_ir_instruction(ir_code, IR_LOAD_DATA, $2, NULL, "df", yylineno);
        printf("✓ Dataset: %s\n", config.dataset_path);
    }
    ;

model_stmt: MODEL MODEL_TYPE SEMICOLON {
        config.model_type = strdup($2);
        insert_symbol(symbol_table, $2, SYM_MODEL, yylineno);
        add_ir_instruction(ir_code, IR_CREATE_MODEL, $2, NULL, "model", yylineno);
        printf("✓ Model: %s\n", config.model_type);
    }
    ;

train_stmt: TRAIN SEMICOLON {
        config.train = 1;
        add_ir_instruction(ir_code, IR_TRAIN_MODEL, "model", "X_train,y_train", NULL, yylineno);
        printf("✓ Training enabled\n");
    }
    ;

evaluate_stmt: EVALUATE METRIC SEMICOLON {
        config.evaluate = 1;
        config.metric = strdup($2);
        insert_symbol(symbol_table, $2, SYM_METRIC, yylineno);
        add_ir_instruction(ir_code, IR_EVALUATE, "model", $2, "score", yylineno);
        printf("✓ Evaluation metric: %s\n", config.metric);
    }
    ;

deploy_stmt: DEPLOY STRING SEMICOLON {
        config.deploy = 1;
        config.deploy_name = strdup($2);
        insert_symbol(symbol_table, $2, SYM_VARIABLE, yylineno);  
        add_ir_instruction(ir_code, IR_SAVE_MODEL, "model", $2, NULL, yylineno);
        printf("✓ Deployment: %s\n", config.deploy_name);
    }
    | DEPLOY DOCKER SEMICOLON {
        config.deploy = 1;
        config.docker_deploy = 1;
        printf("✓ Docker deployment enabled\n");
    }
    ;

config_stmt: TEST_SIZE EQUALS FLOAT SEMICOLON {
        config.test_size = $3;
        config.test_size_set = 1;
        
        insert_symbol(symbol_table, "test_size", SYM_HYPERPARAMETER, yylineno);
        add_ir_instruction(ir_code, IR_SPLIT_DATA, NULL, NULL, NULL, yylineno);
        printf("✓ Test size: %.2f\n", config.test_size);
    }
    | RANDOM_STATE EQUALS NUMBER SEMICOLON {
        config.random_state = $3;
        config.random_state_set = 1;
        
        insert_symbol(symbol_table, "random_state", SYM_HYPERPARAMETER, yylineno);
        printf("✓ Random state: %d\n", config.random_state);
    }
    ;

cross_validate_stmt: CROSS_VALIDATE NUMBER SEMICOLON {
        config.cross_validate = 1;
        config.cv_folds = $2;
        add_ir_instruction(ir_code, IR_CROSS_VALIDATE, NULL, NULL, NULL, yylineno);
        printf("✓ Cross-validation: %d folds\n", config.cv_folds);
    }
    ;

optimize_stmt: OPTIMIZE SEMICOLON {
        config.hyperparameter_tuning = 1;
        add_ir_instruction(ir_code, IR_OPTIMIZE, "model", NULL, "best_model", yylineno);
        printf("✓ Hyperparameter optimization enabled\n");
    }
    ;

compare_stmt: COMPARE_MODELS LBRACKET model_list RBRACKET SEMICOLON {
        config.compare_models = 1;
        add_ir_instruction(ir_code, IR_COMPARE_MODELS, NULL, NULL, "results", yylineno);
        printf("✓ Model comparison enabled\n");
    }
    ;

model_list: MODEL_TYPE {
        config.model_count = 1;
        config.model_list = malloc(sizeof(char*));
        config.model_list[0] = strdup($1);
    }
    | model_list COMMA MODEL_TYPE {
        config.model_count++;
        config.model_list = realloc(config.model_list, config.model_count * sizeof(char*));
        config.model_list[config.model_count-1] = strdup($3);
    }
    ;

visualize_stmt: VISUALIZE LBRACE visualization_list RBRACE SEMICOLON {
        config.generate_visualizations = 1;
        add_ir_instruction(ir_code, IR_VISUALIZE, NULL, NULL, NULL, yylineno);
        printf("✓ Visualizations enabled\n");
    }
    ;

visualization_list: VISUALIZATION
    | visualization_list SEMICOLON VISUALIZATION
    ;

features_stmt: FEATURES LBRACKET identifier_list RBRACKET SEMICOLON {
        config.has_features = 1;
        printf("✓ Feature selection enabled\n");
    }
    | TARGET IDENTIFIER SEMICOLON {
        config.target_column = strdup($2);
        printf("✓ Target column: %s\n", config.target_column);
    }
    ;

identifier_list: IDENTIFIER {
        config.feature_count = 1;
    }
    | identifier_list COMMA IDENTIFIER {
        config.feature_count++;
    }
    ;

preprocess_stmt: PREPROCESS LBRACE preprocess_options RBRACE SEMICOLON {
        printf("✓ Preprocessing configured\n");
    }
    ;

preprocess_options:
    | preprocess_options preprocess_option
    ;

preprocess_option: NORMALIZE STANDARD SEMICOLON {
        printf("  - Standard normalization\n");
    }
    | NORMALIZE MINMAX SEMICOLON {
        printf("  - MinMax normalization\n");
    }
    ;

%%

void yyerror(const char *s) {
    error_count++;
    report_error(ERR_SYNTAX, yylineno, s);
}

int main(int argc, char **argv) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <input.mldsl>\n", argv[0]);
        return 1;
    }

    printf("\n");
    printf("╔════════════════════════════════════════════════════════════╗\n");
    printf("║          ML-DSL Multi-Pass Optimizing Compiler            ║\n");
    printf("║   Lexical → Syntax → Semantic → IR → Optimize → CodeGen   ║\n");
    printf("╚════════════════════════════════════════════════════════════╝\n");
    printf("\n");

    init_config(&config);
    symbol_table = create_symbol_table();
    ir_code = create_ir_code();

    yyin = fopen(argv[1], "r");
    if (!yyin) {
        perror("Error opening input file");
        return 1;
    }

    output_file = fopen("output.py", "w");
    if (!output_file) {
        perror("Error opening output file");
        return 1;
    }

    printf("📄 Input file: %s\n\n", argv[1]);
    printf("════════════════ PHASE 1 & 2: PARSING ════════════════\n\n");

    yyparse();

    printf("\n════════════════ PHASE 3: SEMANTIC ANALYSIS ════════════════\n\n");
    print_symbol_table(symbol_table);

    printf("\n════════════════ PHASE 4: INTERMEDIATE CODE ════════════════\n\n");
    print_ir_code(ir_code);

    printf("\n════════════════ PHASE 5: CODE GENERATION ════════════════\n\n");
    
    if (config.docker_deploy) {
        generate_docker_files(&config);
    }

    fclose(yyin);
    fclose(output_file);
    free_ir_code(ir_code);
    
    printf("\n╔════════════════════════════════════════════════════════════╗\n");
    printf("║                  COMPILATION COMPLETE                      ║\n");
    printf("╚════════════════════════════════════════════════════════════╝\n");
    printf("\n✓ Generated files:\n");
    printf("  • output.py         - Python ML pipeline\n");
    if (config.docker_deploy) {
        printf("  • Dockerfile        - Docker container config\n");
        printf("  • requirements.txt  - Python dependencies\n");
    }
    printf("\n");

    return (error_count > 0) ? 1 : 0;
}