
#include <iostream>
#include <optional>
#include <SFML/Graphics.hpp>
using namespace std;
using namespace sf;

bool whitePiece(char p)
{
    return p >= 'A' && p <= 'Z';
}

bool blackPiece(char p)
{
    return p >= 'a' && p <= 'z';
}

bool inside(int r, int c)
{
    return r >= 0 && r < 8 && c >= 0 && c < 8;
}

bool validMove(char b[8][8], int sr, int sc, int dr, int dc)
{
    if (!inside(sr, sc) || !inside(dr, dc))
        return false;

    char p = b[sr][sc];
    char target = b[dr][dc];

    if (p == '.' || sr == dr && sc == dc)
        return false;

    if ((whitePiece(p) && whitePiece(target)) ||
        (blackPiece(p) && blackPiece(target)))
        return false;

    int x = dr - sr;
    int y = dc - sc;
    int ax = x < 0 ? -x : x;
    int ay = y < 0 ? -y : y;

    bool possible = false;

    if (p == 'P')
    {
        if (sc == dc && target == '.' && x == -1)
            possible = true;

        if (sr == 6 && sc == dc && dr == 4 &&
            target == '.' && b[5][sc] == '.')
            possible = true;

        if (x == -1 && ay == 1 && blackPiece(target))
            possible = true;
    }
    else if (p == 'p')
    {
        if (sc == dc && target == '.' && x == 1)
            possible = true;

        if (sr == 1 && sc == dc && dr == 3 &&
            target == '.' && b[2][sc] == '.')
            possible = true;

        if (x == 1 && ay == 1 && whitePiece(target))
            possible = true;
    }
    else if (p == 'N' || p == 'n')
    {
        possible = (ax == 2 && ay == 1) ||
                   (ax == 1 && ay == 2);
    }
    else if (p == 'K' || p == 'k')
    {
        possible = ax <= 1 && ay <= 1;
    }
    else
    {
        bool straight = (sr == dr || sc == dc);
        bool diagonal = (ax == ay);

        if ((p == 'R' || p == 'r') && straight)
            possible = true;

        if ((p == 'B' || p == 'b') && diagonal)
            possible = true;

        if ((p == 'Q' || p == 'q') && (straight || diagonal))
            possible = true;

        if (possible)
        {
            int rs = (x > 0) - (x < 0);
            int cs = (y > 0) - (y < 0);

            int r = sr + rs;
            int c = sc + cs;

            while (r != dr || c != dc)
            {
                if (b[r][c] != '.')
                    return false;

                r += rs;
                c += cs;
            }
        }
    }

    return possible;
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

    bool selected = false;
    int sr = -1, sc = -1;

    while (window.isOpen())
    {
        while (const optional<Event> event = window.pollEvent())
        {
            if (event->is<Event::Closed>())
                window.close();

            if (const auto* mouse =
                event->getIf<Event::MouseButtonPressed>())
            {
                if (mouse->button == Mouse::Button::Left)
                {
                    int col = mouse->position.x / 100;
                    int row = mouse->position.y / 100;

                    if (inside(row, col))
                    {
                        if (selected &&
                            validMove(board, sr, sc, row, col))
                        {
                            board[row][col] = board[sr][sc];
                            board[sr][sc] = '.';
                            selected = false;
                        }
                        else if (board[row][col] != '.')
                        {
                            sr = row;
                            sc = col;
                            selected = true;
                        }
                        else
                        {
                            selected = false;
                        }
                    }
                }
            }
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

                if (selected && row == sr && col == sc)
                {
                    RectangleShape frame(Vector2f(100, 100));
                    frame.setPosition(Vector2f(x, y));
                    frame.setFillColor(Color::Transparent);
                    frame.setOutlineColor(Color::Green);
                    frame.setOutlineThickness(-5);
                    window.draw(frame);
                }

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
