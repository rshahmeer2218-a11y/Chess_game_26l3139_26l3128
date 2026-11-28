
#include <iostream>
#include <optional>
#include <SFML/Graphics.hpp>
using namespace std;
using namespace sf;

bool blackPiece(char p)
{
    return p >= 'a' && p <= 'z';
}

int main()
{
    char board[8][8] =
    {
        {'r','n','b','q','k','b','n','r'},
        {'p','p','p','p','p','p','p','p'},
        {'.','.','.','.','.','.','.','.'},
        {'.','.','.','.','.','.','.','.'},
        {'.','.','.','.','.','.','.','.'},
        {'.','.','.','.','.','.','.','.'},
        {'P','P','P','P','P','P','P','P'},
        {'R','N','B','Q','K','B','N','R'}
    };

    RenderWindow window(VideoMode({800, 800}), "Chess Game");
    window.setFramerateLimit(60);

    Texture piecesTexture;

    if (!piecesTexture.loadFromFile("pieces.png"))
    {
        cout << "pieces.png not loaded\n";
        return 0;
    }

    int cellWidth = piecesTexture.getSize().x / 6;
    int cellHeight = piecesTexture.getSize().y / 2;

    while (window.isOpen())
    {
        while (const optional<Event> event = window.pollEvent())
        {
            if (event->is<Event::Closed>())
                window.close();
        }

        window.clear();

        for (int row = 0; row < 8; row++)
        {
            for (int col = 0; col < 8; col++)
            {
                float x = col * 100.0f;
                float y = row * 100.0f;

                RectangleShape square(Vector2f(100, 100));
                square.setPosition(Vector2f(x, y));

                if ((row + col) % 2 == 0)
                    square.setFillColor(Color(240, 217, 181));
                else
                    square.setFillColor(Color(181, 136, 99));

                window.draw(square);

                char p = board[row][col];

                if (p != '.')
                {
                    int pieceColumn = 5;
                    int pieceRow = 0;

                    if (p == 'K' || p == 'k') pieceColumn = 0;
                    if (p == 'Q' || p == 'q') pieceColumn = 1;
                    if (p == 'R' || p == 'r') pieceColumn = 2;
                    if (p == 'B' || p == 'b') pieceColumn = 3;
                    if (p == 'N' || p == 'n') pieceColumn = 4;

                    if (blackPiece(p))
                        pieceRow = 1;

                    Sprite piece(piecesTexture);

                    piece.setTextureRect(IntRect(
                        {pieceColumn * cellWidth, pieceRow * cellHeight},
                        {cellWidth, cellHeight}));

                    piece.setScale(Vector2f(
                        100.0f / cellWidth,
                        100.0f / cellHeight));

                    piece.setPosition(Vector2f(x, y));

                    window.draw(piece);
                }
            }
        }

        window.display();
    }

    return 0;
}
