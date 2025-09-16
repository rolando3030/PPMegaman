#include "file_management.h"
#include <string>
#include <spdlog/spdlog.h>
#include <tuple>
#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>
#include <random>
#include <nlohmann/json.hpp>
#include <vector>
#include <fstream>
#include <algorithm>

struct Megaman
{
    float posX;
    float posY;
    float velocidadX;
    float velocidadY;
    SDL_Texture* textura;
};

std::vector<Megaman> SpawnearMegamans(
    int cantidad, 
    SDL_Texture* textura,
    int winW,
    int winH,
    int spriteW,
    int spriteH)
{
    if (cantidad <= 0) cantidad = 1;

    std::random_device rd;
    std::mt19937 gen(rd());
    //VELOCIDAD ACA
    std::uniform_real_distribution<float> vel(-100.f, 100.f);
    std::uniform_real_distribution<float> rx(0.5f, std::max(0, winW - spriteW));
    std::uniform_real_distribution<float> ry(0.5f, std::max(0, winH - spriteH));

    std::vector<Megaman> v;
    v.reserve(cantidad);
    for (int i = 0; i < cantidad; ++i) {
        Megaman m;
        m.posX = rx(gen);
        m.posY = ry(gen);
        m.velocidadX = vel(gen);
        m.velocidadY = vel(gen);
        m.textura = textura;
        v.push_back(m);
    }
    return v;
}

int main()
{
    if (!SDL_Init(SDL_INIT_VIDEO)) {
        spdlog::error("Error inicializando SDL: {}", SDL_GetError());
        return -1;
    }



    SDL_Window* window = SDL_CreateWindow(
        "Ejercicio Inidiviadual 1" ,
        800,
        600,
        SDL_WINDOW_FULLSCREEN
    );

    if (window == nullptr)
    {
        spdlog::error("Error creando ventana SDL");
        //IMG_Quit();
        SDL_Quit();
        return -1;
    }

    SDL_Renderer* renderer = SDL_CreateRenderer(window, nullptr);

    if (renderer == nullptr)
    {
        spdlog::error("Error obteniendo renderer SDL");
        SDL_DestroyWindow(window);
        //IMG_Quit();
        SDL_Quit();
        return -1;
    }

    // --- Lee ./assets/data.json ---
    nlohmann::json cfg;
    {
        std::ifstream in("./assets/data.json");
        if (!in) {
            spdlog::error("No se pudo abrir ./assets/data.json");
            SDL_DestroyRenderer(renderer);
            SDL_DestroyWindow(window);
            //IMG_Quit();
            SDL_Quit();
            return -1;
        }
        in >> cfg;
    }

    int cantidad = cfg.value("cantidad", 1);
    std::string rutaImagen = cfg.value("ubicacion_imagen", "./assets/megaman.png");

    // --- Carga textura UNA sola vez ---
    SDL_Surface* surface = IMG_Load(rutaImagen.c_str());
    if (!surface) {
        spdlog::error("No se pudo cargar imagen '{}': {}", rutaImagen, SDL_GetError());
        SDL_DestroyRenderer(renderer);
        SDL_DestroyWindow(window);
        //IMG_Quit();
        SDL_Quit();
        return -1;
    }
    SDL_Texture* texture = SDL_CreateTextureFromSurface(renderer, surface);
    SDL_DestroySurface(surface);
    if (!texture) {
        spdlog::error("No se pudo crear textura: {}", SDL_GetError());
        SDL_DestroyRenderer(renderer);
        SDL_DestroyWindow(window);
        //IMG_Quit();
        SDL_Quit();
        return -1;
    }


    //TAMAÑO DE IMAGEN
    const int SPRITE_W = 30 * 6; // 180 px
    const int SPRITE_H = 34 * 6; // 204 px

    int winW = 0, winH = 0;
    SDL_GetWindowSize(window, &winW, &winH);

    // Spawnea la cantidad pedida
    auto megamans = SpawnearMegamans(cantidad, texture, winW, winH, SPRITE_W, SPRITE_H);

    auto now  = SDL_GetPerformanceCounter();
    auto last = now;
    const double freq = (double)SDL_GetPerformanceFrequency();

    // Definir FPS y el tiempo por frame
    const int FPS = 60;
    const int frameDelay = 1000 / FPS; // 33.33 ms por frame

    uint64_t frameStart = SDL_GetPerformanceCounter();

    bool isRunning = true;
    
    while (isRunning)
    {
        // Getting Input data from player
        SDL_Event event;
        while (SDL_PollEvent(&event))
        {
            switch (event.type)
            {
                case SDL_EVENT_QUIT:
                    isRunning = false;
                    break;
                case SDL_EVENT_KEY_DOWN:
                    if (!event.key.repeat && 
                        event.key.key == SDLK_ESCAPE)
 
                    {
                        isRunning = false;
                    }
                    break;
            }
        }

        // Delta time (segundos)
        uint64_t currentTicks = SDL_GetPerformanceCounter();
        float deltaTime = (float)(currentTicks - frameStart) / SDL_GetPerformanceFrequency();
        frameStart = currentTicks;

        // (opcional) Limitar dt para evitar saltos grandes al cambiar de ventana
        if (deltaTime > 0.05) deltaTime = 0.05; // máx ~50 ms

        // Updating

        const float VELOCIDAD_FACTOR = 1.3f; // <= prueba con 0.1f a 0.5f

        for (auto& m : megamans) {
            m.posX += m.velocidadX * deltaTime * VELOCIDAD_FACTOR;
            m.posY += m.velocidadY * deltaTime * VELOCIDAD_FACTOR;
        


            // Si sale de pantalla: invierte ambos ejes y reubica dentro
            bool chocoBorde = false;
            if (m.posX < 0) { m.posX = 0; chocoBorde = true; }
            if (m.posY < 0) { m.posY = 0; chocoBorde = true; }
            if (m.posX + SPRITE_W > winW) { m.posX = (float)(winW - SPRITE_W); chocoBorde = true; }
            if (m.posY + SPRITE_H > winH) { m.posY = (float)(winH - SPRITE_H); chocoBorde = true; }
            if (chocoBorde) {
                m.velocidadX *= -1.f;
                m.velocidadY *= -1.f;
            }
        }
        // --- Colisiones circulares entre Megamans ---
for (size_t i = 0; i < megamans.size(); ++i) {
    for (size_t j = i + 1; j < megamans.size(); ++j) {
        float cx1 = megamans[i].posX + SPRITE_W * 0.5f;
        float cy1 = megamans[i].posY + SPRITE_H * 0.5f;
        float cx2 = megamans[j].posX + SPRITE_W * 0.5f;
        float cy2 = megamans[j].posY + SPRITE_H * 0.5f;
        float r = 0.5f * std::min(SPRITE_W, SPRITE_H);

        float dx = cx1 - cx2;
        float dy = cy1 - cy2;
        float dist2 = dx * dx + dy * dy;
        float rr = r + r;

        if (dist2 <= rr * rr) {
            // Rebotan: invierte ambas velocidades
            megamans[i].velocidadX *= -1.f;
            megamans[i].velocidadY *= -1.f;
            megamans[j].velocidadX *= -1.f;
            megamans[j].velocidadY *= -1.f;

            // Los separa un poco para evitar que se peguen
            float dist = std::sqrt(dist2);
            float overlap = rr - dist;
            float nx = dx / dist;
            float ny = dy / dist;
            megamans[i].posX += nx * (overlap * 0.5f);
            megamans[i].posY += ny * (overlap * 0.5f);
            megamans[j].posX -= nx * (overlap * 0.5f);
            megamans[j].posY -= ny * (overlap * 0.5f);
        }
    }
}


        // Renderer
        SDL_SetRenderDrawColor(renderer, 50, 100, 210, 255);
        SDL_RenderClear(renderer);

        for (const auto& m : megamans) {
            SDL_FRect dst{ m.posX, m.posY, (float)SPRITE_W, (float)SPRITE_H };
            SDL_RenderTexture(renderer, m.textura, nullptr, &dst);
        }

        SDL_RenderPresent(renderer);
    }

    SDL_DestroyTexture(texture);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    //IMG_Quit();
    SDL_Quit();

    return 0;
}