#include "game.h"
#include <iostream>
#include <stdlib.h> // rand()

// Fixed 18 x 32 room templates. Every cell stores a TileType directly.
// Row zero is the TOP of the room.
// E = empty, F = exposed terrain (grass), W = interior terrain (dirt),
// I = entrance/player spawn, X = exit. F and W are both solid.
#pragma region roomTemplates

const TileType E = TileType::empty;
const TileType F = TileType::floor;
const TileType W = TileType::wall;
const TileType I = TileType::playerSpawn;
const TileType X = TileType::exit;
const TileType L = TileType::ladder;
const TileType D = TileType::dirt;
const TileType C = TileType::coin;

const TileType g_StartRoom[g_GridHeight][g_GridWidth]{
	//  0  1  2  3  4  5  6  7  8  9 10 11 12 13 14 15 16 17 18 19 20 21 22 23 24 25 26 27 28 29 30 31
	{  E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E }, // Row 0
	{  E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, C, E, E, E, E, E }, // Row 1
	{  E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, F, F, F }, // Row 2
	{  E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, F, F, F, F, F, F, F, F, W, W, W }, // Row 3
	{  E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, F, F, F, F, W, W, W, W, W, W, W, W, W, W, W }, // Row 4
	{  E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, F, W, W, W, W, W, W, W, W, W, W, W, W, W, W }, // Row 5
	{  E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, F, W, W, W, W, W, W, W, W, W, W, W, W, W, W }, // Row 6
	{  F, F, F, E, E, E, E, E, E, E, E, E, E, E, E, E, E, F, W, W, W, W, W, W, W, W, W, W, W, W, W, W }, // Row 7
	{  W, W, F, F, F, E, E, E, E, E, E, E, E, E, E, E, E, F, F, W, W, W, W, W, W, W, W, W, W, W, W, W }, // Row 8
	{  W, W, W, W, F, F, F, F, E, E, E, E, E, E, E, E, E, E, E, F, F, W, W, W, W, W, W, W, W, W, W, W }, // Row 9
	{  W, W, W, W, W, W, W, F, F, F, E, E, E, E, E, E, E, E, E, E, E, F, W, W, F, F, F, W, W, W, F, F }, // Row 10
	{  W, W, W, W, W, W, W, W, W, F, E, E, E, E, E, E, E, E, E, E, E, F, F, F, E, E, E, F, F, F, E, X }, // Row 11
	{  W, W, W, W, W, W, W, W, W, F, F, F, F, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, X }, // Row 12
	{  W, W, W, W, W, W, W, W, W, W, W, W, F, E, E, E, E, E, E, E, E, E, E, E, C, E, E, E, C, E, E, X }, // Row 13
	{  W, W, W, W, W, W, W, W, W, W, W, W, F, F, F, F, F, F, E, E, E, E, E, E, E, E, E, E, E, E, E, X }, // Row 14
	{  W, W, W, W, W, W, W, W, W, W, W, W, W, W, W, W, W, F, F, F, F, F, F, F, F, F, F, F, F, F, F, F }, // Row 15
	{  W, W, W, W, W, W, W, W, W, W, W, W, W, W, W, W, W, W, W, W, W, W, W, W, W, W, W, W, W, W, W, W }, // Row 16
	{  W, W, W, W, W, W, W, W, W, W, W, W, W, W, W, W, W, W, W, W, W, W, W, W, W, W, W, W, W, W, W, W }  // Row 17
};

const TileType g_Room1_1[g_GridHeight][g_GridWidth]{
	//  0  1  2  3  4  5  6  7  8  9 10 11 12 13 14 15 16 17 18 19 20 21 22 23 24 25 26 27 28 29 30 31
	{ F, F, F, F, F, F, F, F, F, F, W, W, W, W, F, F, F, F, W, W, W, W, W, W, W, W, W, W, W, W, W, W }, // Row 0
	{ I, E, E, E, E, E, E, E, E, E, F, W, W, F, E, E, E, E, F, F, F, F, F, F, F, F, F, F, F, F, W, W }, // Row 1
	{ I, E, E, E, E, E, E, E, E, E, E, F, W, F, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, F, W }, // Row 2
	{ I, E, E, E, E, E, E, E, E, E, E, E, F, F, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, F }, // Row 3
	{ I, E, E, E, E, E, E, E, E, E, E, E, F, F, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, F }, // Row 4
	{ F, F, F, F, F, F, F, F, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, F }, // Row 5
	{ W, W, W, W, W, W, W, F, E, E, E, E, E, E, E, E, E, E, E, E, E, E, L, D, D, D, D, E, E, E, E, F }, // Row 6
	{ W, W, F, F, F, F, W, F, E, E, E, E, E, E, E, E, E, E, E, E, E, E, L, D, W, W, D, E, C, E, E, F }, // Row 7
	{ W, F, E, E, E, E, F, F, E, E, E, E, E, E, E, E, E, E, E, E, E, E, L, D, W, W, D, E, E, E, E, F }, // Row 8
	{ F, E, E, E, E, E, F, F, F, F, F, E, E, E, E, D, D, E, E, E, E, D, D, W, W, W, W, D, D, E, E, F}, // Row 9
	{ F, E, E, E, E, E, F, F, F, F, F, E, E, E, E, D, D, E, E, E, E, D, D, D, D, D, D, D, D, E, E, F }, // Row 10
	{ F, E, E, E, E, E, E, E, E, E, E, E, E, E, E, D, D, D, D, D, D, D, E, E, E, E, E, E, E, E, E, F }, // Row 11
	{ X, E, E, E, E, E, E, E, E, E, E, E, E, E, E, D, D, D, D, D, D, D, E, E, E, E, E, E, E, E, E, F }, // Row 12
	{ X, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, F }, // Row 13
	{ X, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, F }, // Row 14
	{ X, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, F }, // Row 15
	{ X, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, F }, // Row 16
	{ F, F, F, F, F, F, F, F, F, F, F, F, F, F, F, F, F, F, F, F, F, F, F, F, F, F, F, F, F, F, F, W }  // Row 17
};

const TileType g_Room1_2[g_GridHeight][g_GridWidth]{
	//  0  1  2  3  4  5  6  7  8  9 10 11 12 13 14 15 16 17 18 19 20 21 22 23 24 25 26 27 28 29 30 31
	{ F, F, F, F, F, F, F, F, F, F, F, F, F, F, F, F, F, F, F, F, F, F, F, F, F, F, F, F, F, F, F, W }, // Row 0
	{ I, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, F }, // Row 1
	{ I, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, F }, // Row 2
	{ I, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, F }, // Row 3
	{ I, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, F }, // Row 4
	{ F, F, F, F, F, F, F, F, F, F, F, F, F, F, F, F, F, F, F, F, F, E, E, E, E, E, F, F, F, F, F, W }, // Row 5
	{ W, W, W, W, F, F, F, F, F, F, F, F, F, F, F, F, F, F, F, F, F, E, E, E, E, E, F, W, W, W, W, W }, // Row 6
	{ W, W, W, F, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, F, W, W, W, W }, // Row 7
	{ W, W, F, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, F, W, W, W, W }, // Row 8 - small ledge for backtracking
	{ W, F, E, E, E, C, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, F, W, W, W, W }, // Row 9
	{ W, F, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, D, D, E, E, E, F, W, W, W, W }, // Row 10
	{ F, W, D, D, D, D, D, D, D, D, D, D, D, D, D, D, D, D, D, E, E, E, E, E, E, E, E, F, W, W, W, W }, // Row 11
	{ X, D, D, D, D, D, D, D, D, D, D, D, D, D, D, D, D, D, D, E, E, E, E, E, E, E, E, F, W, W, W, W }, // Row 12
	{ X, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, F, F, F, W, W, W, W, W }, // Row 13
	{ X, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, F, W, W, W, W, W, W, W }, // Row 14
	{ X, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, F, W, W, W, W, W, W, W }, // Row 15
	{ X, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, F, W, W, W, W, W, W, W }, // Row 16
	{ F, F, F, F, F, F, F, F, F, F, F, F, F, F, F, F, F, F, F, F, F, F, F, F, W, W, W, W, W, W, W, W }  // Row 17
};

const TileType g_Room2_1[g_GridHeight][g_GridWidth]{
	//  0  1  2  3  4  5  6  7  8  9 10 11 12 13 14 15 16 17 18 19 20 21 22 23 24 25 26 27 28 29 30 31
	{ W, F, F, F, F, F, F, F, F, F, F, F, F, F, F, F, F, F, F, F, F, F, F, F, F, F, F, F, F, F, F, W }, // Row 0
	{ F, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, F }, // Row 1
	{ F, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, F }, // Row 2
	{ F, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, C, E, F }, // Row 3
	{ F, E, E, E, E, E, E, F, F, F, F, F, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, F }, // Row 4
	{ F, E, E, E, E, E, E, F, F, F, F, F, F, F, F, F, E, E, E, E, E, E, E, E, E, F, F, F, F, F, F, F }, // Row 5
	{ F, E, E, E, E, E, E, E, E, E, E, F, W, W, W, W, F, E, E, E, E, E, E, E, E, F, W, W, W, W, W, W }, // Row 6
	{ F, F, F, F, F, E, E, E, E, E, E, E, F, F, F, F, W, F, F, F, F, L, E, E, E, E, F, F, W, W, W, W }, // Row 7
	{ F, F, F, F, W, F, E, E, E, E, E, E, E, E, E, E, F, W, W, W, F, L, E, E, E, E, E, E, F, W, W, W }, // Row 8
	{ X, E, E, E, F, W, F, E, E, E, E, E, E, E, E, E, F, F, F, W, F, L, E, E, E, E, E, E, E, F, F, W }, // Row 9
	{ X, E, E, E, E, F, F, F, E, E, E, E, E, E, E, E, E, E, E, F, F, L, E, E, E, E, E, E, E, E, E, F }, // Row 10
	{ X, E, E, E, E, E, E, F, F, E, E, E, E, E, E, E, E, E, E, F, F, L, E, E, E, E, E, E, E, E, E, F }, // Row 11
	{ X, E, E, E, E, E, E, F, F, F, F, F, F, F, F, E, E, E, E, F, F, F, F, F, F, E, E, E, E, E, E, I }, // Row 12
	{ X, E, E, E, E, E, E, F, F, F, F, F, F, F, F, E, E, E, E, E, E, F, F, W, F, E, E, E, E, E, E, I }, // Row 13
	{ X, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, F, W, F, F, L, E, E, E, I }, // Row 14
	{ X, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, F, W, F, L, E, E, E, I }, // Row 15
	{ X, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, F, W, F, L, E, E, E, I }, // Row 16
	{ F, F, F, F, F, F, F, F, F, F, F, F, F, F, F, F, F, F, F, F, F, F, F, F, W, W, W, F, F, F, F, F }  // Row 17
};

const TileType g_Room2_2[g_GridHeight][g_GridWidth]{
	//  0  1  2  3  4  5  6  7  8  9 10 11 12 13 14 15 16 17 18 19 20 21 22 23 24 25 26 27 28 29 30 31
	{ W, F, F, F, F, F, F, F, F, F, F, F, F, F, F, F, F, F, F, F, F, F, F, F, F, F, W, W, W, W, W, W }, // Row 0
	{ F, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, F, W, W, W, W, W }, // Row 1
	{ F, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, F, F, W, W, W }, // Row 2
	{ F, E, E, E, E, C, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, F, W, W }, // Row 3
	{ F, E, E, E, E, E, E, E, E, E, F, F, F, F, F, F, F, F, F, F, L, E, E, E, E, E, E, E, E, E, F, W }, // Row 4
	{ F, E, E, E, F, F, F, E, E, E, F, F, F, F, F, F, F, F, F, F, E, E, E, E, E, E, C, E, E, E, F, W }, // Row 5
	{ F, E, E, E, F, W, F, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, F }, // Row 6
	{ F, E, E, E, F, W, F, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, F, F, F, F, F, E, E, E, F }, // Row 7
	{ F, E, E, E, F, W, F, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, F, F, F, F, F, F, E, E, E, F }, // Row 8
	{ X, E, E, E, F, W, F, E, E, E, E, E, E, E, E, E, E, E, E, E, E, F, E, E, E, E, E, E, E, E, E, F }, // Row 9
	{ X, E, E, E, F, W, F, E, E, E, E, E, E, E, E, E, E, E, E, E, F, F, E, E, E, E, E, E, E, E, E, F }, // Row 10
	{ X, E, E, E, F, W, F, F, F, F, F, L, E, E, E, E, F, F, F, F, F, E, E, E, E, E, E, E, E, E, E, F }, // Row 11
	{ X, E, E, E, F, W, F, F, F, F, F, L, E, E, E, E, F, F, F, F, F, E, E, E, E, E, E, E, E, E, E, I }, // Row 12
	{ X, E, E, E, F, W, F, E, E, E, E, L, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, I }, // Row 13
	{ X, E, E, E, F, W, F, E, E, E, E, L, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, I }, // Row 14
	{ X, E, E, E, F, W, F, E, E, E, E, L, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, I }, // Row 15
	{ X, E, E, E, F, W, F, E, E, E, E, L, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, I }, // Row 16
	{ F, F, F, F, W, W, W, F, F, F, F, F, F, F, F, F, F, F, F, F, F, F, F, F, F, F, F, F, F, F, F, F }  // Row 17
};

const TileType g_BossRoom[g_GridHeight][g_GridWidth]{
	//  0  1  2  3  4  5  6  7  8  9 10 11 12 13 14 15 16 17 18 19 20 21 22 23 24 25 26 27 28 29 30 31
	{ W, W, W, W, W, W, W, W, W, W, W, W, W, W, W, F, F, F, W, W, W, W, W, W, W, W, W, W, W, W, W, W }, // Row 0
	{ W, W, W, W, W, W, W, W, W, W, W, W, W, W, F, E, E, E, F, W, W, W, W, W, W, W, W, W, W, W, W, W }, // Row 1
	{ W, W, W, W, W, W, W, W, W, F, W, W, W, F, E, E, E, E, F, F, W, W, F, F, W, W, W, W, W, W, W, W }, // Row 2
	{ W, W, W, W, W, W, W, W, F, E, F, W, F, E, E, E, E, E, E, E, F, F, E, E, F, F, F, W, W, W, W, W }, // Row 3
	{ W, W, W, W, W, W, W, F, E, E, E, F, F, E, E, E, E, E, E, E, F, F, E, E, E, E, E, F, W, W, W, W }, // Row 4
	{ W, W, W, W, W, W, F, E, E, E, E, F, F, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, F, W, W, W }, // Row 5
	{ W, W, W, W, W, F, E, E, E, E, E, F, F, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, F, W, W }, // Row 6
	{ W, W, W, W, F, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, F, W }, // Row 7
	{ W, W, W, F, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, F }, // Row 8
	{ W, W, W, F, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, I }, // Row 9
	{ W, W, F, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, I }, // Row 10
	{ W, W, F, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, I }, // Row 11
	{ W, F, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, I }, // Row 12
	{ W, F, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, I }, // Row 13
	{ W, F, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, I }, // Row 14
	{ F, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, I }, // Row 15
	{ F, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, I }, // Row 16
	{ W, F, F, F, F, F, F, F, F, F, F, F, F, F, F, F, F, F, F, F, F, F, F, F, F, F, F, F, F, F, F, F }  // Row 17
};

#pragma endregion roomTemplates

#pragma region gameFunctions

// Load textures and initialize other resources here.
void Start()
{
	AllocateTileGrid();
	InitalizeSprites();
	LoadTextures();
	StartNewRun();
}

// Draw your game objects here.
void Draw()
{
	switch (g_GameState)
	{
	case GameState::victory:
		DrawVictoryScreen();
		return;

	case GameState::gameOver:
		DrawGameOverScreen();
		return;

	case GameState::playing:
		break;
	}

	utils::ClearBackground(21 / 255.0f, 15 / 255.0f, 10 / 255.0f);
	DrawTileMap();
	DrawTitleScreen(g_TitleScreenTextTexture, Point2f{ g_WindowWidth / 2.f, g_WindowHeight / 2.f });
	DrawEnemies();
	DrawAction(g_characterState, g_charPos, 7);
	DrawCoinScore(g_CoinScore);
	DrawPlayerSlash();
	DrawHealthBar();
	DrawBossHealthBar();
}

// Handle gameplay, movement and collisions here.
void Update(float elapsedSec)
{
	CheckGameState();

	if (g_GameState != GameState::playing)
	{
		return;
	}

	UpdateDamageTimer(elapsedSec);

	const float moveDirection{ GetMoveDirection() };

	AnimateTitleScreen(elapsedSec);

	UpdatePlayerMovement(elapsedSec, moveDirection);
	UpdateEnemies(elapsedSec);

	CheckGameState();

	if (g_GameState != GameState::playing)
	{
		return;
	}

	CheckCoinPickup();

	UpdateCombat();
	UpdatePlayerAttack(elapsedSec);

	CheckGameState();

	if (g_GameState != GameState::playing)
	{
		return;
	}

	UpdateRoomTransition();

	UpdatePlayerAnimation(elapsedSec, GetMoveDirection());
	UpdateFrame(g_Coin, elapsedSec);
}

// Delete textures and free other resources here.
void End()
{
	FreeTileGrid();
	FreeTextures();
}

#pragma endregion gameFunctions

#pragma region inputHandling

// Called once when a key is pressed.
void OnKeyDownEvent(SDL_Keycode key)
{
	switch (key)
	{
	case SDLK_a:
	case SDLK_LEFT:
		g_MoveLeft = true;
		break;
	case SDLK_d:
	case SDLK_RIGHT:
		g_MoveRight = true;
		break;
	case SDLK_w:
		g_ClimbHeld = true;
		//g_JumpRequested = true;
		break;
	case SDLK_r:
		// SDL sends repeated key-down events while a key is held.
		if (!g_RestartHeld)
		{
			g_RestartHeld = true;
			StartNewRun();
		}
		break;
	case SDLK_SPACE:
	case SDLK_UP:
		g_JumpRequested = true;
		break;
	default:
		break;
	}

	if (key == SDLK_i)
	{
		PrintGameInstructions();
	}
}

// Called once when a key is released.
void OnKeyUpEvent(SDL_Keycode key)
{
	switch (key)
	{
	case SDLK_a:
	case SDLK_LEFT:
		g_MoveLeft = false;
		break;
	case SDLK_d:
	case SDLK_RIGHT:
		g_MoveRight = false;
		break;
	case SDLK_w:
		g_ClimbHeld = false;
		break;
	case SDLK_r:
		g_RestartHeld = false;
		break;
	default:
		break;
	}
}

// Called whenever the mouse moves.
void OnMouseMotionEvent(const SDL_MouseMotionEvent& e)
{

}

// Called once when a mouse button is pressed.
void OnMouseDownEvent(const SDL_MouseButtonEvent& e)
{
	switch (e.type)
	{
	case SDL_MOUSEBUTTONDOWN:
		PlayerAttack();
		break;
	default:
		break;
	}
}

// Called once when a mouse button is released.
void OnMouseUpEvent(const SDL_MouseButtonEvent& e)
{
}

#pragma endregion inputHandling

#pragma region myFunctionDefinitions

void AllocateTileGrid() {
	g_pTileMap = new TileType * [g_GridHeight]; // creates an array of row pointers

	for (int row{ 0 }; row < g_GridHeight; ++row) { // repeats for all rows
		g_pTileMap[row] = new TileType[g_GridWidth]; // creates an array of 32 tiles for each row
	}
}

void FreeTileGrid() {
	for (int row{ 0 }; row < g_GridHeight; ++row) {
		delete[] g_pTileMap[row];
	}
	delete[] g_pTileMap;
	g_pTileMap = nullptr;
}

// Choose both variants independently, once per run, not every frame.
// The engine already seeds rand() in main.cpp.
void GenerateRoomRoute()
{
	g_RoomRoute[0] = RoomId::start;

	int randomRoom1{ rand() % 2 };
	if (randomRoom1 == 0)
	{
		g_RoomRoute[1] = RoomId::room1_1;
	}
	else
	{
		g_RoomRoute[1] = RoomId::room1_2;
	}

	int randomRoom2{ rand() % 2 };
	if (randomRoom2 == 0)
	{
		g_RoomRoute[2] = RoomId::room2_1;
	}
	else
	{
		g_RoomRoute[2] = RoomId::room2_2;
	}

	g_RoomRoute[3] = RoomId::boss;
}

void StartNewRun()
{
	g_GameState = GameState::playing;

	GenerateRoomRoute();

	g_CoinScore = 0;
	g_CurrentStage = 0;

	g_MoveLeft = false;
	g_MoveRight = false;
	g_ClimbHeld = false;

	ResetPlayerAttack();
	InitializeRoomEnemies();
	ResetPlayerHealth();

	LoadCurrentRoom(false);
	
}

// Copy a fixed room template into the already allocated dynamic tilemap.
void CopyRoomTemplate(const TileType room[g_GridHeight][g_GridWidth])
{
	for (int row{ 0 }; row < g_GridHeight; ++row)
	{
		for (int col{ 0 }; col < g_GridWidth; ++col)
		{
			g_pTileMap[row][col] = room[row][col];
		}
	}
}

void LoadCurrentRoom(bool spawnAtExit)
{
	switch (g_RoomRoute[g_CurrentStage])
	{
	case RoomId::start:
		CopyRoomTemplate(g_StartRoom);
		break;
	case RoomId::room1_1:
		CopyRoomTemplate(g_Room1_1);
		break;
	case RoomId::room1_2:
		CopyRoomTemplate(g_Room1_2);
		break;
	case RoomId::room2_1:
		CopyRoomTemplate(g_Room2_1);
		break;
	case RoomId::room2_2:
		CopyRoomTemplate(g_Room2_2);
		break;
	case RoomId::boss:
		CopyRoomTemplate(g_BossRoom);
		std::cout << "Boss arena reached (boss combat not implemented yet).\n";
		break;
	}

	SpawnPlayerInRoom(spawnAtExit);
	ResetPlayerAttack();
}

void SpawnPlayerInRoom(bool spawnAtExit)
{
	// When going backwards, appear just inside the previous room's exit.
	// The player must not overlap a door tile immediately after spawning.
	if (spawnAtExit)
	{
		if (g_CurrentStage == 0)
		{
			// Starting room: exit on the right, with ground at row 15.
			g_charPos = Point2f{ g_WindowWidth - tileSize - g_PlayerDrawSize,
				15.f * tileSize - g_PlayerDrawSize };
			g_FacingRight = false;
		}
		else
		{
			// Rooms 1 and 2: exit on the left, with ground at row 17.
			g_charPos = Point2f{ tileSize, 17.f * tileSize - g_PlayerDrawSize };
			g_FacingRight = true;
		}
	}
	else if (g_CurrentStage == 0)
	{
		g_charPos = Point2f{ 300.f, 300.f };
		g_FacingRight = true;
	}
	else if (g_CurrentStage == 1)
	{
		// Upper-left entrance of either Room 1 variant.
		g_charPos = Point2f{ tileSize, 5.f * tileSize - g_PlayerDrawSize };
		g_FacingRight = true;
	}
	else
	{
		// Lower-right entrance of either Room 2 variant and the boss arena.
		g_charPos = Point2f{ g_WindowWidth - tileSize - g_PlayerDrawSize,
			17.f * tileSize - g_PlayerDrawSize };
		g_FacingRight = false;
	}

	g_PlayerVelocityY = 0.f;
	g_JumpRequested = false;
	g_IsGrounded = false;
	g_IsClimbing = false;
	g_characterState = CharState::idle;
	g_CharacterIdle.currentFrame = 0;
	g_CharacterIdle.accumulatedTime = 0.f;
}

bool PlayerTouchesTile(TileType tileType)
{
	// Check only cells overlapped by the player's collision rectangle.
	const int firstRow{ static_cast<int>(g_charPos.y / tileSize) };
	const int lastRow{ static_cast<int>((g_charPos.y + g_PlayerDrawSize - 0.001f) / tileSize) };
	const int firstCol{ static_cast<int>(g_charPos.x / tileSize) };
	const int lastCol{ static_cast<int>((g_charPos.x + g_PlayerDrawSize - 0.001f) / tileSize) };

	for (int row{ firstRow }; row <= lastRow; ++row)
	{
		for (int col{ firstCol }; col <= lastCol; ++col)
		{
			if (row >= 0 && row < g_GridHeight && col >= 0 && col < g_GridWidth &&
				g_pTileMap[row][col] == tileType)
			{
				return true;
			}
		}
	}
	return false;
}

void UpdateRoomTransition()
{
	// Exit leads forward; entrance leads backward. The route stays the same.
	if (g_CurrentStage < g_RoomCount - 1 && PlayerTouchesTile(TileType::exit))
	{
		++g_CurrentStage;
		LoadCurrentRoom(false);
	}
	else if (g_CurrentStage > 0 && PlayerTouchesTile(TileType::playerSpawn))
	{
		--g_CurrentStage;
		LoadCurrentRoom(true);
	}
}

void InitalizeSprites()
{
	// character idle(no movement) sprite
	g_CharacterIdle.cols = 2;
	g_CharacterIdle.frames = 2;
	g_CharacterIdle.frameTime = 0.35f;
	g_CharacterIdle.accumulatedTime = 0.f;
	g_CharacterIdle.currentFrame = 0;

	// character run sprite
	g_CharacterRun.cols = 5;
	g_CharacterRun.frames = 5;
	g_CharacterRun.frameTime = 0.1f;
	g_CharacterRun.accumulatedTime = 0.f;
	g_CharacterRun.currentFrame = 0;

	// character jump sprite
	g_CharacterJump.cols = 4;
	g_CharacterJump.frames = 4;
	g_CharacterJump.frameTime = 0.12f;
	g_CharacterJump.accumulatedTime = 0.f;
	g_CharacterJump.currentFrame = 0;

	// Existing climb sprite sheet contains two frames.
	g_CharacterClimb.cols = 2;
	g_CharacterClimb.frames = 2;
	g_CharacterClimb.frameTime = 0.15f;
	g_CharacterClimb.accumulatedTime = 0.f;
	g_CharacterClimb.currentFrame = 0;

	// coin sprite
	g_Coin.cols = 4;
	g_Coin.frames = 4;
	g_Coin.frameTime = 0.15f;
	g_Coin.accumulatedTime = 0.f;
	g_Coin.currentFrame = 0;

	// enemies sprite
	g_Slime.cols = 3;
	g_Slime.frames = 3;
	g_Slime.frameTime = 0.2f;
	g_Slime.accumulatedTime = 0;
	g_Slime.currentFrame = 0;

	g_ShroomRun.cols = 8;
	g_ShroomRun.frames = 8;
	g_ShroomRun.frameTime = 0.2f;
	g_ShroomRun.accumulatedTime = 0;
	g_ShroomRun.currentFrame = 0;

	g_ShroomAttack.cols = 6;
	g_ShroomAttack.frames = 6;
	g_ShroomAttack.frameTime = 0.1f;
	g_ShroomAttack.accumulatedTime = 0;
	g_ShroomAttack.currentFrame = 0;

	g_ShroomIdle.cols = 6;
	g_ShroomIdle.frames = 6;
	g_ShroomIdle.frameTime = 0.2f;
	g_ShroomIdle.accumulatedTime = 0;
	g_ShroomIdle.currentFrame = 0;


}

void LoadSpriteTextures(Sprite& sprite, const std::string& rightFilePath, const std::string& leftFilePath)
{
	bool rightLoaded{ utils::TextureFromFile(rightFilePath, sprite.texture) };
	bool leftLoaded{ utils::TextureFromFile(leftFilePath, sprite.leftTexture) };

	if (!rightLoaded || !leftLoaded)
	{
		std::cout << "Error loading character sprite: " << rightFilePath << '\n';
	}
}

void LoadTextures()
{
	// Load the nine existing terrain textures.
	for (int idx{ 0 }; idx < nrTiles; ++idx)
	{
		std::string grassTileFilePath{ "./grassTiles/tile_000" + std::to_string(idx + 1) + ".png" };
		std::string dirtTileFilePath{ "./dirtTiles/tile_000" + std::to_string(idx + 1) + ".png" };
		bool isLoaded{ utils::TextureFromFile(grassTileFilePath, g_arrGrassTileTextures[idx]) };
		if (!isLoaded)
		{
			std::cout << "Error loading texture: " << grassTileFilePath << '\n';
		}

		isLoaded =  utils::TextureFromFile(dirtTileFilePath, g_arrDirtTileTextures[idx]);
		if (!isLoaded)
		{
			std::cout << "Error loading texture: " << grassTileFilePath << '\n';
		}
	}

	// Each animation has two versions: the original, and a mirrored copy.
	LoadSpriteTextures(g_CharacterIdle,
		"./character_sprite/character_idle_sprite.png",
		"./character_sprite/character_idle_sprite_left.png");

	LoadSpriteTextures(g_CharacterRun,
		"./character_sprite/character_run_sprite.png",
		"./character_sprite/character_run_sprite_left.png");

	LoadSpriteTextures(g_CharacterJump,
		"./character_sprite/character_jump_sprite.png",
		"./character_sprite/character_jump_sprite_left.png");

	LoadSpriteTextures(g_CharacterClimb,
		"./character_sprite/character_climb_sprite.png",
		"./character_sprite/character_climb_sprite_left.png");

	// enemie textures 
	LoadSpriteTextures(g_ShroomRun,
		"./enemy_sprites/shroom_Run.png", 
		"./enemy_sprites/shroom_RunL.png");

	LoadSpriteTextures(g_ShroomIdle,
		"./enemy_sprites/shroom_Idle.png", 
		"./enemy_sprites/shroom_IdleL.png");

	LoadSpriteTextures(g_ShroomAttack,
		"./enemy_sprites/shroom_Attack.png", 
		"./enemy_sprites/shroom_AttackL.png");

	LoadSpriteTextures(g_Slime,
		"./enemy_sprites/slime_sprite.png",
		"./enemy_sprites/slime_sprite.png");

	LoadTextTexture();

	// terain detail textures
	utils::TextureFromFile("./terainTiles/ladder_tile.png", g_ladderTexture);
	utils::TextureFromFile("./terainTiles/coin_sprite.png", g_Coin.texture);

	utils::TextureFromFile(".endscreens/victorytexture.png", g_VictoryTexture);

	utils::TextureFromFile(".endscreens/gameovertexture.png", g_GameOverTexture);
}

void FreeSpriteTextures(Sprite& sprite)
{
	utils::DeleteTexture(sprite.texture);
	utils::DeleteTexture(sprite.leftTexture);
}

void LoadTextTexture()
{
	std::string textFontPath{ "./The Wildeast.ttf" };
	bool hasLoadedTextureFont{
		TextureFromString(
			"Alberts's Wild Adventure",
			textFontPath,
			72,
			g_textColor,
			g_TitleScreenTextTexture
		)
	};
}

void AnimateTitleScreen(float elapsedSec)
{
	const float aniSpeed{ 0.25f };
	if (g_titleAlpha > 0.0f)
	{
		g_titleAlpha -= aniSpeed * elapsedSec;
		if (g_titleAlpha < 0.0f)
		{
			g_titleAlpha = 0.0f;
		}
	}
}

void PrintGameInstructions()
{
	std::cout << "\033[1;1;33m-----------------------------------\n"
		<< "Albert's Wild Adventure\n"
		<< "-----------------------------------\033[0m\n\n"
		<< "\033[1;1;31m=====================\n"
		<< "Game controls (WAD)\n"
		<< "=====================\033[0m\n\n"
		<< "\033[36m"
		<< "A/D - Move left to right\n"
		<< "W - Climb\n"
		<< "Space - Jump\n"
		<< "Left click - Attack\n\n"
		<< "\033[0m"
		<< "Help Albert defeat the Silly Slime! \n";
}

void DrawTitleScreen(utils::Texture texture, Point2f position)
{
	if (g_titleAlpha <= 0.0f)
	{
		return; // Completely hidden once faded out — will never reappear
	}
	const Point2f centeredPos{
		position.x - texture.width / 2,
		position.y - texture.height / 2
	};

	DrawTexture(texture, centeredPos);
}

void FreeTextures()
{
	for (int idx{ 0 }; idx < nrTiles; ++idx)
	{
		utils::DeleteTexture(g_arrGrassTileTextures[idx]);
		utils::DeleteTexture(g_arrDirtTileTextures[idx]);
	}

	// Player textures
	FreeSpriteTextures(g_CharacterIdle);
	FreeSpriteTextures(g_CharacterRun);
	FreeSpriteTextures(g_CharacterJump);
	FreeSpriteTextures(g_CharacterClimb);

	// Mushroom textures
	FreeSpriteTextures(g_ShroomAttack);
	FreeSpriteTextures(g_ShroomIdle);
	FreeSpriteTextures(g_ShroomRun);

	// Boss texture
	utils::DeleteTexture(g_Slime.texture);

	// Terrain details
	utils::DeleteTexture(g_ladderTexture);
	utils::DeleteTexture(g_Coin.texture);
	utils::DeleteTexture(g_TitleScreenTextTexture);

	// endscreens
	utils::DeleteTexture(g_VictoryTexture);
	utils::DeleteTexture(g_GameOverTexture);
	
}

void DrawTileMap()
{
	//draws tiles from array
	Point2f coord{ 0, 0 };
	for (int row{ 0 }; row < g_GridHeight; ++row)
	{
		coord.y = row * tileSize;
		for (int col{ 0 }; col < g_GridWidth; ++col)
		{
			coord.x = col * tileSize;
			TileType currentTile{ g_pTileMap[row][col] };
			DrawTile(currentTile, coord, row, col);
		}
	}
}

// Checks neigbour tiles and draws tile accordingly
void DrawTile(TileType currentTile, Point2f coord, int row, int col)
{
	Rectf dstRect{
		coord.x, coord.y,
		tileSize, tileSize
	};
	Rectf srcRect{
		0, 0,
		g_arrGrassTileTextures[0].width, g_arrGrassTileTextures[0].width
	};

	TileType tileAbove{ currentTile };
	TileType tileBellow{ currentTile };
	TileType tileLeft{ currentTile };
	TileType tileRight{ currentTile };

	if (row - 1 >= 0)
	{
		tileAbove = g_pTileMap[row - 1][col];
	}
	if (row + 1 < g_GridHeight)
	{
		tileBellow = g_pTileMap[row + 1][col];
	}
	if (col - 1 >= 0)
	{
		tileLeft = g_pTileMap[row][col - 1];
	}
	if (col + 1 < g_GridWidth)
	{
		tileRight = g_pTileMap[row][col + 1];
	}


	// Doors are non-solid, just like empty tiles.
	if (tileAbove == TileType::exit || tileAbove == TileType::playerSpawn)
	{
		tileAbove = TileType::empty;
	}
	if (tileBellow == TileType::exit || tileBellow == TileType::playerSpawn)
	{
		tileBellow = TileType::empty;
	}
	if (tileLeft == TileType::exit || tileLeft == TileType::playerSpawn)
	{
		tileLeft = TileType::empty;
	}
	if (tileRight == TileType::exit || tileRight == TileType::playerSpawn)
	{
		tileRight = TileType::empty;
	}

	switch (currentTile)
	{

	case TileType::floor:

		utils::DrawTexture(g_arrGrassTileTextures[4], dstRect, srcRect);

		// horizontal floor tiles
		if ((currentTile == tileLeft || tileLeft == TileType::wall) && 
			(currentTile == tileRight || tileRight == TileType::wall) && 
			(tileAbove == TileType::empty || tileAbove == TileType::ladder))
		{
			utils::DrawTexture(g_arrGrassTileTextures[1], dstRect, srcRect);
		}
		if ((currentTile == tileLeft || tileLeft == TileType::wall) &&
			(currentTile == tileRight || tileRight == TileType::wall) && 
			(tileBellow == TileType::empty || tileBellow == TileType::ladder))
		{
			utils::DrawTexture(g_arrGrassTileTextures[7], dstRect, srcRect);
		}

		//vert tiles
		if ((currentTile == tileAbove || tileAbove == TileType::wall ) && (currentTile == tileBellow || tileBellow == TileType::wall) &&
			(tileRight == TileType::wall || tileRight == TileType::floor)) //left vert tile
		{
			utils::DrawTexture(g_arrGrassTileTextures[3], dstRect, srcRect);
		}
		if ((currentTile == tileAbove || tileAbove == TileType::wall) && (currentTile == tileBellow || tileBellow == TileType::wall) &&
			(tileLeft == TileType::wall || tileLeft == TileType::floor))
		{
			utils::DrawTexture(g_arrGrassTileTextures[5], dstRect, srcRect);
		}

		// corner tiles
		if (tileAbove == TileType::empty &&
			(tileLeft == TileType::empty || tileLeft == TileType::ladder))
		{
			utils::DrawTexture(g_arrGrassTileTextures[0], dstRect, srcRect);
		}
		if (tileAbove == TileType::empty && 
			(tileRight == TileType::empty || tileRight == TileType::ladder))
		{
			utils::DrawTexture(g_arrGrassTileTextures[2], dstRect, srcRect);
		}
		if (tileBellow == TileType::empty &&
			(tileLeft == TileType::empty || tileLeft == TileType::ladder))
		{
			utils::DrawTexture(g_arrGrassTileTextures[6], dstRect, srcRect);
		}
		if (tileBellow == TileType::empty && 
			(tileRight == TileType::empty || tileRight == TileType::ladder))
		{
			utils::DrawTexture(g_arrGrassTileTextures[8], dstRect, srcRect);
		}
		break;

	case TileType::dirt:
		utils::DrawTexture(g_arrDirtTileTextures[4], dstRect, srcRect);

		// horizontal dirt tiles
		if ((currentTile == tileLeft || tileLeft == TileType::wall) &&
			(currentTile == tileRight || tileRight == TileType::wall) &&
			(tileAbove == TileType::empty || tileAbove == TileType::ladder))
		{
			utils::DrawTexture(g_arrDirtTileTextures[1], dstRect, srcRect);
		}
		if ((currentTile == tileLeft || tileLeft == TileType::wall) &&
			(currentTile == tileRight || tileRight == TileType::wall) &&
			(tileBellow == TileType::empty || tileBellow == TileType::ladder))
		{
			utils::DrawTexture(g_arrDirtTileTextures[7], dstRect, srcRect);
		}

		//vert tiles
		if ((currentTile == tileAbove || tileAbove == TileType::wall) && (currentTile == tileBellow || tileBellow == TileType::wall) &&
			(tileRight == TileType::wall || tileRight == TileType::dirt)) //left vert tile
		{
			utils::DrawTexture(g_arrDirtTileTextures[3], dstRect, srcRect);
		}
		if ((currentTile == tileAbove || tileAbove == TileType::wall) && (currentTile == tileBellow || tileBellow == TileType::wall) &&
			(tileLeft == TileType::wall || tileLeft == TileType::dirt))
		{
			utils::DrawTexture(g_arrDirtTileTextures[5], dstRect, srcRect);
		}

		// corner tiles
		if (tileAbove == TileType::empty &&
			(tileLeft == TileType::empty || tileLeft == TileType::ladder))
		{
			utils::DrawTexture(g_arrDirtTileTextures[0], dstRect, srcRect);
		}
		if (tileAbove == TileType::empty &&
			(tileRight == TileType::empty || tileRight == TileType::ladder))
		{
			utils::DrawTexture(g_arrDirtTileTextures[2], dstRect, srcRect);
		}
		if (tileBellow == TileType::empty &&
			(tileLeft == TileType::empty || tileLeft == TileType::ladder))
		{
			utils::DrawTexture(g_arrDirtTileTextures[6], dstRect, srcRect);
		}
		if (tileBellow == TileType::empty &&
			(tileRight == TileType::empty || tileRight == TileType::ladder))
		{
			utils::DrawTexture(g_arrDirtTileTextures[8], dstRect, srcRect);
		}
		break;

	case TileType::wall:
		utils::DrawTexture(g_arrGrassTileTextures[4], dstRect, srcRect);
		break;

	case TileType::ladder:
			utils::DrawTexture(g_ladderTexture, dstRect, srcRect);
			break;
	case TileType::coin:
		DrawCoin(dstRect);
		break;

	// Doors keep their tile types for transitions, but are not drawn.
	case TileType::exit:
	case TileType::playerSpawn:
	case TileType::empty:
		break;
	default:
		break;
	}
}

void DrawCoin(Rectf& dstRect)
{
	const float scaler{ 0.7f };
	const int cols{ g_Coin.cols };
	const int col{ g_Coin.currentFrame };
	const float frameWidth{ g_Coin.texture.width / cols};
	const float frameHeight{ g_Coin.texture.height };

	const Rectf srcRect{
		frameWidth * g_Coin.currentFrame,
		frameHeight,
		frameWidth,
		frameHeight
	};

	// make the coin smaller
	dstRect.width *= scaler;
	dstRect.height *= scaler;

	utils::DrawTexture(g_Coin.texture, dstRect, srcRect);
}

void DrawCoinScore(int nrCoins)
{
	float offsetX{ 200.f }; // health bar width
	float offsetY{ 15.f }; 
	Point2f coinCoord{ offsetX, offsetY };
	for (int coins{}; coins < nrCoins; ++coins)
	{
		coinCoord.x += tileSize;
		Rectf dstRect{
			
			coinCoord.x,
			coinCoord.y,
			tileSize,
			tileSize
		};
		DrawCoin(dstRect);
	}
}

// Return -1 for left, 1 for right, and 0 when there is no horizontal input.
float GetMoveDirection()
{
	float moveDirection{};

	if (g_MoveLeft)
	{
		moveDirection -= 1.f;
	}
	if (g_MoveRight)
	{
		moveDirection += 1.f;
	}

	return moveDirection;
}

// Update the player's position in small steps to reduce the chance of passing through tiles.
void UpdatePlayerMovement(float elapsedSec, float moveDirection)
{
	float remainingTime{ elapsedSec };
	const float maxPhysicsStep{ 1.f / 60.f };

	while (remainingTime > 0.f)
	{
		float stepTime{ remainingTime };
		if (stepTime > maxPhysicsStep)
		{
			stepTime = maxPhysicsStep;
		}

		UpdatePlayerHorizontalMovement(stepTime, moveDirection);
		if (!UpdatePlayerClimb(stepTime))
		{
			HandlePlayerJump();
			UpdatePlayerVerticalMovement(stepTime);
		}

		remainingTime -= stepTime;
	}
}

// Move horizontally, keep the player inside the window, then resolve wall collisions.
void UpdatePlayerHorizontalMovement(float stepTime, float moveDirection)
{
	if (moveDirection < 0.f)
	{
		g_FacingRight = false;
	}
	else if (moveDirection > 0.f)
	{
		g_FacingRight = true;
	}

	g_charPos.x += moveDirection * g_PlayerMoveSpeed * stepTime;

	if (g_charPos.x < 0.f)
	{
		g_charPos.x = 0.f;
	}
	if (g_charPos.x > g_WindowWidth - g_PlayerDrawSize)
	{
		g_charPos.x = g_WindowWidth - g_PlayerDrawSize;
	}

	ResolveHorizontalCollision(moveDirection);
}

// Detect a wall directly against either side of the player's collision box.
int GetClimbWallDirection()
{
	const int firstRow{ static_cast<int>(g_charPos.y / tileSize) };
	const int lastRow{ static_cast<int>((g_charPos.y + g_PlayerDrawSize - 0.001f) / tileSize) };
	const int leftCol{ static_cast<int>((g_charPos.x - 0.5f) / tileSize) };
	const int rightCol{ static_cast<int>((g_charPos.x + g_PlayerDrawSize + 0.5f) / tileSize) };

	for (int row{ firstRow }; row <= lastRow; ++row)
	{
		if (g_charPos.x > 0.5f && IsLadder(row, leftCol))
		{
			return -1;
		}
		if (g_charPos.x + g_PlayerDrawSize < g_WindowWidth - 0.5f &&
			IsLadder(row, rightCol))
		{
			return 1;
		}
	}
	return 0;
}

// Hold W against a wall to climb. Keep the original jump behaviour otherwise.
bool UpdatePlayerClimb(float stepTime)
{
	g_IsClimbing = false;
	if (!g_ClimbHeld || g_CurrentStage == 0 || g_CurrentStage == g_RoomCount - 1)
	{
		return false;
	}

	if (!IsPlayerOnLadder())
	{
		return false;
	}

	g_IsClimbing = true;
	g_JumpRequested = false;
	g_PlayerVelocityY = -g_PlayerClimbSpeed;
	g_charPos.y += g_PlayerVelocityY * stepTime;
	ResolveVerticalCollision();
	if (g_charPos.y < 0.f)
	{
		g_charPos.y = 0.f;
	}

	g_PlayerVelocityY = 0.f;
	return true;
}

// Start a jump only when grounded. The request is consumed after this check.
void HandlePlayerJump()
{
	if (g_JumpRequested && g_IsGrounded)
	{
		g_PlayerVelocityY = -g_PlayerJumpSpeed;
		g_IsGrounded = false;
	}

	g_JumpRequested = false;
}

// Apply gravity, move vertically, resolve tile collisions, and clamp to the window.
void UpdatePlayerVerticalMovement(float stepTime)
{
	g_PlayerVelocityY += g_PlayerGravity * stepTime;
	g_charPos.y += g_PlayerVelocityY * stepTime;
	ResolveVerticalCollision();

	if (g_charPos.y < 0.f)
	{
		g_charPos.y = 0.f;
		if (g_PlayerVelocityY < 0.f)
		{
			g_PlayerVelocityY = 0.f;
		}
	}

	if (g_charPos.y > g_WindowHeight - g_PlayerDrawSize)
	{
		g_charPos.y = g_WindowHeight - g_PlayerDrawSize;
		g_PlayerVelocityY = 0.f;
		g_IsGrounded = true;
	}
}

// Select idle, run, or jump animation and advance its frames.
void UpdatePlayerAnimation(float elapsedSec, float moveDirection)
{
	CharState newState{ CharState::idle };

	if (g_IsClimbing)
	{
		newState = CharState::climb;
	}
	else if (!g_IsGrounded)
	{
		newState = CharState::jump;
	}
	else if (moveDirection != 0.f)
	{
		newState = CharState::run;
	}

	bool resetAnimation{ newState != g_characterState };
	g_characterState = newState;

	switch (g_characterState)
	{
	case CharState::idle:
		UpdateSpriteAnimation(g_CharacterIdle, elapsedSec, resetAnimation);
		break;
	case CharState::run:
		UpdateSpriteAnimation(g_CharacterRun, elapsedSec, resetAnimation);
		break;
	case CharState::jump:
		UpdateSpriteAnimation(g_CharacterJump, elapsedSec, resetAnimation);
		break;
	case CharState::climb:
		UpdateSpriteAnimation(g_CharacterClimb, elapsedSec, resetAnimation);
		break;
	}

}

// Floor and wall tiles block the player's movement. Empty tiles are passable.
bool IsSolidTile(int row, int col)
{
	if (row < 0 || row >= g_GridHeight || col < 0 || col >= g_GridWidth)
	{
		return false;
	}

	const TileType tile{ g_pTileMap[row][col] };
	return tile == TileType::floor || tile == TileType::wall || tile == TileType::dirt;
}

bool IsLadder(int row, int col)
{
	if (row < 0 || row >= g_GridHeight || col < 0 || col >= g_GridWidth)
	{
		return false;
	}

	const TileType tile{ g_pTileMap[row][col] };
	return tile == TileType::ladder;
}

bool IsPlayerOnLadder()
{
	const int firstRow{ static_cast<int>(g_charPos.y / tileSize) };
	const int lastRow{ static_cast<int>((g_charPos.y + g_PlayerDrawSize - 0.001f) / tileSize) };
	const int firstCol{ static_cast<int>(g_charPos.x / tileSize) };
	const int lastCol{ static_cast<int>((g_charPos.x + g_PlayerDrawSize - 0.001f) / tileSize) };

	for (int row{ firstRow }; row <= lastRow; ++row)
	{
		for (int col{ firstCol }; col <= lastCol; ++col)
		{
			if (IsLadder(row, col))
			{
				return true;
			}
		}
	}

	return false;
}

void CheckCoinPickup()
{
	const float scaler{ 0.7f };
	float charRight{ g_charPos.x + g_PlayerDrawSize };
	float charBottom{ g_charPos.y + g_PlayerDrawSize };

	for (int row{ 0 }; row < g_GridHeight; ++row)
	{
		for (int col{ 0 }; col < g_GridWidth; ++col)
		{
			if (g_pTileMap[row][col] != TileType::coin)
			{
				continue;
			}
			const Rectf coinRect{
				col* tileSize,
				row* tileSize,
				tileSize* scaler,
				tileSize* scaler 
			};
			const float coinRight{ coinRect.left + coinRect.width };
			const float coinBottom{ coinRect.top + coinRect.height };

			bool overlapX{ g_charPos.x < coinRight && charRight > coinRect.left };
			bool overlapY{ g_charPos.y < coinBottom && charBottom > coinRect.top };

			if (overlapX && overlapY)
			{
				g_pTileMap[row][col] = TileType::empty;
				g_CoinScore++;
				
			}
		}
	}
}

void ResolveHorizontalCollision(float moveDirection)
{
	if (moveDirection == 0.f)
	{
		return;
	}

	const int firstRow{ static_cast<int>(g_charPos.y / tileSize) };
	const int lastRow{ static_cast<int>((g_charPos.y + g_PlayerDrawSize - 0.001f) / tileSize) };

	if (moveDirection > 0.f)
	{
		const int col{ static_cast<int>((g_charPos.x + g_PlayerDrawSize - 0.001f) / tileSize) };
		for (int row{ firstRow }; row <= lastRow; ++row)
		{
			if (IsSolidTile(row, col))
			{
				g_charPos.x = col * tileSize - g_PlayerDrawSize;
			}
		}
	}
	else
	{
		const int col{ static_cast<int>(g_charPos.x / tileSize) };
		for (int row{ firstRow }; row <= lastRow; ++row)
		{
			if (IsSolidTile(row, col))
			{
				g_charPos.x = (col + 1) * tileSize;
			}
		}
	}
}

void ResolveVerticalCollision()
{
	g_IsGrounded = false;

	const int firstCol{ static_cast<int>(g_charPos.x / tileSize) };
	const int lastCol{ static_cast<int>((g_charPos.x + g_PlayerDrawSize - 0.001f) / tileSize) };

	if (g_PlayerVelocityY > 0.f)
	{
		const int row{ static_cast<int>((g_charPos.y + g_PlayerDrawSize - 0.001f) / tileSize) };
		for (int col{ firstCol }; col <= lastCol; ++col)
		{
			if (IsSolidTile(row, col))
			{
				g_charPos.y = row * tileSize - g_PlayerDrawSize;
				g_PlayerVelocityY = 0.f;
				g_IsGrounded = true;
			}
		}
	}
	else if (g_PlayerVelocityY < 0.f)
	{
		const int row{ static_cast<int>(g_charPos.y / tileSize) };
		for (int col{ firstCol }; col <= lastCol; ++col)
		{
			if (IsSolidTile(row, col))
			{
				g_charPos.y = (row + 1) * tileSize;
				g_PlayerVelocityY = 0.f;
			}
		}
	}
}

void UpdateSpriteAnimation(Sprite& sprite, float elapsedSec, bool resetAnimation)
{
	if (resetAnimation)
	{
		sprite.currentFrame = 0;
		sprite.accumulatedTime = 0.f;
	}

	UpdateFrame(sprite, elapsedSec);
}

void UpdateFrame(Sprite& sprite, float elapsedSec)
{
	sprite.accumulatedTime += elapsedSec;

	// The while loop can advance more than one frame if a frame takes unusually long.
	while (sprite.accumulatedTime >= sprite.frameTime)
	{
		sprite.accumulatedTime -= sprite.frameTime;
		++sprite.currentFrame;

		if (sprite.currentFrame >= sprite.frames)
		{
			sprite.currentFrame = 0;
		}
	}
}

void DrawAction(CharState state, Point2f position, int scaler)
{
	switch (state)
	{
	case CharState::idle:
		DrawSprite(g_CharacterIdle, state, position, scaler);
		break;
	case CharState::run:
		DrawSprite(g_CharacterRun, state, position, scaler);
		break;
	case CharState::jump:
		DrawSprite(g_CharacterJump, state, position, scaler);
		break;
	case CharState::climb:
		DrawSprite(g_CharacterClimb, state, position, scaler);
		break;
	}
}

void DrawSprite(const Sprite& sprite, CharState state, Point2f position, int scaler)
{
	if (sprite.texture.id == 0 || sprite.cols <= 0 || sprite.frames <= 0)
	{
		return;
	}

	// Integer division and modulo find the current frame in the sheet.
	const int rows{ sprite.frames / sprite.cols };
	const int row{ sprite.currentFrame / sprite.cols };
	const int col{ sprite.currentFrame % sprite.cols };

	float frameWidth{ sprite.texture.width / sprite.cols };
	const float frameHeight{ sprite.texture.height / rows };
	float sourceX{ frameWidth * col };
	float drawWidth{ frameWidth * scaler };

	// The existing climb sheet has two frames: 8 pixels and 7 pixels wide.
	if (state == CharState::climb)
	{
		sourceX = col * 8.f;
		frameWidth = 8.f;
		if (col == 1)
		{
			frameWidth = 7.f;
		}
		drawWidth = 8.f * scaler;
	}

	Rectf destRect{ position.x, position.y, drawWidth, frameHeight * scaler };
	Rectf srcRect{ sourceX, frameHeight * row, frameWidth, frameHeight };

	if (g_FacingRight)
	{
		utils::DrawTexture(sprite.texture, destRect, srcRect);
	}
	else if (sprite.leftTexture.id != 0)
	{
		utils::DrawTexture(sprite.leftTexture, destRect, srcRect);
	}
	else {
		utils::DrawTexture(sprite.texture, destRect, srcRect);
	}
}

void ResetPlayerHealth()
{
	g_currentHealth = g_MaxHealth;
	g_DamageTimer = 0.f;
}

void DrawHealthBar()
{
	const float x{ 16.f };
	const float y{ 16.f };
	const float barWidth{ 200.f };
	const float barHeight{ 20.f };

	const float healthRatio{ g_currentHealth / g_MaxHealth };

	utils::SetColor(0.76f, 0.68f, 0.55f);
	utils::FillRect(x - 2.f, y - 2.f, barWidth + 4.f, barHeight + 4.f);

	utils::SetColor(0.22f, 0.11f, 0.11f);
	utils::FillRect(x, y, barWidth, barHeight);

	utils::SetColor(0.75f, 0.22f, 0.22f);
	utils::FillRect(x, y, barWidth * healthRatio, barHeight);
}

void DamagePlayer(float damage)
{
	if (damage <= 0.f || g_currentHealth <= 0.f || g_DamageTimer > 0.f)
	{
		return;
	}

	g_currentHealth -= damage;
	g_DamageTimer = g_DamageCooldown;

	if (g_currentHealth < 0.f)
	{
		g_currentHealth = 0.f;
		std::cout << "Game Over! Press R to restart.\n";
	}
}

void UpdateDamageTimer(float elapsedSec)
{
	if (g_DamageTimer > 0.f)
	{
		g_DamageTimer -= elapsedSec;

		if (g_DamageTimer < 0.f)
		{
			g_DamageTimer = 0.f;
		}
	}
}

bool IsPlayerDead() {
	return g_currentHealth <= 0.f;
}

void PlayerAttack() {
	if (IsPlayerDead() || g_IsAttacking ||
		g_AttackCooldownTimer > 0.f)
	{
		return;
	}
	g_HasAttackHit = false;

	g_IsAttacking = true;
	g_AttackTimer = g_PlayerAttackDuration;
	g_AttackCooldownTimer = g_PlayerAttackCooldown;

	std::cout << "Player attacked!\n";
}

void UpdatePlayerAttack(float elapsedSec) {
	if (g_IsAttacking)
	{
		g_AttackTimer -= elapsedSec;

		if (g_AttackTimer <= 0.f)
		{
			g_AttackTimer = 0.f;
			g_IsAttacking = false;
		}
	}

	if (g_AttackCooldownTimer > 0.f)
	{
		g_AttackCooldownTimer -= elapsedSec;

		if (g_AttackCooldownTimer < 0.f)
		{
			g_AttackCooldownTimer = 0.f;
		}
	}
}

Rectf GetPlayerAttackHitbox() {
	Rectf hitbox
	{
		g_charPos.x,
		g_charPos.y,
		g_PlayerAttackRange,
		g_PlayerDrawSize
	};

	if (g_FacingRight)
	{
		hitbox.left = g_charPos.x + g_PlayerDrawSize;
	}

	else
	{
		hitbox.left = g_charPos.x - g_PlayerAttackRange;
	}

	return hitbox;
}

void DrawAttackHitbox() {
	if (!g_IsAttacking || IsPlayerDead())
	{
		return;
	}

	const Rectf hitbox{ GetPlayerAttackHitbox() };

	utils::SetColor(1.f, 0.f, 0.f, 0.4f);
	utils::FillRect(hitbox.left, hitbox.top,
		hitbox.width, hitbox.height);
}

void InitializeEnemy(Enemy& enemy, EnemyType type, Point2f position)
{
	enemy.position = position;
	enemy.type = type;

	switch (type)
	{
	case EnemyType::mushroom:
		enemy.size = g_EnemySize;
		enemy.maxHealth = g_EnemyMaxHealth;
		enemy.moveSpeed = g_EnemyMoveSpeed;
		enemy.attackDamage = g_EnemyAttackDamage;
		break;

	case EnemyType::slime:
		enemy.size = g_BossSize;
		enemy.maxHealth = g_BossMaxHealth;
		enemy.moveSpeed = g_BossMoveSpeed;
		enemy.attackDamage = g_BossAttackDamage;
		break;
	}

	enemy.currentHealth = enemy.maxHealth;
	enemy.isAlive = true;

	enemy.velocityY = 0.f;
	enemy.isGrounded = false;
	enemy.facingRight = true;
	enemy.isMoving = false;

	enemy.state = EnemyState::patrol;

	enemy.isAttacking = false;
	enemy.hasAttackHit = false;
	enemy.attackTimer = 0.f;
	enemy.attackCooldownTimer = 0.f;

	enemy.animationState = EnemyAnimationState::idle;
	enemy.currentFrame = 0;
	enemy.accumulatedTime = 0.f;

	if (enemy.type == EnemyType::slime)
	{
		InitializeBossBehaviour(enemy);
	}
}

void InitializeRoomEnemies()
{
	for (int stage{ 0 }; stage < g_RoomCount; ++stage)
	{
		g_EnemyCount[stage] = 0;

		for (int idx{ 0 }; idx < g_MaxEnemiesPerRoom; ++idx)
		{
			g_RoomEnemies[stage][idx] = Enemy{};
		}

		switch (g_RoomRoute[stage])
		{
		case RoomId::start:
			break;

		case RoomId::room1_1:
			g_EnemyCount[stage] = 2;

			InitializeEnemy(
				g_RoomEnemies[stage][0],
				EnemyType::mushroom,
				Point2f{ 160.f, 144.f });

			InitializeEnemy(
				g_RoomEnemies[stage][1],
				EnemyType::mushroom,
				Point2f{ 720.f, 624.f });

			break;

		case RoomId::room1_2:
			g_EnemyCount[stage] = 2;

			InitializeEnemy(
				g_RoomEnemies[stage][0],
				EnemyType::mushroom,
				Point2f{ 400.f, 144.f });

			InitializeEnemy(
				g_RoomEnemies[stage][1],
				EnemyType::mushroom,
				Point2f{ 360.f, 384.f });

			break;

		case RoomId::room2_1:
			g_EnemyCount[stage] = 2;

			InitializeEnemy(
				g_RoomEnemies[stage][0],
				EnemyType::mushroom,
				Point2f{ 200.f, 624.f });

			InitializeEnemy(
				g_RoomEnemies[stage][1],
				EnemyType::mushroom,
				Point2f{ 640.f, 624.f });

			break;

		case RoomId::room2_2:
			g_EnemyCount[stage] = 2;

			InitializeEnemy(
				g_RoomEnemies[stage][0],
				EnemyType::mushroom,
				Point2f{ 520.f, 624.f });

			InitializeEnemy(
				g_RoomEnemies[stage][1],
				EnemyType::mushroom,
				Point2f{ 920.f, 624.f });

			break;

		case RoomId::boss:
			g_EnemyCount[stage] = 1;

			InitializeEnemy(
				g_RoomEnemies[stage][0],
				EnemyType::slime,
				Point2f{
					520.f,
					17.f * tileSize - g_BossSize
				});

			break;
		}
	}
}

void DrawEnemy(const Enemy& enemy)
{
	if (!enemy.isAlive)
	{
		return;
	}

	if (enemy.type == EnemyType::slime)
	{
		DrawEnemySprite(enemy, g_Slime);
		return;
	}

	switch (enemy.animationState)
	{
	case EnemyAnimationState::idle:
		DrawEnemySprite(enemy, g_ShroomIdle);
		break;

	case EnemyAnimationState::run:
		DrawEnemySprite(enemy, g_ShroomRun);
		break;

	case EnemyAnimationState::attack:
		DrawEnemySprite(enemy, g_ShroomAttack);
		break;
	}
}

void DrawEnemies()
{
	for (int idx{ 0 };
		idx < g_EnemyCount[g_CurrentStage];
		++idx)
	{
		const Enemy& enemy
		{
			g_RoomEnemies[g_CurrentStage][idx]
		};

		DrawBossAttackWarning(enemy);

		DrawEnemy(enemy);

		if (enemy.type == EnemyType::mushroom)
		{
			DrawEnemyHealthBar(enemy);
		}
	}
}

void DamageEnemy(Enemy& enemy, float damage)
{
	if (!enemy.isAlive || damage <= 0.f)
	{
		return;
	}

	enemy.currentHealth -= damage;

	if (enemy.currentHealth <= 0.f)
	{
		enemy.currentHealth = 0.f;
		enemy.isAlive = false;
	}
}

Rectf GetEnemyHitbox(const Enemy& enemy)
{
	return Rectf
	{
		enemy.position.x,
		enemy.position.y,
		enemy.size,
		enemy.size
	};
}

bool IsOverlapping(const Rectf& rect1, const Rectf& rect2)
{
	return rect1.left < rect2.left + rect2.width &&
		rect1.left + rect1.width > rect2.left &&
		rect1.top < rect2.top + rect2.height &&
		rect1.top + rect1.height > rect2.top;
}

void UpdateCombat()
{
	if (!g_IsAttacking ||
		g_HasAttackHit ||
		IsPlayerDead())
	{
		return;
	}

	const Rectf attackHitbox{ GetPlayerAttackHitbox() };

	for (int idx{ 0 }; idx < g_EnemyCount[g_CurrentStage]; ++idx)
	{
		Enemy& enemy{ g_RoomEnemies[g_CurrentStage][idx] };

		if (!enemy.isAlive)
		{
			continue;
		}

		const Rectf enemyHitbox{ GetEnemyHitbox(enemy) };

		if (IsOverlapping(attackHitbox, enemyHitbox))
		{
			DamageEnemy(enemy, g_PlayerAttackDamage);

			g_HasAttackHit = true;

			std::cout << "Enemy HP: "
				<< enemy.currentHealth << '\n';

			return;
		}
	}
}

void UpdateEnemyVerticalMovement(Enemy& enemy, float elapsedSec)
{
	enemy.velocityY += g_EnemyGravity * elapsedSec;
	enemy.position.y += enemy.velocityY * elapsedSec;

	ResolveEnemyVerticalCollision(enemy);
}

void UpdateEnemy(Enemy& enemy, float elapsedSec)
{
	if (!enemy.isAlive || IsPlayerDead())
	{
		return;
	}

	if (enemy.type == EnemyType::slime)
	{
		UpdateBoss(enemy, elapsedSec);
		return;
	}

	UpdateEnemyState(enemy);
	UpdateEnemyAttack(enemy, elapsedSec);

	const float previousX{ enemy.position.x };

	float remainingTime{ elapsedSec };
	const float maxPhysicsStep{ 1.f / 60.f };

	while (remainingTime > 0.f)
	{
		float stepTime{ remainingTime };

		if (stepTime > maxPhysicsStep)
		{
			stepTime = maxPhysicsStep;
		}

		UpdateEnemyHorizontalMovement(enemy, stepTime);
		UpdateEnemyVerticalMovement(enemy, stepTime);

		remainingTime -= stepTime;
	}

	enemy.isMoving = enemy.position.x != previousX;

	UpdateEnemyAnimation(enemy, elapsedSec);
}

void UpdateEnemies(float elapsedSec)
{
	for (int idx{ 0 }; idx < g_EnemyCount[g_CurrentStage]; ++idx)
	{
		UpdateEnemy(
			g_RoomEnemies[g_CurrentStage][idx],
			elapsedSec);
	}
}

void ResolveEnemyVerticalCollision(Enemy& enemy)
{
	enemy.isGrounded = false;

	const int firstCol
	{
		static_cast<int>(enemy.position.x / tileSize)
	};

	const int lastCol
	{
		static_cast<int>(
			(enemy.position.x + enemy.size - 0.001f) / tileSize)
	};

	if (enemy.velocityY > 0.f)
	{
		const int row
		{
			static_cast<int>(
				(enemy.position.y + enemy.size - 0.001f) / tileSize)
		};

		for (int col{ firstCol }; col <= lastCol; ++col)
		{
			if (IsSolidTile(row, col))
			{
				enemy.position.y = row * tileSize - enemy.size;
				enemy.velocityY = 0.f;
				enemy.isGrounded = true;
				return;
			}
		}
	}
	else if (enemy.velocityY < 0.f)
	{
		const int row
		{
			static_cast<int>(enemy.position.y / tileSize)
		};

		for (int col{ firstCol }; col <= lastCol; ++col)
		{
			if (IsSolidTile(row, col))
			{
				enemy.position.y = (row + 1) * tileSize;
				enemy.velocityY = 0.f;
				return;
			}
		}
	}
}

void UpdateEnemyHorizontalMovement(Enemy& enemy, float elapsedSec)
{
	if (enemy.isAttacking)
	{
		return;
	}

	if (!enemy.isGrounded)
	{
		return;
	}

	if (enemy.state == EnemyState::chase ||
		enemy.state == EnemyState::attack)
	{
		FacePlayer(enemy);
	}

	if (enemy.state == EnemyState::attack)
	{
		return;
	}

	if (!HasGroundAhead(enemy))
	{
		if (enemy.state == EnemyState::patrol)
		{
			enemy.facingRight = !enemy.facingRight;
		}

		return;
	}

	if (enemy.facingRight)
	{
		enemy.position.x += enemy.moveSpeed * elapsedSec;
	}
	else
	{
		enemy.position.x -= enemy.moveSpeed * elapsedSec;
	}

	ResolveEnemyHorizontalCollision(enemy);
}

void ResolveEnemyHorizontalCollision(Enemy& enemy)
{
	const int firstRow
	{
		static_cast<int>(enemy.position.y / tileSize)
	};

	const int lastRow
	{
		static_cast<int>(
			(enemy.position.y + enemy.size - 0.001f) / tileSize)
	};

	if (enemy.facingRight)
	{
		const int col
		{
			static_cast<int>(
				(enemy.position.x + enemy.size - 0.001f) / tileSize)
		};

		for (int row{ firstRow }; row <= lastRow; ++row)
		{
			if (IsSolidTile(row, col))
			{
				enemy.position.x = col * tileSize - enemy.size;

				if (enemy.state == EnemyState::patrol)
				{
					enemy.facingRight = false;
				}

				return;
			}
		}
	}
	else
	{
		const int col
		{
			static_cast<int>(enemy.position.x / tileSize)
		};

		for (int row{ firstRow }; row <= lastRow; ++row)
		{
			if (IsSolidTile(row, col))
			{
				enemy.position.x = (col + 1) * tileSize;

				if (enemy.state == EnemyState::patrol)
				{
					enemy.facingRight = true;
				}

				return;
			}
		}
	}
}

bool HasGroundAhead(const Enemy& enemy)
{
	float checkX{ enemy.position.x };

	if (enemy.facingRight)
	{
		checkX += enemy.size + 2.f;
	}
	else
	{
		checkX -= 2.f;
	}

	const float checkY
	{
		enemy.position.y + enemy.size + 2.f
	};

	if (checkX < 0.f || checkX >= g_WindowWidth)
	{
		return false;
	}

	const int row
	{
		static_cast<int>(checkY / tileSize)
	};

	const int col
	{
		static_cast<int>(checkX / tileSize)
	};

	return IsSolidTile(row, col);
}

void UpdateEnemyState(Enemy& enemy) {

	if (enemy.isAttacking)
	{
		return;
	}

	float distanceX{ g_charPos.x - enemy.position.x };
	float distanceY{ g_charPos.y - enemy.position.y };

	if (distanceX < 0.f)
	{
		distanceX = -distanceX;
	}

	if (distanceY < 0.f)
	{
		distanceY = -distanceY;
	}

	if (distanceY > g_EnemyVerticalRange)
	{
		enemy.state = EnemyState::patrol;
	}
	else if (distanceX <= g_EnemyAttackRange)
	{
		enemy.state = EnemyState::attack;
	}
	else if (distanceX <= g_EnemyDetectionRange)
	{
		enemy.state = EnemyState::chase;
	}
	else
	{
		enemy.state = EnemyState::patrol;
	}
}

void FacePlayer(Enemy& enemy)
{
	if (g_charPos.x > enemy.position.x)
	{
		enemy.facingRight = true;
	}
	else if (g_charPos.x < enemy.position.x)
	{
		enemy.facingRight = false;
	}
}

Rectf GetPlayerHitbox()
{
	return Rectf
	{
		g_charPos.x,
		g_charPos.y,
		g_PlayerDrawSize,
		g_PlayerDrawSize
	};
}

Rectf GetEnemyAttackHitbox(const Enemy& enemy)
{
	Rectf hitbox
	{
		enemy.position.x,
		enemy.position.y,
		g_EnemyAttackRange,
		enemy.size
	};

	if (enemy.facingRight)
	{
		hitbox.left = enemy.position.x + enemy.size / 2.f;
	}
	else
	{
		hitbox.left = enemy.position.x + enemy.size / 2.f
			- g_EnemyAttackRange;
	}

	return hitbox;
}

void EnemyAttack(Enemy& enemy)
{
	if (!enemy.isAlive ||
		enemy.isAttacking ||
		enemy.attackCooldownTimer > 0.f ||
		!enemy.isGrounded ||
		IsPlayerDead())
	{
		return;
	}

	FacePlayer(enemy);

	enemy.isAttacking = true;
	enemy.hasAttackHit = false;
	enemy.attackTimer = g_EnemyAttackDuration;
	enemy.attackCooldownTimer = g_EnemyAttackCooldown;
}

void UpdateEnemyAttack(Enemy& enemy, float elapsedSec)
{
	if (enemy.attackCooldownTimer > 0.f)
	{
		enemy.attackCooldownTimer -= elapsedSec;

		if (enemy.attackCooldownTimer < 0.f)
		{
			enemy.attackCooldownTimer = 0.f;
		}
	}

	if (enemy.isAttacking)
	{
		enemy.attackTimer -= elapsedSec;

		if (!enemy.hasAttackHit &&
			enemy.attackTimer <= g_EnemyAttackDuration
			- g_EnemyAttackWindup)
		{
			enemy.hasAttackHit = true;

			if (IsOverlapping(GetEnemyAttackHitbox(enemy),
				GetPlayerHitbox()))
			{
				DamagePlayer(enemy.attackDamage);
			}
		}

		if (enemy.attackTimer <= 0.f)
		{
			enemy.attackTimer = 0.f;
			enemy.isAttacking = false;
		}

		return;
	}

	if (enemy.state == EnemyState::attack)
	{
		EnemyAttack(enemy);
	}
}

void ResetPlayerAttack()
{
	g_IsAttacking = false;
	g_AttackTimer = 0.f;
	g_AttackCooldownTimer = 0.f;
	g_HasAttackHit = false;
}

void UpdateEnemyAnimationState(Enemy& enemy)
{
	EnemyAnimationState newState{ EnemyAnimationState::idle };

	if (enemy.isAttacking)
	{
		newState = EnemyAnimationState::attack;
	}
	else if (enemy.isMoving)
	{
		newState = EnemyAnimationState::run;
	}

	if (enemy.animationState != newState)
	{
		enemy.animationState = newState;
		enemy.currentFrame = 0;
		enemy.accumulatedTime = 0.f;
	}
}

void UpdateEnemyFrame(Enemy& enemy, const Sprite& sprite, float elapsedSec)
{
	enemy.accumulatedTime += elapsedSec;

	while (enemy.accumulatedTime >= sprite.frameTime)
	{
		enemy.accumulatedTime -= sprite.frameTime;
		++enemy.currentFrame;

		if (enemy.currentFrame >= sprite.frames)
		{
			enemy.currentFrame = 0;
		}
	}
}

void UpdateEnemyAnimation(Enemy& enemy, float elapsedSec)
{
	UpdateEnemyAnimationState(enemy);

	if (enemy.type == EnemyType::slime)
	{
		UpdateEnemyFrame(enemy, g_Slime, elapsedSec);
		return;
	}

	switch (enemy.animationState)
	{
	case EnemyAnimationState::idle:
		UpdateEnemyFrame(enemy, g_ShroomIdle, elapsedSec);
		break;

	case EnemyAnimationState::run:
		UpdateEnemyFrame(enemy, g_ShroomRun, elapsedSec);
		break;

	case EnemyAnimationState::attack:
	{
		const float attackElapsed
		{
			g_EnemyAttackDuration - enemy.attackTimer
		};

		enemy.currentFrame = static_cast<int>(
			attackElapsed / g_ShroomAttack.frameTime);

		if (enemy.currentFrame >= g_ShroomAttack.frames)
		{
			enemy.currentFrame = g_ShroomAttack.frames - 1;
		}

		break;
	}
	}
}

void DrawEnemySprite(const Enemy& enemy, const Sprite& sprite)
{
	const int rows{ sprite.frames / sprite.cols };

	const float frameWidth
	{
		sprite.texture.width / static_cast<float>(sprite.cols)
	};

	const float frameHeight
	{
		sprite.texture.height / static_cast<float>(rows)
	};

	const int frameCol{ enemy.currentFrame % sprite.cols };
	const int frameRow{ enemy.currentFrame / sprite.cols };

	const Rectf srcRect
	{
		frameCol * frameWidth,
		frameRow * frameHeight,
		frameWidth,
		frameHeight
	};

	float drawSize{ enemy.size };
	float offsetY{ 0.f };

	if (enemy.type == EnemyType::mushroom)
	{
		drawSize *= g_MushroomVisualScale;
		offsetY = g_MushroomVisualOffsetY;
	}

	const Rectf dstRect
	{
		enemy.position.x - (drawSize - enemy.size) / 2.f,
		enemy.position.y - (drawSize - enemy.size) + offsetY,
		drawSize,
		drawSize
	};

	if (enemy.facingRight || sprite.leftTexture.id == 0)
	{
		utils::DrawTexture(sprite.texture, dstRect, srcRect);
	}
	else
	{
		utils::DrawTexture(sprite.leftTexture, dstRect, srcRect);
	}
}

void DrawEnemyHealthBar(const Enemy& enemy)
{
	if (!enemy.isAlive ||
		enemy.currentHealth >= enemy.maxHealth ||
		enemy.maxHealth <= 0.f)
	{
		return;
	}

	const float barWidth{ enemy.size };
	const float barHeight{ 6.f };

	float visualSize{ enemy.size };

	if (enemy.type == EnemyType::mushroom)
	{
		visualSize *= g_MushroomVisualScale;
	}

	const float barX{ enemy.position.x };

	const float barY
	{
		enemy.position.y - (visualSize - enemy.size) - 12.f
	};

	const float healthRatio
	{
		enemy.currentHealth / enemy.maxHealth
	};

	// Border
	utils::SetColor(0.1f, 0.1f, 0.1f);
	utils::FillRect(
		barX - 1.f,
		barY - 1.f,
		barWidth + 2.f,
		barHeight + 2.f);

	// Background
	utils::SetColor(0.3f, 0.1f, 0.1f);
	utils::FillRect(
		barX,
		barY,
		barWidth,
		barHeight);

	// Remaining health
	utils::SetColor(0.85f, 0.15f, 0.15f);
	utils::FillRect(
		barX,
		barY,
		barWidth * healthRatio,
		barHeight);
}

void UpdateBoss(Enemy& enemy, float elapsedSec)
{
	UpdateBossState(enemy, elapsedSec);

	const float previousX{ enemy.position.x };

	UpdateBossMovement(enemy, elapsedSec);

	enemy.isMoving =
		enemy.position.x != previousX;

	UpdateEnemyAnimation(enemy, elapsedSec);
}

void DrawBossHealthBar()
{
	if (g_RoomRoute[g_CurrentStage] != RoomId::boss ||
		g_EnemyCount[g_CurrentStage] == 0)
	{
		return;
	}

	const Enemy& boss{ g_RoomEnemies[g_CurrentStage][0] };

	if (!boss.isAlive || boss.maxHealth <= 0.f)
	{
		return;
	}

	const float barWidth{ boss.size };
	const float barHeight{ 12.f };
	const float barOffsetY{ 20.f };

	const float barX
	{
		boss.position.x + (boss.size - barWidth) / 2.f
	};

	const float barY
	{
		boss.position.y - barOffsetY - barHeight
	};

	const float healthRatio
	{
		boss.currentHealth / boss.maxHealth
	};

	// Border
	utils::SetColor(0.8f, 0.7f, 0.5f);
	utils::FillRect(
		barX - 2.f,
		barY - 2.f,
		barWidth + 4.f,
		barHeight + 4.f);

	// Background
	utils::SetColor(0.2f, 0.08f, 0.08f);
	utils::FillRect(
		barX,
		barY,
		barWidth,
		barHeight);

	// Remaining health
	utils::SetColor(0.8f, 0.1f, 0.1f);
	utils::FillRect(
		barX,
		barY,
		barWidth * healthRatio,
		barHeight);
}

void InitializeBossBehaviour(Enemy& enemy)
{
	enemy.bossState = BossState::idle;
	enemy.bossAttackType = BossAttackType::jump;

	enemy.bossStateTimer = g_BossIdleDuration;
	enemy.bossVelocityX = 0.f;
	enemy.bossTargetX = enemy.position.x;
}

void ChooseBossAttack(Enemy& enemy)
{
	const int randomAttack{ rand() % 2 };

	if (randomAttack == 0)
	{
		enemy.bossAttackType = BossAttackType::jump;
	}
	else
	{
		enemy.bossAttackType = BossAttackType::slam;
	}

	enemy.bossTargetX =
		g_charPos.x + g_PlayerDrawSize / 2.f;

	enemy.bossState = BossState::windup;
	enemy.bossStateTimer = g_BossWindupDuration;

	enemy.hasAttackHit = false;
}

void StartBossAttack(Enemy& enemy)
{
	enemy.bossState = BossState::jumping;
	enemy.isGrounded = false;
	enemy.bossVelocityX = 0.f;

	switch (enemy.bossAttackType)
	{
	case BossAttackType::jump:
	{
		enemy.velocityY = -g_BossJumpSpeed;

		const float bossCenterX
		{
			enemy.position.x + enemy.size / 2.f
		};

		const float distanceX
		{
			enemy.bossTargetX - bossCenterX
		};

		const float flightTime
		{
			2.f * g_BossJumpSpeed / g_EnemyGravity
		};

		enemy.bossVelocityX = distanceX / flightTime;

		if (enemy.bossVelocityX > g_BossJumpMoveSpeed)
		{
			enemy.bossVelocityX = g_BossJumpMoveSpeed;
		}
		else if (enemy.bossVelocityX < -g_BossJumpMoveSpeed)
		{
			enemy.bossVelocityX = -g_BossJumpMoveSpeed;
		}

		break;
	}

	case BossAttackType::slam:
		enemy.velocityY = -g_BossSlamJumpSpeed;
		enemy.bossVelocityX = 0.f;
		break;
	}
}

void UpdateBossState(Enemy& enemy, float elapsedSec)
{
	switch (enemy.bossState)
	{
	case BossState::idle:

		enemy.bossStateTimer -= elapsedSec;

		if (enemy.bossStateTimer <= 0.f &&
			enemy.isGrounded)
		{
			ChooseBossAttack(enemy);
		}

		break;

	case BossState::windup:

		enemy.bossStateTimer -= elapsedSec;

		if (enemy.bossStateTimer <= 0.f &&
			enemy.isGrounded)
		{
			StartBossAttack(enemy);
		}

		break;

	case BossState::jumping:

		// Landing is handled by the movement function.
		break;

	case BossState::recovery:

		enemy.bossStateTimer -= elapsedSec;

		if (enemy.bossStateTimer <= 0.f)
		{
			enemy.bossState = BossState::idle;
			enemy.bossStateTimer = g_BossIdleDuration;
		}

		break;
	}
}

void UpdateBossMovement(Enemy& enemy, float elapsedSec)
{
	float remainingTime{ elapsedSec };
	const float maxPhysicsStep{ 1.f / 60.f };

	while (remainingTime > 0.f)
	{
		float stepTime{ remainingTime };

		if (stepTime > maxPhysicsStep)
		{
			stepTime = maxPhysicsStep;
		}

		if (enemy.bossState == BossState::jumping)
		{
			if (enemy.bossVelocityX > 0.f)
			{
				enemy.facingRight = true;
			}
			else if (enemy.bossVelocityX < 0.f)
			{
				enemy.facingRight = false;
			}

			enemy.position.x +=
				enemy.bossVelocityX * stepTime;

			ResolveEnemyHorizontalCollision(enemy);

			// Keep the boss inside the room.
			if (enemy.position.x < 0.f)
			{
				enemy.position.x = 0.f;
				enemy.bossVelocityX = 0.f;
			}
			else if (enemy.position.x + enemy.size >
				g_WindowWidth)
			{
				enemy.position.x =
					g_WindowWidth - enemy.size;

				enemy.bossVelocityX = 0.f;
			}
		}

		UpdateEnemyVerticalMovement(enemy, stepTime);

		if (enemy.bossState == BossState::jumping &&
			enemy.isGrounded)
		{
			HandleBossLanding(enemy);
		}

		remainingTime -= stepTime;
	}
}

void HandleBossLanding(Enemy& enemy)
{
	if (!enemy.hasAttackHit)
	{
		Rectf impactHitbox{ GetEnemyHitbox(enemy) };

		float damage{ enemy.attackDamage };

		if (enemy.bossAttackType == BossAttackType::slam)
		{
			impactHitbox.left -= g_BossSlamRange;

			impactHitbox.width +=
				g_BossSlamRange * 2.f;

			impactHitbox.top =
				enemy.position.y + enemy.size - 40.f;

			impactHitbox.height = 40.f;

			damage = g_BossSlamDamage;
		}

		if (IsOverlapping(impactHitbox, GetPlayerHitbox()))
		{
			DamagePlayer(damage);
		}

		enemy.hasAttackHit = true;
	}

	enemy.bossVelocityX = 0.f;
	enemy.bossState = BossState::recovery;
	enemy.bossStateTimer = g_BossRecoveryDuration;
}

void DrawBossAttackWarning(const Enemy& enemy)
{
	if (enemy.type != EnemyType::slime ||
		!enemy.isAlive ||
		enemy.bossState != BossState::windup)
	{
		return;
	}

	const float floorY{ 17.f * tileSize };

	const int flash
	{
		static_cast<int>(enemy.bossStateTimer * 10.f)
	};

	if (flash % 2 == 0)
	{
		return;
	}

	utils::SetColor(1.f, 0.2f, 0.1f, 0.5f);

	switch (enemy.bossAttackType)
	{
	case BossAttackType::jump:

		utils::FillRect(
			enemy.bossTargetX - enemy.size / 2.f,
			floorY - 8.f,
			enemy.size,
			8.f);

		break;

	case BossAttackType::slam:

		utils::FillRect(
			enemy.position.x - g_BossSlamRange,
			floorY - 8.f,
			enemy.size + g_BossSlamRange * 2.f,
			8.f);

		break;
	}
}

void ResetRoomEnemyAttacks()
{
	for (int idx{ 0 };
		idx < g_EnemyCount[g_CurrentStage];
		++idx)
	{
		Enemy& enemy
		{
			g_RoomEnemies[g_CurrentStage][idx]
		};

		enemy.isAttacking = false;
		enemy.hasAttackHit = false;
		enemy.attackTimer = 0.f;
		enemy.attackCooldownTimer = 0.f;

		enemy.state = EnemyState::patrol;
		enemy.isMoving = false;

		enemy.animationState = EnemyAnimationState::idle;
		enemy.currentFrame = 0;
		enemy.accumulatedTime = 0.f;

		if (enemy.type == EnemyType::slime)
		{
			InitializeBossBehaviour(enemy);
			enemy.velocityY = 0.f;
		}
	}
}

void DrawPlayerSlash()
{
	if (!g_IsAttacking || IsPlayerDead())
	{
		return;
	}

	const Rectf hitbox{ GetPlayerAttackHitbox() };

	const float progress
	{
		1.f - g_AttackTimer / g_PlayerAttackDuration
	};

	const float opacity{ 1.f - progress };

	const int segments{ 20 };

	const float segmentHeight
	{
		hitbox.height / segments
	};

	for (int idx{ 0 }; idx < segments; ++idx)
	{
		const float t
		{
			static_cast<float>(idx) / (segments - 1)
		};

		const float curve{ 4.f * t * (1.f - t) };

		const float thickness{ 14.f * curve };

		const float offsetX
		{
			(hitbox.width - 14.f) * curve
		};

		float slashX{ hitbox.left + offsetX };

		if (!g_FacingRight)
		{
			slashX = hitbox.left + hitbox.width
				- offsetX - thickness;
		}

		const float slashY
		{
			hitbox.top + idx * segmentHeight
		};

		// Golden outer edge
		utils::SetColor(1.f, 0.75f, 0.3f, opacity);

		utils::FillRect(
			slashX,
			slashY,
			thickness,
			segmentHeight);

		// Bright inner edge
		utils::SetColor(1.f, 1.f, 0.9f, opacity);

		utils::FillRect(
			slashX + thickness * 0.25f,
			slashY,
			thickness * 0.5f,
			segmentHeight);
	}
}

void CheckGameState()
{
	if (g_GameState != GameState::playing)
	{
		return;
	}

	if (IsPlayerDead())
	{
		g_GameState = GameState::gameOver;
		return;
	}

	if (g_RoomRoute[g_CurrentStage] == RoomId::boss &&
		g_EnemyCount[g_CurrentStage] > 0)
	{
		const Enemy& boss
		{
			g_RoomEnemies[g_CurrentStage][0]
		};

		if (!boss.isAlive)
		{
			g_GameState = GameState::victory;

			std::cout << "Victory!\n";
			std::cout << "Coins collected: "
				<< g_CoinScore << '\n';
		}
	}
}

void DrawVictoryScreen()
{
	utils::ClearBackground(
		21 / 255.0f,
		15 / 255.0f,
		10 / 255.0f);

	const Rectf destRect
	{
		0.f,
		0.f,
		g_WindowWidth,
		g_WindowHeight
	};

	if (g_VictoryTexture.id != 0)
	{
		utils::DrawTexture(g_VictoryTexture, destRect);
	}

	DrawCoinScore(g_CoinScore);
}

void DrawGameOverScreen()
{
	utils::ClearBackground(
		21 / 255.0f,
		15 / 255.0f,
		10 / 255.0f);

	const Rectf destRect
	{
		0.f,
		0.f,
		g_WindowWidth,
		g_WindowHeight
	};

	if (g_GameOverTexture.id != 0)
	{
		utils::DrawTexture(g_GameOverTexture, destRect);
	}

	DrawCoinScore(g_CoinScore);
}
#pragma endregion