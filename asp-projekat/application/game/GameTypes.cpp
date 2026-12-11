#include "GameTypes.h"

char action_to_char(const PlayerAction &action) {
    switch (action) {
        case PlayerAction::Up: return 'U';
        case PlayerAction::Down: return 'D';
        case PlayerAction::Right: return 'R';
        case PlayerAction::Left: return 'L';
        case PlayerAction::Stay: return '.';
    }
    return 'X';
}
