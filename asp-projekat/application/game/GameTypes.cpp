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

PlayerAction char_to_action(const char c) {
    switch (c) {
        case 'U': return PlayerAction::Up;
        case 'D': return PlayerAction::Down;
        case 'R': return PlayerAction::Right;
        case 'L': return PlayerAction::Left;
        case '.':
        default:  return PlayerAction::Stay;
    }
}
