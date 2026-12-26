# SoCLiteXBR
Um System-on-Chip (SoC) idealizado, simulado e confeccionado para processamento de imagem bidimensional.

## Pipeline de Hardware (LiteX / Migen)

Arquitetura do SoC de simulação em `soc.py` com os módulos de `filtros.py` (`FiltroSuavCompleto`, `FiltroCompletodeSobel` e `FiltroSobelWrapper`).

### Suavização Gaussiana (Kernel 3×3 / 16)
![Suavização por filtro gaussiano](suavizacao_gaussiano.jpeg)     

### Detecção de Bordas Sobel (Pós-Gaussiano)
![Detecção de bordas Sobel pós-blur](deteccao_de_bordas_sobel.jpeg)



