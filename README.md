# ML-DSL: Multi-Pass Optimizing Compiler for ML Pipelines

ML-DSL is a specialized domain-specific language and compiler designed to streamline the creation, optimization, and deployment of machine learning pipelines. By providing a high-level declarative syntax, it allows data scientists and engineers to define complex ML workflows that are automatically compiled into optimized Python code and containerized for deployment.

## Key Features

- **Multi-Pass Compilation**: Includes lexical analysis, syntax parsing, semantic analysis, intermediate representation (IR) generation, and optimization.
- **Intermediate Representation (IR)**: Uses a three-address code IR for decoupling the language syntax from the target code generation.
- **Semantic Analysis**: Robust symbol table management and type checking to ensure pipeline validity.
- **Optimization**: Built-in IR-level optimizations including dead code elimination and constant folding (extensible).
- **Code Generation**: Generates clean, production-ready Python code using industry-standard libraries like `scikit-learn`, `pandas`, and `numpy`.
- **Docker Support**: Automatically generates `Dockerfile` and `requirements.txt` for seamless containerization.
- **Web-Based GUI**: Interactive web interface for writing, compiling, and visualizing the compilation phases of ML-DSL code.

## Architecture

The project consists of three main components:

1.  **Core Compiler**: Written in C using **Flex** (lexer) and **Bison** (parser). It handles the heavy lifting of transforming DSL code into IR and then into Python.
2.  **Backend Server**: A **Flask** application that acts as a bridge between the web interface and the C compiler.
3.  **Frontend GUI**: A modern HTML/JavaScript interface that provides a user-friendly way to interact with the compiler.

## Getting Started

### Prerequisites

- GCC (C Compiler)
- Flex (Lexical Analyzer Generator)
- Bison (Parser Generator)
- Python 3.x
- Flask (for the web interface)
- Flask-CORS

### Building the Compiler

To build the `mldsl_compiler` executable, run:

```bash
make
```

### Running the Web Interface

1. Start the Flask backend:
   ```bash
   python3 app.py
   ```
2. Open `ml-dsl-compiler.html` in your web browser, or navigate to `http://localhost:5000` (if served by Flask).

## DSL Syntax & Usage

### Basic Example

```mldsl
dataset "data.csv";
model random_forest;
train;
evaluate accuracy;
visualize { confusion_matrix };
deploy "model_v1";
deploy docker;
```

### Supported Models

- `logistic_regression`
- `decision_tree`
- `random_forest`
- `svm`
- `knn`
- `gradient_boosting`
- `naive_bayes`
- `xgboost`

### Supported Metrics

- `accuracy`
- `precision`
- `recall`
- `f1_score` (or `f1`)
- `roc_auc`
- `confusion_matrix`

### Pipeline Configuration

You can fine-tune the pipeline with additional settings:

```mldsl
test_size = 0.25;
random_state = 42;
cross_validate 5;
optimize;
```

## CLI Usage

You can also use the compiler directly from the command line:

```bash
./mldsl_compiler <input.mldsl>
```

This will generate an `output.py` file in the current directory, along with a `Dockerfile` and `requirements.txt` if Docker deployment was enabled in the DSL.

## Project Structure

- `ml_dsl.l`: Flex lexical specification.
- `ml_dsl.y`: Bison grammar specification.
- `ml_dsl.h`: Main header file with data structures and function prototypes.
- `semantic.c`: Implementation of semantic analysis and IR management.
- `codegen.c`: Python and Docker code generation logic.
- `app.py`: Flask backend server.
- `ml-dsl-compiler.html`: Frontend GUI.
- `Makefile`: Build instructions for the compiler.
