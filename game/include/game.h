#pragma once

#include "engine/pch.h"

#pragma region gameInformation

std::string g_WindowTitle{ "DAE12 Mai Andy, Pavlova Ema - Albert's wild adventure" }; 
float g_WindowWidth{ 1280.f };
float g_WindowHeight{ 720.f };

#pragma endregion gameInformation

#pragma region myEnums

enum class TileType {
	floor,
	wall,
	exit,
	playerSpawn,
	empty,
	spikes,
	ladder,
	dirt,
	coin
};

enum class RoomId
{
	start,
	room1_1,
	room1_2,
	room2_1,
	room2_2,
	boss
};

enum class CharState {

	idle,
	run,
	jump,
	climb
};

enum class EnemyState {
	patrol,
	chase,
	attack
};

enum class GameState
{
	playing,
	victory,
	gameOver
};

enum class EnemyType
{
	mushroom,
	slime
};

enum class EnemyAnimationState
{
	idle,
	run,
	attack
};

enum class BossState
{
	idle,
	windup,
	jumping,
	recovery
};

enum class BossAttackType
{
	jump,
	slam
};

#pragma endregion

#pragma region myStructs
struct Sprite {

	utils::Texture texture;
	utils::Texture leftTexture;
	int cols;
	int frames;
	float frameTime{ 0.1f };
	float accumulatedTime;
	int currentFrame;

};


struct Enemy
{
	Point2f position;
	float currentHealth;
	float maxHealth;
	bool isAlive;

	float velocityY;
	bool isGrounded;
	bool facingRight;

	EnemyState state;
	bool isAttacking;
	float attackTimer;
	float attackCooldownTimer;
	bool hasAttackHit;

	EnemyType type;
	float size;
	float moveSpeed;
	float attackDamage;
	bool isMoving;

	// Animation
	EnemyAnimationState animationState;
	int currentFrame;
	float accumulatedTime;

	// Boss behaviour
	BossState bossState;
	BossAttackType bossAttackType;

	float bossStateTimer;
	float bossVelocityX;
	float bossTargetX;
};


#pragma endregion

#pragma region myVariables

const int g_GridWidth{ 32 };
const int g_GridHeight{ 18 };
const float tileSize{ g_WindowWidth / static_cast<float>(g_GridWidth) };
TileType** g_pTileMap{};

GameState g_GameState{ GameState::playing };

// One fixed start, one random room from each pair, and the fixed boss arena.
const int g_RoomCount{ 4 };
int g_CoinScore{};
RoomId g_RoomRoute[g_RoomCount]{};
int g_CurrentStage{};
const int nrTiles{ 9 };
utils::Texture g_arrGrassTileTextures[nrTiles]{};
utils::Texture g_arrDirtTileTextures[nrTiles]{};
utils::Texture g_ladderTexture{};
utils::Texture g_TitleScreenTextTexture{};
utils::Texture g_VictoryTexture{};
utils::Texture g_GameOverTexture{};
CharState g_characterState{};
Sprite g_CharacterIdle{};
Sprite g_CharacterRun{};
Sprite g_CharacterClimb{};
Sprite g_CharacterJump{};
Sprite g_Coin{};
// boss sprite
Sprite g_Slime{};
// enemy sprite
Sprite g_ShroomIdle{};
Sprite g_ShroomRun{};
Sprite g_ShroomAttack{};

bool g_MoveLeft{};
bool g_MoveRight{};
bool g_JumpRequested{};
bool g_IsGrounded{};
bool g_FacingRight{ true };
bool g_ClimbHeld{};
bool g_RestartHeld{};
bool g_IsClimbing{};
bool g_TookCoin{};

Point2f g_charPos{};
Point2f g_CoinFollowPos{};
float g_PlayerVelocityY{};
const float g_PlayerMoveSpeed{ 250.f };
const float g_PlayerGravity{ 1800.f };
const float g_PlayerJumpSpeed{ 650.f };
const float g_PlayerClimbSpeed{ 200.f };
const float g_PlayerDrawSize{ 56.f };

const float g_MaxHealth{ 100.f };
float g_currentHealth{};
const float g_DamageCooldown{ 1.f };
float g_DamageTimer{};

// Player combat
const float g_PlayerAttackDamage{ 25.f };
const float g_PlayerAttackRange{ 60.f };
const float g_PlayerAttackDuration{ 0.2f };
const float g_PlayerAttackCooldown{ 0.5f };

bool g_IsAttacking{};
float g_AttackTimer{};
float g_AttackCooldownTimer{};
bool g_HasAttackHit{};

// Enemy
// Enemy properties
const float g_EnemySize{ 56.f };
const float g_EnemyMaxHealth{ 100.f };
const float g_EnemyGravity{ 1800.f };
const float g_EnemyMoveSpeed{ 100.f };

const float g_MushroomVisualScale{ 2.2f };
const float g_MushroomVisualOffsetY{ 32.f };

// Enemy detection
const float g_EnemyDetectionRange{ 250.f };
const float g_EnemyAttackRange{ 60.f };
const float g_EnemyVerticalRange{ 40.f };

// Enemy combat
const float g_EnemyAttackDamage{ 20.f };
const float g_EnemyAttackWindup{ 0.3f };
const float g_EnemyAttackCooldown{ 1.f };
const float g_EnemyAttackDuration{ 0.6f };

// Enemy storage
const int g_MaxEnemiesPerRoom{ 3 };
Enemy g_RoomEnemies[g_RoomCount][g_MaxEnemiesPerRoom]{};
int g_EnemyCount[g_RoomCount]{};

// Boss properties
const float g_BossSize{ 168.f };
const float g_BossMaxHealth{ 500.f };
const float g_BossMoveSpeed{ 80.f };
const float g_BossAttackDamage{ 30.f };
float g_titleAlpha{ 1.f };
Color4f g_textColor{ 0.9f, 0.8f, 0.4f, g_titleAlpha };

// Boss attack properties
const float g_BossIdleDuration{ 0.8f };
const float g_BossWindupDuration{ 0.7f };
const float g_BossRecoveryDuration{ 1.5f };

const float g_BossJumpSpeed{ 750.f };
const float g_BossJumpMoveSpeed{ 400.f };

const float g_BossSlamJumpSpeed{ 950.f };
const float g_BossSlamRange{ 120.f };
const float g_BossSlamDamage{ 40.f };

#pragma endregion

#pragma region gameFunctions
void Start();
void Draw();
void Update(float elapsedSec);
void End();
#pragma endregion gameFunctions

#pragma region inputHandling
void OnKeyDownEvent(SDL_Keycode key);
void OnKeyUpEvent(SDL_Keycode key);
void OnMouseMotionEvent(const SDL_MouseMotionEvent& e);
void OnMouseDownEvent(const SDL_MouseButtonEvent& e);
void OnMouseUpEvent(const SDL_MouseButtonEvent& e);
#pragma endregion inputHandling

#pragma region myFunctionDeclarations



// in start() / end()
void AllocateTileGrid();
void FreeTileGrid();
void InitalizeSprites();
void LoadTextures();
void LoadSpriteTextures(Sprite& sprite, const std::string& rightFilePath, const std::string& leftFilePath);
void FreeTextures();
void FreeSpriteTextures(Sprite& sprite);
void LoadTextTexture();
void DrawTitleScreen(utils::Texture texture, Point2f position);
void AnimateTitleScreen(float elapsedSec);
void PrintGameInstructions();


// procedural room generation
void StartNewRun();
void GenerateRoomRoute();
void LoadCurrentRoom(bool spawnAtExit);
void CopyRoomTemplate(const TileType room[g_GridHeight][g_GridWidth]);
void SpawnPlayerInRoom(bool spawnAtExit);
bool PlayerTouchesTile(TileType tileType);
void UpdateRoomTransition();

//drawing grid

void DrawTileMap();
void DrawTile(TileType tileType, Point2f coord, int row, int col);
void DrawCoin(Rectf& dstRect);
void DrawCoinScore(int nrCoins);

// animations
void DrawAction(CharState state, Point2f position, int scaler);
void DrawSprite(const Sprite& sprite, CharState state, Point2f position, int scaler);
void UpdateFrame(Sprite& sprite, float elapsedSec);
void UpdateSpriteAnimation(Sprite& sprite, float elapsedSec, bool resetAnimation);

// player movement and physics
float GetMoveDirection();
void UpdatePlayerMovement(float elapsedSec, float moveDirection);
void UpdatePlayerHorizontalMovement(float stepTime, float moveDirection);
void UpdatePlayerVerticalMovement(float stepTime);
void HandlePlayerJump();
int GetClimbWallDirection();
bool UpdatePlayerClimb(float stepTime);
void UpdatePlayerAnimation(float elapsedSec, float moveDirection);
void UpdateCoinPosition(float elapsedSec);

bool IsSolidTile(int row, int col);
bool IsLadder(int row, int col);
bool IsPlayerOnLadder();
void CheckCoinPickup();
void ResolveHorizontalCollision(float moveDirection);
void ResolveVerticalCollision();

// player health
void ResetPlayerHealth();
void DrawHealthBar();

// damage
void DamagePlayer(float damage);
void UpdateDamageTimer(float elapsedSec);

// death
bool IsPlayerDead();

// attack
void PlayerAttack();
void UpdatePlayerAttack(float elapsedSec);
Rectf GetPlayerAttackHitbox();
void DrawPlayerSlash();

// enemy
void InitializeEnemy(Enemy& enemy, EnemyType type, Point2f position);
void InitializeRoomEnemies();
void DrawEnemy(const Enemy& enemy);
void DrawEnemies();
void DamageEnemy(Enemy& enemy, float damage);
Rectf GetEnemyHitbox(const Enemy& enemy);
bool IsOverlapping(const Rectf& rect1, const Rectf& rect2);
void UpdateCombat();

void UpdateEnemy(Enemy& enemy, float elapsedSec);
void UpdateEnemies(float elapsedSec);
void UpdateEnemyVerticalMovement(Enemy& enemy, float elapsedSec);
void ResolveEnemyVerticalCollision(Enemy& enemy);
void UpdateEnemyHorizontalMovement(Enemy& enemy, float elapsedSec);
void ResolveEnemyHorizontalCollision(Enemy& enemy);
bool HasGroundAhead(const Enemy& enemy);

void UpdateEnemyState(Enemy& enemy);
void FacePlayer(Enemy& enemy);

void EnemyAttack(Enemy& enemy);
void UpdateEnemyAttack(Enemy& enemy, float elapsedSec);
Rectf GetEnemyAttackHitbox(const Enemy& enemy);
Rectf GetPlayerHitbox();

void ResetPlayerAttack();

void UpdateEnemyAnimationState(Enemy& enemy);
void UpdateEnemyAnimation(Enemy& enemy, float elapsedSec);
void UpdateEnemyFrame(Enemy& enemy, const Sprite& sprite, float elapsedSec);
void DrawEnemySprite(const Enemy& enemy, const Sprite& sprite);
void DrawEnemyHealthBar(const Enemy& enemy);

// boss
void UpdateBoss(Enemy& enemy, float elapsedSec);
void DrawBossHealthBar();
void InitializeBossBehaviour(Enemy& enemy);

void UpdateBossState(Enemy& enemy, float elapsedSec);
void ChooseBossAttack(Enemy& enemy);
void StartBossAttack(Enemy& enemy);

void UpdateBossMovement(Enemy& enemy, float elapsedSec);
void HandleBossLanding(Enemy& enemy);
void DrawBossAttackWarning(const Enemy& enemy);

// endscreens
void CheckGameState();
void DrawVictoryScreen();
void DrawGameOverScreen();



#pragma endregion
