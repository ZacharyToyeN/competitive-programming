class pawn:
    def __init__(self,colour):
        self.moved = False
        self.passant = False
        self.colour = colour
    def __str__(self):
        return 'P'
    def printer(self):
        if self.colour == 'white':
            return '♙'
        return '♟'


class knight:
    def __init__(self,colour):
        self.colour = colour
        self.moved = False
        pass

    def __str__(self):
        return 'N'

    def printer(self):
        if self.colour == 'white':
            return '♘'
        return '♞'

class bishop:
    def __init__(self,colour):
        self.colour = colour
        self.moved = False
        pass
    def __str__(self):
        return 'B'

    def printer(self):
        if self.colour == 'white':
            return '♗'
        return '♝'

class rook:
    def __init__(self,colour):
        self.colour = colour
        self.moved = False

    def __str__(self):
        return 'R'

    def printer(self):
        if self.colour == 'white':
            return '♖'
        return '♜'



class queen:
    def __init__(self,colour):
        self.colour = colour
        self.moved = False
        pass

    def __str__ (self):
        return 'Q'

    def printer(self):
        if self.colour == 'white':
            return '♕'
        return '♛'


class king:
    def __init__(self,colour):
        self.colour = colour
        self.moved = False

    def __str__ (self):
        return 'K'

    def printer(self):
        if self.colour == 'white':
            return '♔'
        return '♚'


class empty:
    def __init__(self):
        self.colour = None
        self.moved = False # Just so stuff works
        pass

    def __str__ (self):
        return '.'

    def printer(self):
        if self.colour == 'white':
            return '∙'
        return '∙'


# Unused passed here
class Knook:
    pass

class Bomb:
    def __init__ (self, colour, timer):
        self.colour = colour
        self.timer = timer
        self.moved = False

    def __str__(self):
        return '💣'

    def printer(self):
        return '💣'

class Omega:
    def __init__ (self, colour):
        self.colour = colour
        self.moved = False

    def __str__(self):
        return 'O'

    def printer(self):
        if self.colour == 'white':
            return 'Ω'
        return 'Ω'

# Where did it come from? not sure
class TheHole:

    def __init__ (self, colour):
        self.colour = colour
        self.moved = False

    def __str__(self):
        return 'H'

    def printer(self):
        if self.colour == 'white':
            return '○'
        return '◙'

class Square:

    def __init__(self, colour):
        self.colour = colour
        self.moved = False

    def __str__(self):
        return 'S'

    def printer(self):
        return '■'  # '█'



class Biohazard:

    def printer(self):
        return '☣'


chessBoard =    [
                rook('white'),knight('white'),bishop('white'),queen('white'),king('white'),bishop('white'),knight('white'),rook('white'),
                pawn('white'),pawn('white'),pawn('white'),pawn('white'),pawn('white'),pawn('white'),pawn('white'),pawn('white'),
                empty(),empty(),empty(),empty(),empty(),empty(),empty(),empty(),
                empty(),empty(),empty(),empty(),empty(),empty(),empty(),empty(),
                empty(),empty(),empty(),empty(),empty(),empty(),empty(),empty(),
                empty(),empty(),empty(),empty(),empty(),empty(),empty(),empty(),
                pawn('black'),pawn('black'),pawn('black'),pawn('black'),pawn('black'),pawn('black'),pawn('black'),pawn('black'),
                rook('black'),knight('black'),bishop('black'),queen('black'),king('black'),bishop('black'),knight('black'),rook('black')
                ]

# chessBoard = [
#                 rook('white'),empty(),empty(),empty(),king('white'),empty(),empty(),rook('white'),
#                 pawn('white'),pawn('white'),pawn('white'),empty(),empty(),pawn('white'),pawn('white'),pawn('white'),
#                 empty(),empty(),empty(),empty(),empty(),empty(),empty(),empty(),
#                 empty(),empty(),empty(),empty(),bishop('white'),empty(),empty(),empty(),
#                 empty(),empty(),empty(),empty(),queen('black'),empty(),empty(),empty(),
#                 empty(),empty(),empty(),empty(),empty(),empty(),empty(),empty(),
#                 pawn('black'),pawn('black'),pawn('black'),pawn('black'),pawn('black'),pawn('black'),pawn('black'),pawn('black'),
#                 rook('black'),knight('black'),bishop('black'),queen('black'),king('black'),bishop('black'),knight('black'),rook('black')
#                 ]
