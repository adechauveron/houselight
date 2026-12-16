#include "Player.h"

Player::Player()
{
	SetPosition(60, 60, 60, 60);
	life = 3;
	std::cout << "Player construite\n";
}

Player::~Player()
{
    if (sheet)
        SDL_DestroyTexture(sheet);
    std::cout << "Player detruite\n";
}

bool Player::LoadAnimation(SDL_Renderer* rendu)
{
    const char* base = SDL_GetBasePath();
    if (!base) {
        SDL_Log("Dossier du jeu : %s", SDL_GetError());
        return false;
    }
    
    const std::string chemin = std::string(base) + "assets/Pigeon_MainChr/Spritesheet.png";
    sheet = IMG_LoadTexture(rendu, chemin.c_str());
    if (!sheet) {
        SDL_Log("Chargement de %s : %s", chemin.c_str(), SDL_GetError());
        return false;
    }

}

void Player::Animer(double secondes)
{

    chronoImage += secondes;

    while (chronoImage >= DELAI_FRAME) {
        chronoImage -= DELAI_FRAME;
        imageActuelle = (imageActuelle + 1) % NB_FRAMES;
    }

    source.x = imageActuelle * LARGEUR_FRAME; // colonne sur la feuille
    source.y = 0;                             // ligne (0 parce que une animation)
}

SDL_Texture* Player::GetTexture() const
{
    return sheet;
}

//Deja une arme ce sera bien
void Player::ChangeWeapon()
{
}


//Utilise la fonction commune mais le dx et le dy viennent des touches du clavier
void Player::MovePlayer(double secondes, int dx, int dy)
{
	Move(secondes, dx, dy);
}

SDL_FRect Player::GetRect() const
{
	constexpr float ratio = 0.4f; 

    float hitboxw = w * ratio;
    float hitboxh = h * ratio;

    return { x + (w - hitboxw) / 2.0f,y + (h - hitboxh) / 2.0f, hitboxw, hitboxh };
}




//Utilise la fonction commune/ Cooldown ?/Touche d'activation ?

void Player::ShootPlayer()
{
	tirs.Tirer(x + w, y + h / 2.0f);
}

void Player::UpdatePlayer(double secondes)
{
	tirs.MettreAJour(secondes);
    Animer(secondes);
}
