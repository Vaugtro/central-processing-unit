import os
import subprocess
import re

def get_makefile_config():
    """Extrai CC, CFLAGS e TARGET do Makefile"""
    config = {"CC": "gcc", "CFLAGS": "-g -Wall -Iinclude", "TARGET": "simulador"}
    
    if os.path.exists("Makefile"):
        with open("Makefile", "r") as f:
            content = f.read()
            # Extrai valores como CC = gcc
            cc_match = re.search(r"CC\s*=\s*(.*)", content)
            if cc_match: config["CC"] = cc_match.group(1).strip()
            
            cflags_match = re.search(r"CFLAGS\s*=\s*(.*)", content)
            if cflags_match: config["CFLAGS"] = cflags_match.group(1).strip()
            
            target_match = re.search(r"TARGET\s*=\s*(.*)", content)
            if target_match: config["TARGET"] = target_match.group(1).strip()
            
    return config

def build():
    config = get_makefile_config()
    
    # Lista todos os arquivos .c recursivamente (equivalente ao 'shell find' do Makefile)
    sources = []
    for root, _, files in os.walk("src"):
        for file in files:
            if file.endswith(".c"):
                sources.append(os.path.join(root, file))
    
    if not sources:
        print("Erro: Nenhum arquivo .c encontrado na pasta src/")
        return

    # Constrói o comando: gcc -g -Wall -Iinclude src/main.c src/cpu/opcode.c ... -o simulador
    command = [config["CC"]] + config["CFLAGS"].split() + sources + ["-o", config["TARGET"]]

    print("--- Compilando via Python ---")
    print(f"Comando: {' '.join(command)}\n")

    try:
        subprocess.run(command, check=True)
        print("Build concluído com sucesso!")
    except subprocess.CalledProcessError as e:
        print(f"Erro na compilação: {e}")

if __name__ == "__main__":
    build()