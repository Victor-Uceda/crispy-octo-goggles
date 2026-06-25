#include <iostream>
#include <raylib.h>
 
int main()
{
    // Initialization
    //--------------------------------------------------------------------------------------
    const int screenWidth = 800;
    const int screenHeight = 450;

    InitWindow(screenWidth, screenHeight, "DEMO");
    SetTargetFPS(60); // 60 efepeses


    // elementos
    Vector2 nave1 = {400, 225};

    Rectangle suelos[] = {
        {0, 420, 800, 40}, 
        {450, 300, 150, 20},
        {140, 200, 150, 20}
    };

    //tamaño array
    int tamañoArregloSuelos = sizeof(suelos) / sizeof(suelos[0]);

    // velocidad y aceleracion:
    float velocidadY = 0.0;
    float aceleracion = 0.3f;
    bool enSuelo = false;

    // funciones

    void actualizarJugador(Vector2 & nave1, float &velocidadY, float aceleracion);

    //--------------------------------------------------------------------------------------

    // Main game loop
    while (!WindowShouldClose())
    {
        float posAnteriorY = nave1.y;
        // Update
        //----------------------------------------------------------------------------------
        
        if (IsKeyDown(KEY_UP) and enSuelo)
        {
            velocidadY = -9;
            enSuelo = false;
        }
        if (IsKeyDown(KEY_RIGHT))
            nave1.x += 5;
        if (IsKeyDown(KEY_LEFT))
            nave1.x -= 5;

        actualizarJugador(nave1, velocidadY, aceleracion);
        enSuelo = false;
        
        //----------------------------------------------------------------------------------
        // colisiones
        for (int i = 0; i < tamañoArregloSuelos; i++)
        {
            if (CheckCollisionCircleRec(nave1, 20, suelos[i]) && posAnteriorY + 20 <= suelos[i].y)
            {
                enSuelo = true;
                nave1.y = suelos[i].y - 20;
                velocidadY = 0;
                
            }
        }

        // Draw
        //----------------------------------------------------------------------------------
        BeginDrawing();

        // texto y fps
        ClearBackground(RAYWHITE);
        DrawFPS(720, 0);
        DrawText("MUEVE CON LAS FLECHITAS BRO", 10, 10, 20, DARKGRAY);
        
        // dibujar personaje y suelos
        DrawCircleV(nave1, 20, GREEN);
        
        if(enSuelo) DrawText("COLISION!", 350, 40, 20, RED);

        for (int i = 0; i < tamañoArregloSuelos; i++){
        DrawRectangleRec(suelos[i], BLACK);
        }
        
        EndDrawing();

        
        //----------------------------------------------------------------------------------
    }

    // De-Initialization
    //--------------------------------------------------------------------------------------
    CloseWindow(); // Close window and OpenGL context
    //--------------------------------------------------------------------------------------

    return 0;
}

void actualizarJugador(Vector2 &nave1, float &velocidadY, float aceleracion)
{
    velocidadY += aceleracion;
    nave1.y += velocidadY;
    
}