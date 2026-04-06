# Sudoku solver
#include
def allNumsInRow (puzzle, row):
    l = []
    for x in range(9):
        l.append(puzzle[row][x])
    return l
def allNumsInColumn (puzzle, col):
    l = []
    for x in range(9):
        l.append(puzzle[x][col])
    return l
def allNumsInSquare (puzzle, row, col):
    l = []
    for x in range((row//3)*3,(row//3)*3+3):
        for y in range((col//3)*3,(col//3)*3+3):
            l.append(puzzle[x][y])
    return l
def sudoku (puzzle):
    startPos = []
    for x in range(81):
        if(puzzle[x//9][x%9] == 0):
            startPos.append(False)
        else:
            startPos.append(True)
    badMoves = [[] for x in range(81)]
    x = 0
    y = 0
    wasHere = False
    while x != 9:
        while y != 9:
            if(startPos[x*9+y] == False):
                allNums = []
                for a in allNumsInRow(puzzle, x):
                    allNums.append(a)
                for a in allNumsInColumn(puzzle, y):
                    allNums.append(a)
                for a in allNumsInSquare(puzzle, x, y):
                    allNums.append(a)
                allNums = set(allNums)
                possibleMoves = []
                for a in range(1, 10):
                    if(a not in allNums and a not in badMoves[x*9+y]):
                        possibleMoves.append(a)
                if(len(possibleMoves) == 0):
                    wasHere = True
                    puzzle[x][y] = 0
                else:
                    if(wasHere == True):
                        badMoves[x*9+y] += [puzzle[x][y]]
                        for a in range(x*9+y+1, 81):
                            badMoves[a] = []
                        if(puzzle[x][y] in possibleMoves):
                            possibleMoves.pop(possibleMoves.index(puzzle[x][y]))
                    wasHere = False
                    puzzle[x][y] = possibleMoves[0]
            if(wasHere == False):
                y += 1
            else:
                if(y > 0):
                    y -= 1
                else:
                    if(x > 0):
                        x -= 1
                        y = 8
                    else:
                        x = 0
                        y = 0
        y = 0
        x += 1
        word = 10
    return puzzle