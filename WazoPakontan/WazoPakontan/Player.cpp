#include "Player.h"

Player::Player()
{
	SetPosition(60, 60, 60, 60);
	std::cout << "Player construite\n";
}

<<<<<<< Updated upstream
=======
Player::~Player()
{
    for (SDL_Texture* texture : texturesVol)
        SDL_DestroyTexture(texture);
    if (vol)
        IMG_FreeAnimation(vol); // Supprime l'animation de la memoire
    std::cout << "Player detruite\n";
}

// THis shall change because too complicated for no reason
bool Player::LoadAnimation(SDL_Renderer* rendu)
{

}

void Player::Animer(double secondes)
{

}

SDL_Texture* Player::GetTexture() const
{
    return texturesVol.empty() ? nullptr : texturesVol[imageActuelle];
}

>>>>>>> Stashed changes
//Déjà une arme ce sera bien
void Player::ChangeWeapon()
{
}


//Utilise la fonction commune mais le dx et le dy viennent des touches du clavier
void Player::MovePlayer(double secondes, int dx, int dy)
{
	Move(secondes, dx, dy);
}


//Utilise la fonction commune/ Cooldown ?/Touche d'activation ?

void Player::ShootPlayer()
{
	tirs.Tirer(x + w, y + h / 2.0f);
}

void Player::UpdatePlayer(double secondes)
{
	tirs.MettreAJour(secondes);
}
