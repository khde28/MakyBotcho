
#pragma once

#include <SFML/Graphics.hpp>
#include <array>
#include <vector>
#include <string>
#include <cmath>
#include <algorithm>
#include "Pseudocode.h"

class Flowchart {
private:
// ========== VISTAS DEL ALGORITMO ==========

enum class Vista {
    Diagrama,
    Codigo
};

Vista vistaActual = Vista::Diagrama;

Pseudocode pseudocodigo;

sf::FloatRect areaTabDiagrama{
    20.f, 65.f, 370.f, 40.f
};

sf::FloatRect areaTabCodigo{
    410.f, 65.f, 370.f, 40.f
};

    enum class Tipo {
        Terminal,
        Proceso,
        Decision,
        Subproceso
    };

    struct Nodo {
        sf::Vector2f posicion;
        std::string texto;
        Tipo tipo;
        bool activo;
    };

    struct Conexion {
        int origen;
        int destino;
        std::string etiqueta;
        bool retorno;
    };

    sf::RenderWindow ventana;
    sf::Font fuente;

    std::vector<Nodo> nodos;
    std::vector<Conexion> conexiones;

    float desplazamiento = 0;
    float zoom = 1.0f;
    float altura = 0;

    bool fuenteCargada = false;

    int agregarNodo(
        float x, float y,
        const std::string& texto,
        Tipo tipo,
        bool activo = false
    ) {
        nodos.push_back({
            {x, y}, texto, tipo, activo
        });

        altura = std::max(altura, y + 100.f);

        return static_cast<int>(nodos.size()) - 1;
    }

    void conectar(
        int origen,
        int destino,
        const std::string& etiqueta = "",
        bool retorno = false
    ) {
        conexiones.push_back({
            origen, destino, etiqueta, retorno
        });
    }

    std::string nombreInstruccion(int codigo) {
        switch (codigo) {
            case 1: return "Avanzar";
            case 2: return "Girar derecha";
            case 3: return "Girar izquierda";
            case 4: return "Condicional";
            case 5: return "Funcion F1";
            case 6: return "Bucle";
            default: return "Instruccion";
        }
    }

    int recuperarCodigo(int codigo, int anterior) {
        return codigo == 7 ? anterior : codigo;
    }

    template <size_t N>
    int agregarBloque(
        const std::array<int, N>& bloque,
        int anterior,
        int origen,
        float x,
        float& y,
        const std::string& etiqueta,
        bool ejecutando
    ) {
        int ultimo = origen;
        std::string textoConexion = etiqueta;

        for (size_t i = 0; i < N; i++) {

            int codigo = recuperarCodigo(
                bloque[i], anterior
            );

            if (codigo == 0)
                break;

            if (codigo < 1 || codigo > 3)
                continue;

            int nuevo = agregarNodo(
                x, y,
                nombreInstruccion(codigo),
                Tipo::Proceso,
                ejecutando && bloque[i] == 7
            );

            conectar(ultimo, nuevo, textoConexion);

            ultimo = nuevo;
            textoConexion = "";
            y += 90;
        }

        return ultimo;
    }

    void dibujarTexto(
        const std::string& contenido,
        float x, float y,
        unsigned int tam,
        sf::Color color
    ) {
        sf::Text texto;
        texto.setFont(fuente);
        texto.setString(contenido);
        texto.setCharacterSize(tam);
        texto.setFillColor(color);

        sf::FloatRect limites = texto.getLocalBounds();

        texto.setOrigin(
            limites.left + limites.width / 2.f,
            limites.top + limites.height / 2.f
        );

        texto.setPosition(x, y);
        ventana.draw(texto);
    }

    void dibujarLinea(
        sf::Vector2f a,
        sf::Vector2f b
    ) {
        sf::Vertex linea[] = {
            sf::Vertex(a, sf::Color(130, 148, 170)),
            sf::Vertex(b, sf::Color(130, 148, 170))
        };

        ventana.draw(linea, 2, sf::Lines);
    }

    void dibujarFlecha(
        sf::Vector2f a,
        sf::Vector2f b
    ) {
        dibujarLinea(a, b);

        float angulo = std::atan2(
            b.y - a.y,
            b.x - a.x
        );

        const float longitud = 11.f;

        sf::ConvexShape punta(3);

        punta.setPoint(0, b);

        punta.setPoint(1, {
            b.x - longitud * std::cos(angulo - 0.45f),
            b.y - longitud * std::sin(angulo - 0.45f)
        });

        punta.setPoint(2, {
            b.x - longitud * std::cos(angulo + 0.45f),
            b.y - longitud * std::sin(angulo + 0.45f)
        });

        punta.setFillColor(sf::Color(130, 148, 170));

        ventana.draw(punta);
    }

    void dibujarConexion(const Conexion& conexion) {

        const Nodo& origen = nodos[conexion.origen];
        const Nodo& destino = nodos[conexion.destino];

        sf::Vector2f a = origen.posicion;
        sf::Vector2f b = destino.posicion;

        float altoA =
            origen.tipo == Tipo::Decision ? 35.f : 24.f;

        float altoB =
            destino.tipo == Tipo::Decision ? 35.f : 24.f;

        if (conexion.retorno) {

            float lateral = 55.f;

            sf::Vector2f inicio(a.x - 100.f, a.y);
            sf::Vector2f p1(lateral, a.y);
            sf::Vector2f p2(lateral, b.y);
            sf::Vector2f fin(b.x - 115.f, b.y);

            dibujarLinea(inicio, p1);
            dibujarLinea(p1, p2);
            dibujarFlecha(p2, fin);

            dibujarTexto(
                conexion.etiqueta,
                lateral + 40.f,
                (a.y + b.y) / 2.f,
                13,
                sf::Color(190, 205, 220)
            );

            return;
        }

        a.y += altoA;
        b.y -= altoB;

        float medio = (a.y + b.y) / 2.f;

        sf::Vector2f p1(a.x, medio);
        sf::Vector2f p2(b.x, medio);

        dibujarLinea(a, p1);
        dibujarLinea(p1, p2);
        dibujarFlecha(p2, b);

        if (!conexion.etiqueta.empty()) {
            dibujarTexto(
                conexion.etiqueta,
                (a.x + b.x) / 2.f + 20.f,
                medio - 12.f,
                14,
                sf::Color(210, 220, 235)
            );
        }
    }

    void dibujarNodo(const Nodo& nodo) {

        sf::Color relleno(37, 58, 85);
        sf::Color borde(86, 150, 235);

        if (nodo.tipo == Tipo::Terminal) {
            relleno = sf::Color(25, 85, 65);
            borde = sf::Color(70, 200, 140);
        }

        if (nodo.tipo == Tipo::Decision) {
            relleno = sf::Color(100, 76, 30);
            borde = sf::Color(240, 185, 65);
        }

        if (nodo.tipo == Tipo::Subproceso) {
            relleno = sf::Color(70, 45, 105);
            borde = sf::Color(175, 125, 240);
        }

        if (nodo.activo) {
            relleno = sf::Color(32, 125, 70);
            borde = sf::Color(100, 255, 150);
        }

        if (nodo.tipo == Tipo::Decision) {

            sf::ConvexShape rombo(4);

            rombo.setPoint(0, {0, -35});
            rombo.setPoint(1, {115, 0});
            rombo.setPoint(2, {0, 35});
            rombo.setPoint(3, {-115, 0});

            rombo.setPosition(nodo.posicion);
            rombo.setFillColor(relleno);
            rombo.setOutlineColor(borde);
            rombo.setOutlineThickness(
                nodo.activo ? 4.f : 2.f
            );

            ventana.draw(rombo);

        } else if (nodo.tipo == Tipo::Terminal) {

            sf::CircleShape ovalo(24.f, 60);

            ovalo.setOrigin(24.f, 24.f);
            ovalo.setScale(3.6f, 1.f);
            ovalo.setPosition(nodo.posicion);
            ovalo.setFillColor(relleno);
            ovalo.setOutlineColor(borde);
            ovalo.setOutlineThickness(1.f);

            ventana.draw(ovalo);

        } else {

            sf::RectangleShape rectangulo({200, 48});

            rectangulo.setOrigin(100, 24);
            rectangulo.setPosition(nodo.posicion);
            rectangulo.setFillColor(relleno);
            rectangulo.setOutlineColor(borde);

            rectangulo.setOutlineThickness(
                nodo.activo ? 4.f : 2.f
            );

            ventana.draw(rectangulo);

            if (nodo.tipo == Tipo::Subproceso) {

                float x = nodo.posicion.x;
                float y = nodo.posicion.y;

                dibujarLinea(
                    {x - 85, y - 24},
                    {x - 85, y + 24}
                );

                dibujarLinea(
                    {x + 85, y - 24},
                    {x + 85, y + 24}
                );
            }
        }

        dibujarTexto(
            nodo.texto,
            nodo.posicion.x,
            nodo.posicion.y,
            15,
            sf::Color::White
        );
    }

void dibujarPestanas() {

    bool diagramaActivo =
        vistaActual == Vista::Diagrama;

    sf::Color colorActivo(35, 75, 130);
    sf::Color colorInactivo(32, 45, 65);
    sf::Color bordeActivo(100, 170, 255);

    // Fondo de las pestanas
    sf::RectangleShape fondo({800.f, 60.f});

    fondo.setPosition(0.f, 60.f);
    fondo.setFillColor(sf::Color(19, 27, 42));

    ventana.draw(fondo);

    // Pestana diagrama
    sf::RectangleShape tabDiagrama({
        370.f, 40.f
    });

    tabDiagrama.setPosition(20.f, 65.f);

    tabDiagrama.setFillColor(
        diagramaActivo
            ? colorActivo
            : colorInactivo
    );

    tabDiagrama.setOutlineThickness(1.f);

    tabDiagrama.setOutlineColor(
        diagramaActivo
            ? bordeActivo
            : colorInactivo
    );

    ventana.draw(tabDiagrama);

    // Pestana pseudocodigo
    sf::RectangleShape tabCodigo({
        370.f, 40.f
    });

    tabCodigo.setPosition(410.f, 65.f);

    tabCodigo.setFillColor(
        !diagramaActivo
            ? colorActivo
            : colorInactivo
    );

    tabCodigo.setOutlineThickness(1.f);

    tabCodigo.setOutlineColor(
        !diagramaActivo
            ? bordeActivo
            : colorInactivo
    );

    ventana.draw(tabCodigo);

    // Textos
    dibujarTexto(
        "DIAGRAMA DE FLUJO",
        205.f,
        85.f,
        15,
        sf::Color::White
    );

    dibujarTexto(
        "PSEUDOCODIGO",
        595.f,
        85.f,
        15,
        sf::Color::White
    );
}


public:

    bool estaAbierta() const {
        return ventana.isOpen();
    }

    void cerrar() {
        ventana.close();
    }

    void alternar() {

        if (ventana.isOpen()) {
            ventana.close();
            return;
        }

        if (!fuenteCargada) {
            fuenteCargada =
                fuente.loadFromFile("assets/ARIAL.TTF");
        }

        if (!fuenteCargada)
            return;

        ventana.create(
    sf::VideoMode(800, 750),
    "MakiGame - Visualizador de algoritmos",
    sf::Style::Titlebar | sf::Style::Close
);

vistaActual = Vista::Diagrama;
pseudocodigo.reiniciarVista();

        ventana.setPosition({150, 80});
        desplazamiento = 0;
        zoom = 1.f;
    }

    
void procesarEventos() {

    if (!ventana.isOpen())
        return;

    sf::Event evento;

    while (ventana.pollEvent(evento)) {

        // Cerrar ventana
        if (evento.type == sf::Event::Closed) {
            ventana.close();
            return;
        }

        // Controles generales
        if (evento.type == sf::Event::KeyPressed) {

            if (
                evento.key.code == sf::Keyboard::Escape ||
                evento.key.code == sf::Keyboard::F2
            ) {
                ventana.close();
                return;
            }

            // Cambiar de vista con TAB
            if (evento.key.code == sf::Keyboard::Tab) {

                vistaActual =
                    vistaActual == Vista::Diagrama
                    ? Vista::Codigo
                    : Vista::Diagrama;

                continue;
            }
        }

        // Seleccionar pestana con el mouse
        if (
            evento.type ==
            sf::Event::MouseButtonPressed
        ) {

            if (
                evento.mouseButton.button ==
                sf::Mouse::Left
            ) {

                sf::Vector2f posicion =
                    ventana.mapPixelToCoords(
                        sf::Vector2i(
                            evento.mouseButton.x,
                            evento.mouseButton.y
                        ),
                        ventana.getDefaultView()
                    );

                if (
                    areaTabDiagrama.contains(posicion)
                ) {
                    vistaActual = Vista::Diagrama;
                    continue;
                }

                if (
                    areaTabCodigo.contains(posicion)
                ) {
                    vistaActual = Vista::Codigo;
                    continue;
                }
            }
        }

        // Eventos exclusivos del pseudocodigo
        if (vistaActual == Vista::Codigo) {

            pseudocodigo.procesarEvento(evento);

            continue;
        }

        // Eventos exclusivos del diagrama
        if (evento.type == sf::Event::KeyPressed) {

            if (evento.key.code == sf::Keyboard::Up)
                desplazamiento -= 80.f;

            if (evento.key.code == sf::Keyboard::Down)
                desplazamiento += 80.f;

            if (evento.key.code == sf::Keyboard::Add)
                zoom = std::max(
                    0.5f,
                    zoom - 0.1f
                );

            if (
                evento.key.code ==
                sf::Keyboard::Subtract
            )
                zoom = std::min(
                    2.5f,
                    zoom + 0.1f
                );

            if (evento.key.code == sf::Keyboard::Home) {

                desplazamiento = 0.f;
                zoom = 1.f;
            }
        }

        if (
            evento.type ==
            sf::Event::MouseWheelScrolled
        ) {

            desplazamiento -=
                evento.mouseWheelScroll.delta * 75.f;
        }
    }
}


    template <
        size_t M, size_t F, size_t B,
        size_t I, size_t E
    >
    void generar(
        const std::array<int, M>& principal,
        const std::array<int, F>& funcion,
        const std::array<int, B>& bucle,
        const std::array<int, I>& bloqueIf,
        const std::array<int, E>& bloqueElse,
        int repeticiones,
        bool ejecutando,
        int lastMain,
        int lastF1,
        int lastBucle,
        int lastIf,
        int lastElse
    ) {
        // Generar tambien el pseudocodigo
pseudocodigo.generar(
    principal,
    funcion,
    bucle,
    bloqueIf,
    bloqueElse,
    repeticiones,
    ejecutando,
    lastMain,
    lastF1,
    lastBucle,
    lastIf,
    lastElse
);
        nodos.clear();
        conexiones.clear();

        altura = 0;

        float x = 400.f;
        float y = 65.f;

        int ultimo = agregarNodo(
            x, y, "Inicio", Tipo::Terminal
        );

        y += 90;

        for (size_t i = 0; i < M; i++) {

            int codigo = recuperarCodigo(
                principal[i], lastMain
            );

            bool activo =
                ejecutando && principal[i] == 7;

            if (codigo == 0)
                break;

            // MOVIMIENTOS
            if (codigo >= 1 && codigo <= 3) {

                int nuevo = agregarNodo(
                    x, y,
                    nombreInstruccion(codigo),
                    Tipo::Proceso,
                    activo
                );

                conectar(ultimo, nuevo);
                ultimo = nuevo;
                y += 90;
            }

            // FUNCION F1
            else if (codigo == 5) {

                int llamada = agregarNodo(
                    x, y,
                    "Llamar F1",
                    Tipo::Subproceso,
                    activo
                );

                conectar(ultimo, llamada);
                y += 90;

                ultimo = agregarBloque(
                    funcion, lastF1,
                    llamada, x, y, "",
                    activo
                );

                int retorno = agregarNodo(
                    x, y,
                    "Retornar de F1",
                    Tipo::Subproceso
                );

                conectar(ultimo, retorno);

                ultimo = retorno;
                y += 90;
            }

            // BUCLE
            else if (codigo == 6) {

                int inicializar = agregarNodo(
                    x, y, "i = 0", Tipo::Proceso
                );

                conectar(ultimo, inicializar);
                y += 90;

                int decision = agregarNodo(
                    x, y,
                    "i < " + std::to_string(repeticiones) + "?",
                    Tipo::Decision,
                    activo
                );

                conectar(inicializar, decision);

                float yBucle = y + 100;

                int cuerpo = agregarBloque(
                    bucle, lastBucle,
                    decision, 250.f,
                    yBucle, "Si", activo
                );

                int incremento = agregarNodo(
                    250.f, yBucle,
                    "i = i + 1",
                    Tipo::Proceso
                );

                conectar(
                    cuerpo,
                    incremento,
                    cuerpo == decision ? "Si" : ""
                );

                conectar(
                    incremento,
                    decision,
                    "Repetir",
                    true
                );

                int salida = agregarNodo(
                    600.f, y + 100,
                    "Salir del bucle",
                    Tipo::Proceso
                );

                conectar(decision, salida, "No");

                y = yBucle + 100;

                int continuar = agregarNodo(
                    x, y,
                    "Continuar",
                    Tipo::Proceso
                );

                conectar(salida, continuar);

                ultimo = continuar;
                y += 90;
            }

            // CONDICIONAL IF / ELSE
            else if (codigo == 4) {

                int decision = agregarNodo(
                    x, y,
                    "Semaforo permite?",
                    Tipo::Decision,
                    activo
                );

                conectar(ultimo, decision);

                float yIf = y + 100;
                float yElse = y + 100;

                int finIf = agregarBloque(
                    bloqueIf, lastIf,
                    decision, 210.f,
                    yIf, "Si", activo
                );

                int finElse = agregarBloque(
                    bloqueElse, lastElse,
                    decision, 590.f,
                    yElse, "No", activo
                );

                y = std::max(yIf, yElse) + 20;

                int unionRamas = agregarNodo(
                    x, y,
                    "Continuar",
                    Tipo::Proceso
                );

                conectar(
                    finIf, unionRamas,
                    finIf == decision ? "Si" : ""
                );

                conectar(
                    finElse, unionRamas,
                    finElse == decision ? "No" : ""
                );

                ultimo = unionRamas;
                y += 90;
            }
        }

        int fin = agregarNodo(
            x, y, "Fin", Tipo::Terminal
        );

        conectar(ultimo, fin);
    }

    
void dibujar() {

    if (!ventana.isOpen() || !fuenteCargada)
        return;

    ventana.clear(sf::Color(19, 27, 42));

    // ==================================
    // VISTA DEL DIAGRAMA DE FLUJO
    // ==================================

    if (vistaActual == Vista::Diagrama) {

        float altoVista = 630.f * zoom;

        desplazamiento = std::max(
            0.f,
            std::min(
                desplazamiento,
                std::max(
                    0.f,
                    altura - altoVista
                )
            )
        );

        sf::View vista(
            sf::FloatRect(
                400.f - 400.f * zoom,
                desplazamiento,
                800.f * zoom,
                altoVista
            )
        );

        // Dejar espacio para las pestanas
        vista.setViewport(
            sf::FloatRect(
                0.f,
                0.16f,
                1.f,
                0.84f
            )
        );

        ventana.setView(vista);

        // Dibujar conexiones
        for (const auto& conexion : conexiones)
            dibujarConexion(conexion);

        // Dibujar nodos
        for (const auto& nodo : nodos)
            dibujarNodo(nodo);
    }

    // ==================================
    // VISTA DEL PSEUDOCODIGO
    // ==================================

    else {

        pseudocodigo.dibujar(
            ventana,
            fuente
        );
    }

    // ==================================
    // CABECERA GENERAL
    // ==================================

    ventana.setView(
        ventana.getDefaultView()
    );

    sf::RectangleShape cabecera({
        800.f,
        60.f
    });

    cabecera.setFillColor(
        sf::Color(27, 39, 58)
    );

    ventana.draw(cabecera);

    dibujarTexto(
        "MAKIGAME | VISUALIZADOR DE ALGORITMOS",
        400.f,
        18.f,
        18,
        sf::Color::White
    );

    dibujarTexto(
        "TAB: cambiar vista | Rueda: desplazar | F2: cerrar",
        400.f,
        43.f,
        13,
        sf::Color(165, 185, 210)
    );

    // Dibujar pestanas
    dibujarPestanas();

    ventana.display();
}

};
