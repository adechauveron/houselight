#include "Player.h"

Player::Player()
{
	SetPosition(60, 60, 60, 60);
	life = 3;
	std::cout << "Player construite\n";
}

Player::~Player()
{
    for (SDL_Texture* texture : texturesVol)
        SDL_DestroyTexture(texture);
    if (vol)
        IMG_FreeAnimation(vol); // Supprime l'animation de la memoire
    std::cout << "Player detruite\n";
}

bool Player::LoadAnimation(SDL_Renderer* rendu)
{
    constexpr int nombreImages = 6;
    constexpr int delaiMs = 80;
    const char* base = SDL_GetBasePath();
    if (!base) {
        SDL_Log("Dossier du jeu : %s", SDL_GetError());
        return false;
    }
    
    vol = static_cast<IMG_Animation*>(SDL_calloc(1, sizeof(IMG_Animation)));
    if (!vol) return false;
    vol->frames = static_cast<SDL_Surface**>(SDL_calloc(nombreImages, sizeof(SDL_Surface*)));
    vol->delays = static_cast<int*>(SDL_calloc(nombreImages, sizeof(int)));
    if (!vol->frames || !vol->delays) return false;
    vol->count = nombreImages;

    for (int i = 0; i < nombreImages; ++i) {
        const std::string chemin = std::string(base) + "assets/Pigeon_MainChr/Pigeon_fly_"
            + std::to_string(i + 1) + ".png";
        vol->frames[i] = IMG_Load(chemin.c_str());
        if (!vol->frames[i]) {
            SDL_Log("Chargement de %s : %s", chemin.c_str(), SDL_GetError());
            return false;
        }
        vol->delays[i] = delaiMs;
        SDL_Texture* texture = SDL_CreateTextureFromSurface(rendu, vol->frames[i]);
        if (!texture) {
            SDL_Log("Texture %s : %s", chemin.c_str(), SDL_GetError());
            return false;
        }
        texturesVol.push_back(texture);
    }
    vol->w = vol->frames[0]->w;
    vol->h = vol->frames[0]->h;
    return true;
}

void Player::Animer(double secondes)
{
    if (texturesVol.empty()) return;
    chronoImage += secondes;
    const double delai = vol->delays[imageActuelle] / 1000.0;
    if (chronoImage >= delai) {
        chronoImage -= delai;
        imageActuelle = (imageActuelle + 1) % static_cast<int>(texturesVol.size());
    }
}

SDL_Texture* Player::GetTexture() const
{
    return texturesVol.empty() ? nullptr : texturesVol[imageActuelle];
}

//Déjà une arme ce sera bien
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
