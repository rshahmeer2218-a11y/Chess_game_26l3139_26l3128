#include <iostream>
#include <string>
#include <optional>
#include <SFML/Graphics.hpp>
using namespace std;
using namespace sf;
// Capital = White piece
bool whitePiece(char p)
{
    return p >= 'A' && p <= 'Z';
}
// small letter = Black piece
bool blackPiece(char p)
{
    return p >= 'a' && p <= 'z';
}

//  To check whether the box is inside the board
bool inside(int r, int c)
{
    return r >= 0 && r < 8 && c >= 0 && c < 8;
}
// byWhite = true  -> check whites attack
// byWhite = false -> check blacks attack
bool squareAttacked(char b[8][8], int tr, int tc, bool byWhite)
{
    for (int r = 0; r < 8; r++)
    {
        for (int c = 0; c < 8; c++)
        {
            char p = b[r][c];
            if (byWhite && !whitePiece(p)) {
                continue;
            }
            if (!byWhite && !blackPiece(p)) {
                continue;
            }
            int x = tr - r;      // row diifeerence
            int y = tc - c;      // column difference
            int ax = x, ay = y; 
            if (ax < 0) ax = -ax;
            if (ay < 0) ay = -ay;

            // Pawn's attack movement
            if (p == 'P' && x == -1 && ay == 1)
                return true;
            if (p == 'p' && x == 1 && ay == 1)
                return true;

            // Knight (L shape)
            if ((p == 'N' || p == 'n') &&
                ((ax == 2 && ay == 1) || (ax == 1 && ay == 2)))
                return true;

            // King 
            if ((p == 'K' || p == 'k') &&
                ax <= 1 && ay <= 1 && (ax != 0 || ay != 0))
                return true;

            // Rook, Bishop, Queen
            bool straight = (x == 0 || y == 0);
            bool diagonal = (ax == ay);
            bool canMove = false;

            if (p == 'R' || p == 'r') {
                canMove = straight;
            }
            if (p == 'B' || p == 'b') {
                canMove = diagonal;
            }
            if (p == 'Q' || p == 'q') {
                canMove = straight || diagonal;
            }
            if (canMove && (x != 0 || y != 0))
            {
                // check if there any in the way
                int rs = 0, cs = 0;
                if (x > 0) rs = 1;
                if (x < 0) rs = -1;
                if (y > 0) cs = 1;
                if (y < 0) cs = -1;

                int nr = r + rs;
                int nc = c + cs;
                bool clear = true;

                while (nr != tr || nc != tc)
                {
                    if (b[nr][nc] != '.')
                        clear = false;
                    nr += rs;
                    nc += cs;
                }

                if (clear)
                    return true;
            }
        }
    }
    return false;
}

// 5) move legal or not
bool validMove(char b[8][8], int sr, int sc, int dr, int dc, bool whiteTurn)
{
    if (!inside(sr, sc) || !inside(dr, dc))
        return false;

    char p = b[sr][sc];
    char target = b[dr][dc];
    // these are basically to check ke apni turns and attacks sahi hain
    if (p == '.' || target == 'K' || target == 'k')
        return false;
    if (sr == dr && sc == dc)
        return false;
    if (whiteTurn && !whitePiece(p))
        return false;
    if (!whiteTurn && !blackPiece(p))
        return false;
    if (whiteTurn && whitePiece(target))
        return false;
    if (!whiteTurn && blackPiece(target))
        return false;

    int x = dr - sr;
    int y = dc - sc;
    int ax = x, ay = y;
    if (ax < 0) ax = -ax;
    if (ay < 0) ay = -ay;

    bool possible = false;

    if (p == 'P')   // White pawn goes up
    {
        if (sc == dc && target == '.' && x == -1)
            possible = true;
        if (sr == 6 && sc == dc && dr == 4 && target == '.' && b[5][sc] == '.')
            possible = true;
        if (x == -1 && ay == 1 && blackPiece(target))
            possible = true;
    }
    else if (p == 'p')   // Black pawn goes down
    {
        if (sc == dc && target == '.' && x == 1)
            possible = true;
        if (sr == 1 && sc == dc && dr == 3 && target == '.' && b[2][sc] == '.')
            possible = true;
        if (x == 1 && ay == 1 && whitePiece(target))
            possible = true;
    }
    else if (p == 'N' || p == 'n')
    {
        if ((ax == 2 && ay == 1) || (ax == 1 && ay == 2))
            possible = true;
    }
    else if (p == 'K' || p == 'k')
    {
        if (ax <= 1 && ay <= 1)
            possible = true;
    }
    else   // Rook, Bishop, Queen
    {
        bool straight = (sr == dr || sc == dc);
        bool diagonal = (ax == ay);

        if ((p == 'R' || p == 'r') && straight) possible = true;
        if ((p == 'B' || p == 'b') && diagonal) possible = true;
        if ((p == 'Q' || p == 'q') && (straight || diagonal)) possible = true;

        if (possible)
        {
            int rs = 0, cs = 0;
            if (x > 0) rs = 1;
            if (x < 0) rs = -1;
            if (y > 0) cs = 1;
            if (y < 0) cs = -1;

            int r = sr + rs;
            int c = sc + cs;

            while (r != dr || c != dc)
            {
                if (b[r][c] != '.')
                    possible = false;
                r += rs;
                c += cs;
            }
        }
    }

    if (!possible)
        return false;

    // move ko copy board par chala ke dekho: apna king safe hai?
    char temp[8][8];
    for (int i = 0; i < 8; i++)
        for (int j = 0; j < 8; j++)
            temp[i][j] = b[i][j];

    temp[dr][dc] = p;
    temp[sr][sc] = '.';

    if (p == 'P' && dr == 0) temp[dr][dc] = 'Q';
    if (p == 'p' && dr == 7) temp[dr][dc] = 'q';

    char king = whiteTurn ? 'K' : 'k';
    int kr = -1, kc = -1;

    for (int i = 0; i < 8; i++)
        for (int j = 0; j < 8; j++)
            if (temp[i][j] == king)
            {
                kr = i;
                kc = j;
            }

    if (kr == -1)
        return false;

    if (squareAttacked(temp, kr, kc, !whiteTurn))
        return false;

    return true;
}
bool hasLegalMove(char b[8][8], bool whiteTurn)
{
    for (int r = 0; r < 8; r++)
    {
        for (int c = 0; c < 8; c++)
        {
            if (whiteTurn && !whitePiece(b[r][c]))
                continue;
            if (!whiteTurn && !blackPiece(b[r][c]))
                continue;

            for (int i = 0; i < 8; i++)
                for (int j = 0; j < 8; j++)
                    if (validMove(b, r, c, i, j, whiteTurn))
                        return true;
        }
    }
    return false;
}
int main()
{
    char startBoard[8][8] =
    {
        { 'r','n','b','q','k','b','n','r' },
        { 'p','p','p','p','p','p','p','p' },
        { '.','.','.','.','.','.','.','.' },
        { '.','.','.','.','.','.','.','.' },
        { '.','.','.','.','.','.','.','.' },
        { '.','.','.','.','.','.','.','.' },
        { 'P','P','P','P','P','P','P','P' },
        { 'R','N','B','Q','K','B','N','R' }
    };

    char board[8][8];
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            board[i][j] = startBoard[i][j];
        }
    }

    bool whiteTurn = true;
    bool selected = false;     
    bool gameOver = false;
    bool check = false;        
    int sr = -1, sc = -1;   
    bool promotionPending = false;
    int promotionRow = -1;
    int promotionCol = -1;
    int kingRow = -1, kingCol = -1;  

    const int squareSize = 100;

    RenderWindow window(VideoMode({ 800, 800 }), "Chess Game");
    window.setFramerateLimit(60);

    // Load picture of pieces
    Texture piecesTexture;
    if (!piecesTexture.loadFromFile("pieces.png"))
    {
        cout << "pieces.png not loaded\n";
        return 0;
    }

    // Ssize of piece in sheet (6 columns, 2 rows)
    int cellWidth = piecesTexture.getSize().x / 6;
    int cellHeight = piecesTexture.getSize().y / 2;

    // Game loop

// Game loop
    while (window.isOpen())
    {
        // Events
        while (const optional<Event> event = window.pollEvent())
        {
            if (event->is<Event::Closed>())
                window.close();

            // Keyboard events
            if (const auto* key = event->getIf<Event::KeyPressed>())
            {
                // R to restart
                if (key->code == Keyboard::Key::R)
                {
                    for (int i = 0; i < 8; i++)
                        for (int j = 0; j < 8; j++)
                            board[i][j] = startBoard[i][j];

                    whiteTurn = true;
                    selected = false;
                    gameOver = false;
                    check = false;

                    promotionPending = false;
                    promotionRow = -1;
                    promotionCol = -1;
                }

                // Pawn promotion choices
                else if (promotionPending)
                {
                    char promotedPiece = '.';

                    bool isWhitePawn =
                        (board[promotionRow][promotionCol] == 'P');

                    if (key->code == Keyboard::Key::Num1)
                        promotedPiece = isWhitePawn ? 'Q' : 'q';

                    else if (key->code == Keyboard::Key::Num2)
                        promotedPiece = isWhitePawn ? 'R' : 'r';

                    else if (key->code == Keyboard::Key::Num3)
                        promotedPiece = isWhitePawn ? 'B' : 'b';

                    else if (key->code == Keyboard::Key::Num4)
                        promotedPiece = isWhitePawn ? 'N' : 'n';

                    if (promotedPiece != '.')
                    {
                        board[promotionRow][promotionCol] = promotedPiece;

                        promotionPending = false;

                        whiteTurn = !whiteTurn;
                        selected = false;

                        // Find new player's king
                        char king = whiteTurn ? 'K' : 'k';

                        for (int i = 0; i < 8; i++)
                            for (int j = 0; j < 8; j++)
                                if (board[i][j] == king)
                                {
                                    kingRow = i;
                                    kingCol = j;
                                }

                        check = squareAttacked(
                            board, kingRow, kingCol, !whiteTurn);

                        if (!hasLegalMove(board, whiteTurn))
                            gameOver = true;
                    }
                }
            }

            // Mouse events
            if (const auto* mouse = event->getIf<Event::MouseButtonPressed>())
            {
                if (mouse->button == Mouse::Button::Left &&
                    !gameOver && !promotionPending)
                {
                    int col = mouse->position.x / squareSize;
                    int row = mouse->position.y / squareSize;

                    if (inside(row, col))
                    {
                        char clicked = board[row][col];

                        bool ownPiece =
                            (whiteTurn && whitePiece(clicked)) ||
                            (!whiteTurn && blackPiece(clicked));

                        if (ownPiece)
                        {
                            if (selected && row == sr && col == sc)
                            {
                                selected = false;
                            }
                            else
                            {
                                sr = row;
                                sc = col;
                                selected = true;
                            }
                        }
                        else if (selected &&
                            validMove(board, sr, sc, row, col, whiteTurn))
                        {
                            // Move piece
                            char p = board[sr][sc];

                            board[row][col] = p;
                            board[sr][sc] = '.';

                            // Check pawn promotion
                            if ((p == 'P' && row == 0) ||
                                (p == 'p' && row == 7))
                            {
                                promotionPending = true;
                                promotionRow = row;
                                promotionCol = col;
                                selected = false;
                            }
                            else
                            {
                                whiteTurn = !whiteTurn;
                                selected = false;

                                // Find new player's king
                                char king = whiteTurn ? 'K' : 'k';

                                for (int i = 0; i < 8; i++)
                                    for (int j = 0; j < 8; j++)
                                        if (board[i][j] == king)
                                        {
                                            kingRow = i;
                                            kingCol = j;
                                        }

                                check = squareAttacked(
                                    board, kingRow, kingCol, !whiteTurn);

                                if (!hasLegalMove(board, whiteTurn))
                                    gameOver = true;
                            }
                        }
                        else
                        {
                            selected = false;
                        }
                    }
                }
            }
        }
        string title;
        if (promotionPending)
        {
            title = "Pawn Promotion: 1 Queen | 2 Rook | 3 Bishop | 4 Knight";
        }
        else if (gameOver && check)
        {
            if (whiteTurn)
                title = "CHECKMATE! Black wins - R = restart";
            else
                title = "CHECKMATE! White wins - R = restart";
        }
        else if (gameOver)
        {
            title = "STALEMATE! Draw - R = restart";
        }
        else
        {
            if (whiteTurn)
                title = "Chess - White ki baari";
            else
                title = "Chess - Black ki baari";

            if (check)
                title += " (CHECK!)";
        }
        window.setTitle(title);
        // ----- Drawing -----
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
                // Check wale king ka khana laal
                if (check && row == kingRow && col == kingCol)
                    square.setFillColor(Color(220, 60, 60));

                window.draw(square);

                // green frame for selected piece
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
                    int pieceColumn = 5;   // pawn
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
                        { pieceColumn * cellWidth, pieceRow * cellHeight },
                        { cellWidth, cellHeight }));

                    piece.setScale(Vector2f(100.0f / cellWidth,
                        100.0f / cellHeight));
                    piece.setPosition(Vector2f(x, y));
                    window.draw(piece);
                }
                // dots for valid boxes
                if (selected && validMove(board, sr, sc, row, col, whiteTurn))
                {
                    if (board[row][col] == '.')
                    {
                        CircleShape dot(15);
                        dot.setFillColor(Color(0, 0, 0, 90));
                        dot.setPosition(Vector2f(x + 35, y + 35));
                        window.draw(dot);
                    }
                    else
                    {
                        RectangleShape ring(Vector2f(100, 100));
                        ring.setPosition(Vector2f(x, y));
                        ring.setFillColor(Color::Transparent);
                        ring.setOutlineColor(Color(230, 120, 0));
                        ring.setOutlineThickness(-5);
                        window.draw(ring);
                    }
                }
            }
        }
        window.display();
    }
    
}
