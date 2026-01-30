# Cub3D - Raycasting Engine 🎮

## 📄 Descripción
**Cub3D** es un proyecto de la escuela 42 que consiste en crear un motor de renderizado "pseudo-3D" utilizando la técnica de **Raycasting**. El objetivo es explorar los fundamentos de la computación gráfica, el manejo de eventos y las matemáticas aplicadas a la trigonometría sin utilizar motores gráficos modernos.

Inspirado en el clásico *Wolfenstein 3D*, este motor transforma un mapa bidimensional en una representación tridimensional en tiempo real.

---

## 🛠️ Especificaciones Técnicas

### 🏗️ El Algoritmo: Raycasting (DDA)
El motor utiliza el algoritmo **DDA (Digital Differential Analysis)** para calcular la colisión de los rayos con las paredes. En lugar de comprobar cada píxel, el algoritmo salta entre las líneas de la cuadrícula del mapa, lo que garantiza un rendimiento óptimo.

* **Evitar la distorsión:** Para evitar el efecto "ojo de pez" (donde las paredes parecen curvas), calculamos la distancia perpendicular al plano de la cámara en lugar de la distancia euclidiana:
    $$dist = \text{perpWallDist} \times \cos(\theta)$$

### 🎨 Gráficos y Memoria
* **MiniLibX:** Uso de la librería gráfica de 42 para la gestión de ventanas y buffers de imagen.
* **Texturizado:** Mapeo de texturas `.xpm` píxel a píxel sobre las superficies verticales.
* **Double Buffering:** Para evitar el parpadeo (*flickering*), renderizamos primero toda la imagen en un buffer de memoria y luego la volcamos a la ventana de una sola vez.

---

## 🚀 Características
- [x] Movimiento fluido (WASD + Flechas de rotación).
- [x] Renderizado de texturas diferenciado por orientación (Norte, Sur, Este, Oeste).
- [x] Colores de techo y suelo configurables.
- [x] Sistema de colisiones para evitar atravesar paredes.
- [x] Gestión rigurosa de errores de parsing (mapas no cerrados, caracteres inválidos, rutas corruptas).

---

## 📁 Estructura del Archivo `.cub`
El programa acepta un archivo de configuración con el siguiente formato:
NO ./path_to_the_north_texture.xpm
SO ./path_to_the_south_texture.xpm
WE ./path_to_the_west_texture.xpm
EA ./path_to_the_east_texture.xpm

F 220,100,0

C 225,30,0

1111111

100101

101001

1111111


---

## 🔧 Instalación y Uso

1. **Clonar el repositorio:**
   ```bash
   git clone [https://github.com/tu_usuario/cub3d.git](https://github.com/tu_usuario/cub3d.git)
   cd cub3d
2. **Compilar el proyecto:**
   ```bash
   make
3. **Ejecutar un mapa:**
   ```bash
   ./cub3D maps/mapa_ejemplo.cub

---

## 🕹️ Controles

**Tecla,Acción**

W --> Moverse hacia adelante

S --> Moverse hacia atrás

A --> Desplazamiento lateral izquierdo

D --> Desplazamiento lateral derecho

← / → -->Rotar la cámara

ESC --> Cerrar el juego de forma segura
