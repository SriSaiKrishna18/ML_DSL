%{
/*
 * ML-DSL Enhanced Lexical Analyzer
 * Extended with tokens for advanced features
 */
#include <stdio.h>
#include <string.h>
#include "ml_dsl.tab.h"

extern int yylineno;
%}

%option yylineno

%%

[ \t]+                  { /* Skip whitespace */ }
\n                      { /* Track line numbers */ }
"//".*                  { /* Skip single-line comments */ }

"dataset"               { return DATASET; }
"model"                 { return MODEL; }
"train"                 { return TRAIN; }
"evaluate"              { return EVALUATE; }
"deploy"                { return DEPLOY; }
"test_size"             { return TEST_SIZE; }
"random_state"          { return RANDOM_STATE; }

"cross_validate"        { return CROSS_VALIDATE; }
"folds"                 { return FOLDS; }
"optimize"              { return OPTIMIZE; }
"compare_models"        { return COMPARE_MODELS; }
"visualize"             { return VISUALIZE; }
"docker"                { return DOCKER; }

"features"              { return FEATURES; }
"target"                { return TARGET; }
"preprocess"            { return PREPROCESS; }
"normalize"             { return NORMALIZE; }
"standard"              { return STANDARD; }
"minmax"                { return MINMAX; }

"logistic_regression"   { yylval.str = strdup(yytext); return MODEL_TYPE; }
"decision_tree"         { yylval.str = strdup(yytext); return MODEL_TYPE; }
"random_forest"         { yylval.str = strdup(yytext); return MODEL_TYPE; }
"svm"                   { yylval.str = strdup(yytext); return MODEL_TYPE; }
"knn"                   { yylval.str = strdup(yytext); return MODEL_TYPE; }
"neural_network"        { yylval.str = strdup(yytext); return MODEL_TYPE; }
"gradient_boosting"     { yylval.str = strdup(yytext); return MODEL_TYPE; }
"naive_bayes"           { yylval.str = strdup(yytext); return MODEL_TYPE; }

"accuracy"              { yylval.str = strdup(yytext); return METRIC; }
"precision"             { yylval.str = strdup(yytext); return METRIC; }
"recall"                { yylval.str = strdup(yytext); return METRIC; }
"f1_score"              { yylval.str = strdup(yytext); return METRIC; }

"confusion_matrix"      { yylval.str = strdup(yytext); return VISUALIZATION; }
"roc_curve"             { yylval.str = strdup(yytext); return VISUALIZATION; }
"feature_importance"    { yylval.str = strdup(yytext); return VISUALIZATION; }

[0-9]+                  { yylval.num = atoi(yytext); return NUMBER; }
[0-9]+"."[0-9]+         { yylval.fnum = atof(yytext); return FLOAT; }

\"[^\"]*\"              { 
                          yytext[strlen(yytext)-1] = '\0';
                          yylval.str = strdup(yytext+1);
                          return STRING; 
                        }

[a-zA-Z_][a-zA-Z0-9_]*  { yylval.str = strdup(yytext); return IDENTIFIER; }

";"                     { return SEMICOLON; }
"="                     { return EQUALS; }
":"                     { return COLON; }
","                     { return COMMA; }
"{"                     { return LBRACE; }
"}"                     { return RBRACE; }
"["                     { return LBRACKET; }
"]"                     { return RBRACKET; }

.                       { printf("Lexical error: unexpected character '%s' at line %d\n", yytext, yylineno); }

%%

int yywrap() {
    return 1;
}