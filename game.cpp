#include <iostream>
using namespace std;

class CNode
{
public:
    char info[5][5];
    CNode* PNext = NULL;
    int CurrCell[2]; //[0] is row, [1] is col
};

class CList
{
public:
    CNode* PHead;
    CNode* PTail;
    CList()
    {
        PHead = NULL;
        PTail = NULL;
    }
    ~CList()
    {
        CNode* PTrav = PHead;
        while (PTrav != NULL)
        {
            PHead = PTrav->PNext;
            PTrav->PNext = NULL;
            delete PTrav;
            PTrav = PHead;
        }
    }

    void Attach(CNode* Pnn)
    {
        if (PHead == NULL)
        {
            PHead = Pnn;
            PTail = Pnn;
        }
        else
        {
            PTail->PNext = Pnn;
            PTail = Pnn;
        }
    }
    void Display()
    {
        CNode* PTrav = PHead;
        while (PTrav != NULL)
        {
            for (int r = 0; r < 5; r++)
            {
                for (int c = 0; c < 5; c++)
                {
                    cout << PTrav->info[r][c] << " ";
                }
                cout << endl;
            }
            cout << endl;
            PTrav = PTrav->PNext;
        }
    }
};

class CStack
{
public:
    CNode* PHead;
    CStack()
    {
        PHead = NULL;
    }
    ~CStack()
    {
        CNode* PTrav = PHead;
        while (PTrav != NULL)
        {
            PHead = PTrav->PNext;
            PTrav->PNext = NULL;
            delete PTrav;
            PTrav = PHead;
        }
    }
    void Push(CNode* pnn)
    {
        pnn->PNext = PHead;
        PHead = pnn;
    }
    CNode* Pop()
    {
        CNode* PTrav = PHead;
        if (PHead != NULL)
        {
            PHead = PTrav->PNext;
            PTrav->PNext = NULL;
        }
        return PTrav;
    }
    void Display()
    {
        CNode* PTrav = PHead;
        while (PTrav != NULL)
        {
            for (int r = 0; r < 5; r++)
            {
                for (int c = 0; c < 5; c++)
                {
                    cout << PTrav->info[r][c] << " ";
                }
                cout << endl;
            }
            cout << endl;
            PTrav = PTrav->PNext;
        }
    }
};

CNode* CreatInit()
{
    char initGrid[5][5] = {
        { '1', ' ', ' ', ' ', '3' },
        { ' ', ' ', ' ', ' ', ' ' },
        { ' ', ' ', ' ', ' ', ' ' },
        { ' ', ' ', ' ', ' ', ' ' },
        { '2', ' ', ' ', ' ', '1' }
    };

    CNode* pnn = new CNode();
    for (int r = 0; r < 5; r++)
    {
        for (int c = 0; c < 5; c++)
        {
            pnn->info[r][c] = initGrid[r][c];
        }
    }
    pnn->CurrCell[0] = 0;
    pnn->CurrCell[1] = 0;
    pnn->PNext = NULL;
    return pnn;
}

void VisitBlack(char grid[5][5], int vis[5][5], int r, int c, int& ct)
{
    if (r < 0)
    {
        return;
    }
    if (r >= 5)
    {
        return;
    }
    if (c < 0)
    {
        return;
    }
    if (c >= 5)
    {
        return;
    }
    if (grid[r][c] != '#')
    {
        return;
    }
    if (vis[r][c] == 1)
    {
        return;
    }
    vis[r][c] = 1;
    ct++; //to make sure they are all connected
    VisitBlack(grid, vis, r + 1, c, ct);
    VisitBlack(grid, vis, r - 1, c, ct);
    VisitBlack(grid, vis, r, c + 1, ct);
    VisitBlack(grid, vis, r, c - 1, ct);
}

void CountRoom(char grid[5][5], int vis[5][5], int r, int c, int startR, int startC, int& roomCt, int& otherNum)
{
    if (r < 0)
    {
        return;
    }
    if (r >= 5)
    {
        return;
    }
    if (c < 0)
    {
        return;
    }
    if (c >= 5)
    {
        return;
    }
    if (grid[r][c] == '#')
    {
        return;
    }
    if (grid[r][c] == ' ')
    {
        return;
    }
    if (vis[r][c] == 1)
    {
        return;
    }
    //checks if the search expanded into a different number's room
    if (grid[r][c] >= '1')
    {
        if (grid[r][c] <= '3')
        {
            if (r != startR)
            {
                otherNum = 1;
                return;
            }
            if (c != startC)
            {
                otherNum = 1;
                return;
            }
        }
    }
    vis[r][c] = 1;
    roomCt++;
    CountRoom(grid, vis, r + 1, c, startR, startC, roomCt, otherNum);
    CountRoom(grid, vis, r - 1, c, startR, startC, roomCt, otherNum);
    CountRoom(grid, vis, r, c + 1, startR, startC, roomCt, otherNum);
    CountRoom(grid, vis, r, c - 1, startR, startC, roomCt, otherNum);
}

int GoodChild(CNode* pnn, int isFinal)
{
    int flag = 1;

    for (int r = 0; r < 4; r++)
    {
        for (int c = 0; c < 4; c++)
        {
            if (pnn->info[r][c] == '#')
            {
                if (pnn->info[r][c + 1] == '#')
                {
                    if (pnn->info[r + 1][c] == '#')
                    {
                        if (pnn->info[r + 1][c + 1] == '#')
                        {
                            flag = 0;
                        }
                    }
                }
            }
        }
    }

    for (int r = 0; r < 5; r++)
    {
        for (int c = 0; c < 5; c++)
        {
            if (pnn->info[r][c] == '1')
            {
                int vis[5][5];
                for (int i = 0; i < 5; i++)
                {
                    for (int j = 0; j < 5; j++)
                    {
                        vis[i][j] = 0;
                    }
                }
                int roomCt = 0;
                int otherNum = 0;
                CountRoom(pnn->info, vis, r, c, r, c, roomCt, otherNum);
                if (otherNum == 1)
                {
                    flag = 0;
                }
                if (roomCt > 1)
                {
                    flag = 0;
                }
                if (isFinal == 1)
                {
                    if (roomCt != 1)
                    {
                        flag = 0;
                    }
                }
            }
            if (pnn->info[r][c] == '2')
            {
                int vis[5][5];
                for (int i = 0; i < 5; i++)
                {
                    for (int j = 0; j < 5; j++)
                    {
                        vis[i][j] = 0;
                    }
                }
                int roomCt = 0;
                int otherNum = 0;
                CountRoom(pnn->info, vis, r, c, r, c, roomCt, otherNum);
                if (otherNum == 1)
                {
                    flag = 0;
                }
                if (roomCt > 2)
                {
                    flag = 0;
                }
                if (isFinal == 1)
                {
                    if (roomCt != 2)
                    {
                        flag = 0;
                    }
                }
            }
            if (pnn->info[r][c] == '3')
            {
                int vis[5][5];
                for (int i = 0; i < 5; i++)
                {
                    for (int j = 0; j < 5; j++)
                    {
                        vis[i][j] = 0;
                    }
                }
                int roomCt = 0;
                int otherNum = 0;
                CountRoom(pnn->info, vis, r, c, r, c, roomCt, otherNum);
                if (otherNum == 1)
                {
                    flag = 0;
                }
                if (roomCt > 3)
                {
                    flag = 0;
                }
                if (isFinal == 1)
                {
                    if (roomCt != 3)
                    {
                        flag = 0;
                    }
                }
            }
        }
    }

    if (isFinal == 1)
    {
        int totalBlack = 0;
        int startR = -1;
        int startC = -1;
        for (int r = 0; r < 5; r++)
        {
            for (int c = 0; c < 5; c++)
            {
                if (pnn->info[r][c] == '#')
                {
                    totalBlack++;
                    if (startR == -1)
                    {
                        startR = r;
                        startC = c;
                    }
                }
            }
        }
        if (totalBlack == 0) // no blacks
        {
            flag = 0;
        }
        if (totalBlack > 1)
        {
            int vis[5][5];
            for (int r = 0; r < 5; r++)
            {
                for (int c = 0; c < 5; c++)
                {
                    vis[r][c] = 0;
                }
            }
            int reached = 0;
            VisitBlack(pnn->info, vis, startR, startC, reached);
            if (reached != totalBlack) // at least one black couldn't be reached orthogonally
            {
                flag = 0;
            }
        }
    }

    return flag;
}

void HappyFamily(CNode* PFthr, CStack& S)
{
    int r = PFthr->CurrCell[0];
    int c = PFthr->CurrCell[1];

    if (r >= 5)
    {
        return;
    }

    int nextR = r;
    int nextC = c + 1;
    if (nextC >= 5)
    {
        nextC = 0;
        nextR = r + 1;
    }

    if (PFthr->info[r][c] != ' ')
    {
        CNode* pnn = new CNode();
        for (int i = 0; i < 5; i++)
        {
            for (int j = 0; j < 5; j++)
            {
                pnn->info[i][j] = PFthr->info[i][j];
            }
        }
        pnn->CurrCell[0] = nextR;
        pnn->CurrCell[1] = nextC;
        int isDone = 0;
        if (nextR == 5)
        {
            isDone = 1;
        }
        int ok = GoodChild(pnn, isDone);
        if (ok)
        {
            S.Push(pnn);
        }
        else
        {
            delete pnn;
        }
    }
    else
    {
        char choices[2] = { '.', '#' };
        for (int ch = 0; ch < 2; ch++)
        {
            CNode* pnn = new CNode();
            for (int i = 0; i < 5; i++)
            {
                for (int j = 0; j < 5; j++)
                {
                    pnn->info[i][j] = PFthr->info[i][j];
                }
            }
            pnn->info[r][c] = choices[ch];
            pnn->CurrCell[0] = nextR;
            pnn->CurrCell[1] = nextC;
            int isDone = 0;
            if (nextR == 5)
            {
                isDone = 1;
            }
            int ok = GoodChild(pnn, isDone);
            if (ok)
            {
                S.Push(pnn);
            }
            else
            {
                delete pnn;
            }
        }
    }
}

void BK()
{
    CStack S;
    CList Solutions;
    int solCount = 0;
    CNode* pnn;
    CNode* PFthr;
    pnn = CreatInit();
    S.Push(pnn);
    while (S.PHead != NULL)
    {
        PFthr = S.Pop();
        if (PFthr->CurrCell[0] == 5)
        {
            int ok = GoodChild(PFthr, 1);
            if (ok)
            {
                Solutions.Attach(PFthr);
                solCount++;
            }
            else
            {
                delete PFthr;
            }
        }
        if (PFthr->CurrCell[0] < 5)
        {
            HappyFamily(PFthr, S);
            delete PFthr;
        }
    }
    cout << "Total solutions found: " << solCount << endl << endl;
    Solutions.Display();
}

int main()
{
    BK();
    return 0;
}
