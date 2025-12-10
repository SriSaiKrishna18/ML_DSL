/*
 * ML-DSL Enhanced Compiler Header
 * Complete multi-pass compiler with semantic analysis and optimization
 */

#ifndef ML_DSL_H
#define ML_DSL_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// ============================================================================
// PHASE 1: LEXICAL & SYNTAX ANALYSIS (Already implemented in Flex/Bison)
// ============================================================================

// ============================================================================
// PHASE 2: SEMANTIC ANALYSIS - Symbol Table
// ============================================================================

#define MAX_SCOPE_DEPTH 10
#define HASH_SIZE 100


// typedef struct Token {
//     char *type;
//     char *value;
//     int line;
//     int column;
//     struct Token *next;
// } Token;

// typedef struct TokenList {
//     Token *head;
//     Token *tail;
//     int count;
// } TokenList;

// // Parse tree node
// typedef struct ParseTreeNode {
//     char *name;
//     char *type;
//     int line;
//     struct ParseTreeNode *children[10];
//     int child_count;
// } ParseTreeNode;


typedef enum {
    SYM_DATASET,
    SYM_MODEL,
    SYM_METRIC,
    SYM_HYPERPARAMETER,
    SYM_VARIABLE
} SymbolType;

typedef struct Symbol {
    char *name;
    SymbolType type;
    char *data_type;  // For type checking
    int defined;
    int used;
    int line_number;
    void *value;
    struct Symbol *next;
} Symbol;

typedef struct SymbolTable {
    Symbol *table[HASH_SIZE];
    int scope_level;
} SymbolTable;



// TokenList* create_token_list();
// void add_token(TokenList *list, const char *type, const char *value, int line, int column);
// void print_token_list(TokenList *list);
// ParseTreeNode* create_parse_tree_node(const char *name, const char *type, int line);
// void print_parse_tree(ParseTreeNode *node, int depth);
// void free_parse_tree(ParseTreeNode *node);





// Symbol table functions
SymbolTable* create_symbol_table();
unsigned int hash(const char *str);
void insert_symbol(SymbolTable *st, const char *name, SymbolType type, int line);
Symbol* lookup_symbol(SymbolTable *st, const char *name);
void print_symbol_table(SymbolTable *st);
void check_unused_symbols(SymbolTable *st);

// ============================================================================
// PHASE 3: INTERMEDIATE REPRESENTATION (Three-Address Code)
// ============================================================================

typedef enum {
    IR_LOAD_DATA,
    IR_SPLIT_DATA,
    IR_CREATE_MODEL,
    IR_TRAIN_MODEL,
    IR_PREDICT,
    IR_EVALUATE,
    IR_SAVE_MODEL,
    IR_OPTIMIZE,
    IR_CROSS_VALIDATE,
    IR_COMPARE_MODELS,
    IR_VISUALIZE,
    IR_ASSIGN,
    IR_NOP
} IROpcode;

typedef struct IRInstruction {
    IROpcode opcode;
    char *arg1;
    char *arg2;
    char *result;
    int line_number;
    struct IRInstruction *next;
} IRInstruction;

typedef struct IRCode {
    IRInstruction *head;
    IRInstruction *tail;
    int instruction_count;
} IRCode;

// IR functions
IRCode* create_ir_code();
void add_ir_instruction(IRCode *ir, IROpcode op, const char *arg1, 
                       const char *arg2, const char *result, int line);
void print_ir_code(IRCode *ir);
void free_ir_code(IRCode *ir);

// ============================================================================
// PHASE 4: OPTIMIZATION
// ============================================================================

typedef struct OptimizationStats {
    int dead_code_removed;
    int constants_folded;
    int redundant_loads_eliminated;
} OptimizationStats;

// Optimization functions
void optimize_ir(IRCode *ir, OptimizationStats *stats);
void dead_code_elimination(IRCode *ir, OptimizationStats *stats);
void constant_folding(IRCode *ir, OptimizationStats *stats);
void print_optimization_stats(OptimizationStats *stats);

// ============================================================================
// PHASE 5: CODE GENERATION
// ============================================================================

// Enhanced configuration structure
typedef struct {
    char *dataset_path;
    char *model_type;
    char *metric;
    char *deploy_name;
    int train;
    int evaluate;
    int deploy;
    double test_size;
    int random_state;
    int test_size_set;     
    int random_state_set;
    
    // NEW: Advanced features
    int cross_validate;
    int cv_folds;
    int cv_folds_set;
    int hyperparameter_tuning;
    int compare_models;
    char **model_list;
    int model_count;
    int generate_visualizations;
    int docker_deploy;
    
    // NEW: Hyperparameters
    int has_hyperparams;
    char **hyperparam_names;
    char **hyperparam_values;
    int hyperparam_count;
    
    // Feature selection
    int has_features;
    char **feature_names;
    int feature_count;
    char *target_column;
    
} PipelineConfig;

// Code generation functions
void init_config(PipelineConfig *config);
void generate_python_code(PipelineConfig *config, IRCode *ir, FILE *output);
void generate_imports(PipelineConfig *config, FILE *output);
void generate_data_loading(PipelineConfig *config, FILE *output);
void generate_model_training(PipelineConfig *config, FILE *output);
void generate_evaluation(PipelineConfig *config, FILE *output);
void generate_deployment(PipelineConfig *config, FILE *output);
void generate_cross_validation(PipelineConfig *config, FILE *output);
void generate_hyperparameter_tuning(PipelineConfig *config, FILE *output);
void generate_model_comparison(PipelineConfig *config, FILE *output);
void generate_visualizations(PipelineConfig *config, FILE *output);
void generate_docker_files(PipelineConfig *config);

// Helper functions
const char* get_model_import(const char *model_type);
const char* get_model_class(const char *model_type);
const char* get_metric_import(const char *metric);

// ============================================================================
// ERROR HANDLING & DIAGNOSTICS
// ============================================================================

typedef enum {
    ERR_SYNTAX,
    ERR_SEMANTIC,
    ERR_TYPE,
    ERR_UNDEFINED_SYMBOL,
    ERR_REDEFINITION,
    WARN_UNUSED,
    WARN_DEPRECATED
} ErrorType;

void report_error(ErrorType type, int line, const char *message);
void report_warning(ErrorType type, int line, const char *message);

// ============================================================================
// GLOBAL STATE
// ============================================================================

extern SymbolTable *global_symbol_table;
extern IRCode *global_ir_code;
extern PipelineConfig global_config;
extern int error_count;
extern int warning_count;

#endif // ML_DSL_H