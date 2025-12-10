#!/usr/bin/env python3
"""
Flask Backend Server for ML-DSL Compiler
Bridges the HTML frontend with the C compiler
"""

from flask import Flask, request, jsonify, send_from_directory
from flask_cors import CORS
import subprocess
import os
import tempfile
import json
import re

app = Flask(__name__)
CORS(app)  # Enable CORS for browser requests

# Path to your compiled C compiler
COMPILER_PATH = os.path.abspath('./mldsl_compiler')

@app.route('/')
def index():
    """Serve the HTML interface"""
    return send_from_directory('.', 'ml-dsl-compiler.html')

@app.route('/compile', methods=['POST'])
def compile_dsl():
    """
    Receives DSL code from HTML, runs C compiler, returns results
    """
    try:
        # Get DSL code from request
        data = request.get_json()
        dsl_code = data.get('code', '')
        
        if not dsl_code.strip():
            return jsonify({'error': 'Empty DSL code'}), 400
        
        # Create temporary directory for compilation
        with tempfile.TemporaryDirectory() as tmpdir:
            # Write DSL code to temporary file
            input_file = os.path.join(tmpdir, 'input.mldsl')
            with open(input_file, 'w') as f:
                f.write(dsl_code)
            
            # Run the C compiler
            result = subprocess.run(
                [COMPILER_PATH, input_file],
                cwd=tmpdir,
                capture_output=True,
                text=True,
                timeout=10
            )
            
            # Capture compiler output (all phases)
            compiler_output = result.stdout
            compiler_errors = result.stderr
            
            # Read generated Python code
            output_py_path = os.path.join(tmpdir, 'output.py')
            python_code = ''
            if os.path.exists(output_py_path):
                with open(output_py_path, 'r') as f:
                    python_code = f.read()
            
            # Parse compiler output to extract phase information
            phases = parse_compiler_output(compiler_output)
            
            # Check for Dockerfile if docker deployment
            dockerfile = ''
            dockerfile_path = os.path.join(tmpdir, 'Dockerfile')
            if os.path.exists(dockerfile_path):
                with open(dockerfile_path, 'r') as f:
                    dockerfile = f.read()
            
            # Check for requirements.txt
            requirements = ''
            requirements_path = os.path.join(tmpdir, 'requirements.txt')
            if os.path.exists(requirements_path):
                with open(requirements_path, 'r') as f:
                    requirements = f.read()
            
            return jsonify({
                'success': result.returncode == 0,
                'python_code': python_code,
                'compiler_output': compiler_output,
                'compiler_errors': compiler_errors,
                'phases': phases,
                'dockerfile': dockerfile,
                'requirements': requirements,
                'return_code': result.returncode
            })
            
    except subprocess.TimeoutExpired:
        return jsonify({'error': 'Compilation timeout'}), 408
    except Exception as e:
        return jsonify({'error': str(e)}), 500


def parse_compiler_output(output):
    """
    Parse the compiler's stdout to extract phase information
    """
    phases = {
        'lexical': {'tokens': []},
        'syntax': {'parse_tree': ''},
        'semantic': {'symbols': []},
        'ir': {'instructions': []},
        'optimization': {'stats': {}},
        'codegen': {'complete': False}
    }
    
    # Extract symbol table
    symbol_pattern = r'(\S+)\s+(Dataset|Model|Metric|Hyperparam|Variable)\s+(\d+)'
    symbols = re.findall(symbol_pattern, output)
    phases['semantic']['symbols'] = [
        {'name': s[0], 'type': s[1], 'line': int(s[2])}
        for s in symbols
    ]
    
    # Extract IR instructions
    ir_pattern = r'(\d+)\s+(LOAD_DATA|SPLIT_DATA|CREATE_MODEL|TRAIN_MODEL|PREDICT|EVALUATE|SAVE_MODEL|OPTIMIZE|CROSS_VALIDATE|COMPARE_MODELS|VISUALIZE)\s+(\S+)\s+(\S+)\s+(\S+)'
    instructions = re.findall(ir_pattern, output)
    phases['ir']['instructions'] = [
        {
            'line': int(i[0]),
            'opcode': i[1],
            'arg1': i[2] if i[2] != '-' else None,
            'arg2': i[3] if i[3] != '-' else None,
            'result': i[4] if i[4] != '-' else None
        }
        for i in instructions
    ]
    
    # Extract optimization stats
    if 'Dead code removed:' in output:
        dead_match = re.search(r'Dead code removed:\s*(\d+)', output)
        const_match = re.search(r'Constants folded:\s*(\d+)', output)
        if dead_match:
            phases['optimization']['stats']['dead_code'] = int(dead_match.group(1))
        if const_match:
            phases['optimization']['stats']['constants_folded'] = int(const_match.group(1))
    
    # Check if compilation was successful
    if '✓ Compilation successful' in output or 'COMPILATION COMPLETE' in output:
        phases['codegen']['complete'] = True
    
    return phases


@app.route('/health', methods=['GET'])
def health():
    """Health check endpoint"""
    compiler_exists = os.path.exists(COMPILER_PATH)
    return jsonify({
        'status': 'ok' if compiler_exists else 'compiler_not_found',
        'compiler_path': COMPILER_PATH,
        'compiler_exists': compiler_exists
    })


if __name__ == '__main__':
    # Check if compiler exists
    if not os.path.exists(COMPILER_PATH):
        print(f"⚠️  Warning: Compiler not found at {COMPILER_PATH}")
        print(f"    Please run 'make' to build the compiler first!")
        print()
    
    print("=" * 60)
    print("    ML-DSL Compiler Web Server")
    print("=" * 60)
    print()
    print(f"Compiler: {COMPILER_PATH}")
    print(f"Server:   http://localhost:5000")
    print()
    print("Press Ctrl+C to stop")
    print()
    
    app.run(debug=True, host='0.0.0.0', port=5000)