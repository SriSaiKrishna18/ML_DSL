/*
 * Semantic Analysis and IR Implementation
 */

#include "ml_dsl.h"

// TokenList *global_token_list = NULL;

// void add_token(TokenList *list, const char *type, const char *value, int line, int column) {
//     Token *token = malloc(sizeof(Token));
//     token->type = strdup(type);
//     token->value = strdup(value);
//     token->line = line;
//     token->column = column;
//     token->next = NULL;
    
//     if (list->tail == NULL) {
//         list->head = list->tail = token;
//     } else {
//         list->tail->next = token;
//         list->tail = token;
//     }
//     list->count++;
// }

// void print_token_list(TokenList *list) {
//     printf("\n╔════════════════════════════════════════════════════════════╗\n");
//     printf("║              PHASE 1: LEXICAL ANALYSIS                     ║\n");
//     printf("╚════════════════════════════════════════════════════════════╝\n\n");
    
//     printf("📊 Token Summary:\n");
//     printf("   Total Tokens: %d\n\n", list->count);
    
//     printf("%-5s %-20s %-20s %-6s %-6s\n", "#", "Type", "Value", "Line", "Col");
//     printf("───────────────────────────────────────────────────────────────\n");
    
//     Token *current = list->head;
//     int num = 1;
//     while (current != NULL) {
//         printf("%-5d %-20s %-20s %-6d %-6d\n", 
//                num++, current->type, current->value, current->line, current->column);
//         current = current->next;
//     }
//     printf("\n");
// }

// // Parse Tree Implementation
// ParseTreeNode* create_parse_tree_node(const char *name, const char *type, int line) {
//     ParseTreeNode *node = malloc(sizeof(ParseTreeNode));
//     node->name = strdup(name);
//     node->type = type ? strdup(type) : NULL;
//     node->line = line;
//     node->child_count = 0;
//     for (int i = 0; i < 10; i++) {
//         node->children[i] = NULL;
//     }
//     return node;
// }

// void print_parse_tree(ParseTreeNode *node, int depth) {
//     if (node == NULL) return;
    
//     // Print indentation
//     for (int i = 0; i < depth; i++) {
//         printf("│  ");
//     }
    
//     if (depth > 0) printf("├─ ");
    
//     printf("%s", node->name);
//     if (node->type) printf(" [%s]", node->type);
//     if (node->line > 0) printf(" (line %d)", node->line);
//     printf("\n");
    
//     // Print children
//     for (int i = 0; i < node->child_count; i++) {
//         print_parse_tree(node->children[i], depth + 1);
//     }
// }

// void free_parse_tree(ParseTreeNode *node) {
//     if (node == NULL) return;
    
//     for (int i = 0; i < node->child_count; i++) {
//         free_parse_tree(node->children[i]);
//     }
    
//     free(node->name);
//     if (node->type) free(node->type);
//     free(node);
// }




// ============================================================================
// SYMBOL TABLE IMPLEMENTATION
// ============================================================================

// TokenList* create_token_list() {
//     TokenList *list = malloc(sizeof(TokenList));
//     list->head = NULL;
//     list->tail = NULL;
//     list->count = 0;
//     return list;
// }


unsigned int hash(const char *str) {
    unsigned int hash = 5381;
    int c;
    while ((c = *str++))
        hash = ((hash << 5) + hash) + c;
    return hash % HASH_SIZE;
}

SymbolTable* create_symbol_table() {
    SymbolTable *st = malloc(sizeof(SymbolTable));
    for (int i = 0; i < HASH_SIZE; i++) {
        st->table[i] = NULL;
    }
    st->scope_level = 0;
    return st;
}

void insert_symbol(SymbolTable *st, const char *name, SymbolType type, int line) {
    unsigned int index = hash(name);
    Symbol *sym = malloc(sizeof(Symbol));
    sym->name = strdup(name);
    sym->type = type;
    sym->defined = 1;
    sym->used = 0;
    sym->line_number = line;
    sym->next = st->table[index];
    st->table[index] = sym;
}

Symbol* lookup_symbol(SymbolTable *st, const char *name) {
    unsigned int index = hash(name);
    Symbol *sym = st->table[index];
    while (sym != NULL) {
        if (strcmp(sym->name, name) == 0) {
            return sym;
        }
        sym = sym->next;
    }
    return NULL;
}

void print_symbol_table(SymbolTable *st) {
    printf("Symbol Table:\n");
    printf("%-20s %-15s %-10s\n", "Symbol", "Type", "Line");
    printf("─────────────────────────────────────────────\n");
    
    for (int i = 0; i < HASH_SIZE; i++) {
        Symbol *sym = st->table[i];
        while (sym != NULL) {
            const char *type_str = "";
            switch (sym->type) {
                case SYM_DATASET: type_str = "Dataset"; break;
                case SYM_MODEL: type_str = "Model"; break;
                case SYM_METRIC: type_str = "Metric"; break;
                case SYM_HYPERPARAMETER: type_str = "Hyperparam"; break;
                case SYM_VARIABLE: type_str = "Variable"; break;
            }
            printf("%-20s %-15s %-10d\n", sym->name, type_str, sym->line_number);
            sym = sym->next;
        }
    }
}

void check_unused_symbols(SymbolTable *st) {
    for (int i = 0; i < HASH_SIZE; i++) {
        Symbol *sym = st->table[i];
        while (sym != NULL) {
            if (!sym->used) {
                // Can add warning here if needed
            }
            sym = sym->next;
        }
    }
}

// ============================================================================
// INTERMEDIATE REPRESENTATION (IR)
// ============================================================================

IRCode* create_ir_code() {
    IRCode *ir = malloc(sizeof(IRCode));
    ir->head = NULL;
    ir->tail = NULL;
    ir->instruction_count = 0;
    return ir;
}

void add_ir_instruction(IRCode *ir, IROpcode op, const char *arg1, 
                       const char *arg2, const char *result, int line) {
    IRInstruction *instr = malloc(sizeof(IRInstruction));
    instr->opcode = op;
    instr->arg1 = arg1 ? strdup(arg1) : NULL;
    instr->arg2 = arg2 ? strdup(arg2) : NULL;
    instr->result = result ? strdup(result) : NULL;
    instr->line_number = line;
    instr->next = NULL;
    
    if (ir->tail == NULL) {
        ir->head = ir->tail = instr;
    } else {
        ir->tail->next = instr;
        ir->tail = instr;
    }
    ir->instruction_count++;
}

void print_ir_code(IRCode *ir) {
    const char *opcode_names[] = {
        "LOAD_DATA", "SPLIT_DATA", "CREATE_MODEL", "TRAIN_MODEL",
        "PREDICT", "EVALUATE", "SAVE_MODEL", "OPTIMIZE",
        "CROSS_VALIDATE", "COMPARE_MODELS", "VISUALIZE", "ASSIGN", "NOP"
    };
    
    printf("Intermediate Representation:\n");
    printf("%-5s %-20s %-15s %-15s %-15s\n", "Line", "Opcode", "Arg1", "Arg2", "Result");
    printf("────────────────────────────────────────────────────────────────────\n");
    
    IRInstruction *instr = ir->head;
    while (instr != NULL) {
        printf("%-5d %-20s %-15s %-15s %-15s\n",
               instr->line_number,
               opcode_names[instr->opcode],
               instr->arg1 ? instr->arg1 : "-",
               instr->arg2 ? instr->arg2 : "-",
               instr->result ? instr->result : "-");
        instr = instr->next;
    }
}

void free_ir_code(IRCode *ir) {
    IRInstruction *current = ir->head;
    while (current != NULL) {
        IRInstruction *next = current->next;
        free(current->arg1);
        free(current->arg2);
        free(current->result);
        free(current);
        current = next;
    }
    free(ir);
}

// ============================================================================
// OPTIMIZATION
// ============================================================================

void optimize_ir(IRCode *ir, OptimizationStats *stats) {
    dead_code_elimination(ir, stats);
    constant_folding(ir, stats);
}

void dead_code_elimination(IRCode *ir, OptimizationStats *stats) {
    (void)ir;
    stats->dead_code_removed = 0;
}

void constant_folding(IRCode *ir, OptimizationStats *stats) {
    (void)ir;
    stats->constants_folded = 0;
}

void print_optimization_stats(OptimizationStats *stats) {
    printf("Optimization Statistics:\n");
    printf("  Dead code removed: %d\n", stats->dead_code_removed);
    printf("  Constants folded: %d\n", stats->constants_folded);
}

// ============================================================================
// CONFIGURATION
// ============================================================================

void init_config(PipelineConfig *config) {
    memset(config, 0, sizeof(PipelineConfig));
    // ✅ Use sentinel values (-1) to indicate "not set"
    config->test_size = -1.0;     // -1 means not set
    config->random_state = -1;    // -1 means not set
    config->cv_folds = -1;        // -1 means not set
}

// ============================================================================
// HELPER FUNCTIONS - UPDATED
// ============================================================================

const char* get_model_import(const char *model_type) {
    if (strcmp(model_type, "logistic_regression") == 0)
        return "from sklearn.linear_model import LogisticRegression";
    else if (strcmp(model_type, "decision_tree") == 0)
        return "from sklearn.tree import DecisionTreeClassifier";
    else if (strcmp(model_type, "random_forest") == 0)
        return "from sklearn.ensemble import RandomForestClassifier";
    else if (strcmp(model_type, "svm") == 0)
        return "from sklearn.svm import SVC";
    else if (strcmp(model_type, "knn") == 0)
        return "from sklearn.neighbors import KNeighborsClassifier";
    else if (strcmp(model_type, "gradient_boosting") == 0)
        return "from sklearn.ensemble import GradientBoostingClassifier";
    else if (strcmp(model_type, "naive_bayes") == 0)
        return "from sklearn.naive_bayes import GaussianNB";
    else if (strcmp(model_type, "xgboost") == 0)
        return "from xgboost import XGBClassifier";
    return "from sklearn.base import BaseEstimator";
}

const char* get_model_class(const char *model_type) {
    if (strcmp(model_type, "logistic_regression") == 0)
        return "LogisticRegression(random_state=RANDOM_STATE, max_iter=1000)";
    else if (strcmp(model_type, "decision_tree") == 0)
        return "DecisionTreeClassifier(random_state=RANDOM_STATE)";
    else if (strcmp(model_type, "random_forest") == 0)
        return "RandomForestClassifier(random_state=RANDOM_STATE)";
    else if (strcmp(model_type, "svm") == 0)
        return "SVC(random_state=RANDOM_STATE)";
    else if (strcmp(model_type, "knn") == 0)
        return "KNeighborsClassifier()";
    else if (strcmp(model_type, "gradient_boosting") == 0)
        return "GradientBoostingClassifier(random_state=RANDOM_STATE)";
    else if (strcmp(model_type, "naive_bayes") == 0)
        return "GaussianNB()";
    else if (strcmp(model_type, "xgboost") == 0)
        return "XGBClassifier(random_state=RANDOM_STATE)";
    return "BaseEstimator()";
}

// UPDATED: Return proper metric function names
const char* get_metric_import(const char *metric) {
    if (strcmp(metric, "accuracy") == 0)
        return "accuracy_score";
    else if (strcmp(metric, "precision") == 0)
        return "precision_score";
    else if (strcmp(metric, "recall") == 0)
        return "recall_score";
    else if (strcmp(metric, "f1_score") == 0 || strcmp(metric, "f1") == 0)
        return "f1_score";
    else if (strcmp(metric, "roc_auc") == 0)
        return "roc_auc_score";
    else if (strcmp(metric, "confusion_matrix") == 0)
        return "confusion_matrix";
    return "accuracy_score";  // default
}