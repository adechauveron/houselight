#include "Player.h"

Player::Player()
{
	life = 3;
	std::cout << "Player construite\n";
}

Player::~Player()
{
    for (SDL_Texture* texture : texturesVol)
        SDL_DestroyTexture(texture);
    std::cout << "Player detruite\n";
}

bool Player::LoadAnimation(SDL_Renderer* rendu)
{
    constexpr int nombreImages = 6;
    const char* base = SDL_GetBasePath();
    if (!base) {
        SDL_Log("Dossier du jeu : %s", SDL_GetError());
        return false;
    }

    for (int i = 0; i < nombreImages; ++i) {
        const std::string chemin = std::string(base) + "assets/Pigeon_MainChr/Pigeon_fly_"
            + std::to_string(i + 1) + ".png";

        SDL_Texture* texture = IMG_LoadTexture(rendu, chemin.c_str());
        if (!texture) {
            SDL_Log("Texture %s : %s", chemin.c_str(), SDL_GetError());
            return false;
        }
        texturesVol.push_back(texture);
    }
    return true;
}

void Player::Animer(double secondes)
{
    if (texturesVol.empty()) return;
    chronoImage += secondes;
    const double delai = 0.08;
    if (chronoImage >= delai) {
        chronoImage -= delai;
        imageActuelle = (imageActuelle + 1) % static_cast<int>(texturesVol.size());
    }
}

SDL_Texture* Player::GetTexture() const
{
    return texturesVol.empty() ? nullptr : texturesVol[imageActuelle];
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

    return { x + (w / 1.2f) - hitboxw,y + h - hitboxh*1.5f, hitboxw, hitboxh};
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
