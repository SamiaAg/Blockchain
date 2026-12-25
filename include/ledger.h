#ifndef LEDGER_H
#define LEDGER_H

#include "blockchain.h"

int ledger_save(const Blockchain *chain, const char *filename);

Blockchain *ledger_load(const char *filename);

#endif