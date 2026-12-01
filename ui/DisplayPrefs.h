// SUBDESTRUCKT — ARCH-UI-04-R2-G (G-03a) — préférence d'affichage de l'ordinateur : REACTIVE ou OFF (OD-07).
// Jamais dans le preset ni dans le projet : fichier display.txt dans le dossier du profil MIDI Learn (données de
// l'utilisateur, Labtechno/SUBDESTRUCKT). REACTIVE sans fichier, ou si le fichier est illisible ou invalide. Valeur
// partagée par toutes les instances du processus (fil message seulement) ; relue à l'ouverture de chaque éditeur (une
// autre application hôte la voit à sa prochaine ouverture d'éditeur). Aucun accès au thread audio, aucun état sonore.
// Périmètre du mode OFF (G-02, décision du propriétaire) : flux du signal, réseaux et matrice (activité), repères
// Effective des commandes et des XY ; les mesures et les états restent vivants.
#pragma once
#include <string>

namespace sbd::ui {

class DisplayPrefs {
 public:
  static bool reactive();             // valeur courante (fichier lu au premier appel)
  static void setReactive(bool on);   // choix de l'utilisateur : écrit le fichier ; les éditeurs ouverts suivent au rafraîchissement
  static void reload();               // relit le fichier (ouverture d'un éditeur)
  static unsigned generation();       // change à chaque nouvelle valeur
  static std::string path();
  static std::string defaultPath();
  static void setPathOverride(const std::string& p);  // tests : jamais le fichier réel de l'utilisateur
};

}  // namespace sbd::ui
