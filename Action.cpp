//
// Created by Taminea on 30-May-25.
//

#include "Action.h"


void ActionAdd::executeRedo() {
    repo.addCoat(coat);
}

void ActionAdd::executeUndo() {
    repo.removeCoat(coat);
}

void ActionRemove::executeRedo() {
    repo.removeCoat(coat);
}

void ActionRemove::executeUndo() {
    repo.addCoat(coat);
}

void ActionUpdate::executeRedo() {
    repo.removeCoat(coat);
    repo.addCoat(newCoat);
}

void ActionUpdate::executeUndo() {
    repo.removeCoat(newCoat);
    repo.addCoat(coat);
}