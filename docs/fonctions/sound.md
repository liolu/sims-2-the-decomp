# Son et musique

*Les Sims 2 (DS), version Europe `ASJP`. [Retour à l’index](README.md)*

Le moteur sonore est propre au jeu : les musiques sont des morceaux de type « module » (Impulse Tracker), lus par trois lecteurs (0 musique, 1 jingle, 2 sonnerie) et mélangés aux bruitages par `SoundMixer_...`.

### Pour un mod

- **Jouer un bruitage** : `Sound_Play` (`0x020d59bc`) (numéro). La table `gSoundTable (0x02136cb8)` donne ses variantes, `gSoundSamples (0x02137738)` l'échantillon et la fréquence.
- **Lancer une musique** : `Music_Play` (`0x020d544c`) (0 à 0x29). `CScene_PlayMusic` (`0x02084cf8`) choisit celle de la salle ; `Room_GetMusic` (`0x02088254`) rend le numéro selon l'heure.
- **Volumes** : `Music_SetVolume` (`0x020d5d44`), `SoundMixer_SetSfxVolume` (`0x020d87f0`) (0 à 0x7F).

```lua
-- toujours la même musique dans les salles
nds.hook(0x02088254, function(salle, moment, r2, r3, original)
	return 3, 0  -- numéro de musique, 0 à 0x29
end)

-- F9 : joue un bruitage
local avant = false
nds.on_frame(function()
	local appui = nds.key_down(0x42)
	local nouveau = appui and not avant
	avant = appui  -- avant l'appel, voir l'index
	if nouveau then nds.call(0x020d59bc, 0x15A) end
end)
```

## Toutes les fonctions

197 fonctions. *Fiabilité* : voir la [légende](README.md#légende).

Sommaire : [main](#main), [itcm](#itcm).

### main

Module principal, toujours chargé, 188 fonctions.

| Fonction | Adresse | Rôle | Fiabilité |
| --- | --- | --- | --- |
| `void Sound_Resample8LoopReverse(void)` | `0x02001194` | Boucle interne du mixeur pour une voix 8 bits lue à l'envers, avec retour au point de boucle. | probable |
| `void Sound_Resample8OneShotReverse(void)` | `0x020012a8` | Boucle interne du mixeur pour une voix 8 bits lue à l'envers, sans boucle : s'arrête une fois la limite atteinte. | probable |
| `void Sound_FirFilter16Entry(void)` | `0x02001394` | Vérifie que le nombre d'échantillons n'est pas nul puis entre dans le filtre FIR 16 bits Sound_FirFilter16. | probable |
| `void Sound_FirFilter16(void)` | `0x020013a8` | Filtre FIR à 16 coefficients sur des échantillons 16 bits : r0 = entrée, r1 = sortie, r2 = nombre, r3 = coefficients, historique sur la pile. | probable |
| `void Sound_FirFilter8Entry(void)` | `0x020015f8` | Vérifie que le nombre d'échantillons n'est pas nul puis entre dans le filtre FIR 8 bits Sound_FirFilter8. | probable |
| `void Sound_FirFilter8(void)` | `0x0200160c` | Filtre FIR à 16 coefficients sur des échantillons 8 bits : r0 = entrée, r1 = sortie, r2 = nombre, r3 = coefficients, historique sur la pile. | probable |
| `u16 CActorHero_GetVoiceSound(u8 *arg0, s32 arg1)` | `0x0200e1ac` | Renvoie le numéro de son de voix arg pour le sexe du héros, dans gHeroVoiceSounds (0x0211787c) (22 entrées de 16 bits par sexe). | sûr |
| `void CActorMapExit_PlayStateSound(u8 *arg0)` | `0x020109c4` | Joue le son d'ouverture ou de fermeture correspondant à l'état de la porte (+0x211). | sûr |
| `void CActorMapExit_PlayOpenSound(u8 *obj)` | `0x02010a80` | Joue le son d'ouverture selon l'id de porte : 0xD2 congélateur (5), 0xD3 chaudière (6), autres sons pour 0x16, 0x17 et 0x1D, sinon un au hasard parmi deux. | sûr |
| `void CModelAnimActor_PlayAnimSounds(u8 *arg0)` | `0x02010d8c` | Joue les sons portés par les formes de l'animation (+0x15) : 1 et 0x1E pas selon le sol, 2 arrêt, sinon table data_0212fcc8. | sûr |
| `s32 CGoonController_GetSound(void *arg0, s32 arg1)` | `0x02021fd4` | Renvoie le son arg1 (0 à 9) propre à la bande de l’ennemi ; 0x47 si la bande ou l’indice est inconnu. | sûr |
| `M2C_UNK **CSFXController_Dtor(M2C_UNK **arg0)` | `0x020284a0` | Destructeur du contrôleur qui joue un son ou une musique (type 0x2D) : détruit ses paramètres (+0x18) puis la partie de base. | sûr, original |
| `u8 **CSFXController_DeletingDtor(u8 **arg0)` | `0x020284d0` | Destructeur avec suppression du contrôleur qui joue un son ou une musique (type 0x2D) : détruit ses paramètres, puis libère la mémoire. | sûr, original |
| `s32 CSFXController_GetParams(s32 arg0)` | `0x02028508` | Renvoie l’adresse des paramètres (+0x18) du contrôleur qui joue un son ou une musique (type 0x2D). | sûr, original |
| `void CSFXController_Update(u8 *arg0)` | `0x02028510` | Joue un son (avec position si donnée), une musique, un jingle, ou la musique de la salle (0x2B) ; musique et son absents arrêtent le son mémorisé. | sûr, original |
| `void CSFXController_SetParams(void *arg0, void *arg1)` | `0x02028618` | Règle le contrôleur qui joue un son ou une musique (type 0x2D) : copie musique (+0x10), son (+0x12), mode jingle (+0x14), position (+0x18) et adresse où ranger l’identifiant du son (+0x24). | sûr, original |
| `void *CSFXController_Ctor(u8 *arg0, u8 *arg1)` | `0x02028680` | Constructeur du contrôleur qui joue un son ou une musique (type 0x2D) : musique 0x2A et son 0x2A0 = aucun, sans position ni jingle. | sûr, original |
| `void *CSFXControllerParams_Ctor(u8 *arg0)` | `0x0202873c` | Constructeur des paramètres de CSFXController : musique 0x2A et son 0x2A0 = aucun (+0x10, +0x12), position neutre (+0x18), pas de jingle (+0x14). | sûr |
| `void State_SetSfxVolume(Obj *o, Fx32 a, s32 flag)` | `0x02056124` | Règle le volume des effets : arg1 de 0 à 0x1000, multiplié par 0x7F, gardé en arg0+4 (State+0x2F74) ; arg2 non nul joue un son d'essai (0x47, ou 0x48 au maximum). | sûr |
| `Fx32 State_SetMusicVolume(Fx32 a)` | `0x02056208` | Règle le volume de la musique d'après un rapport de 0 à 0x1000, multiplié par 0x7F, et renvoie ce rapport, gardé dans State+0x2F70. | sûr |
| `void CScene_PlayMusic(u8 *arg0)` | `0x02084cf8` | Relance la musique de la salle : choix du joueur State+0x449C + salle (0x2A = automatique selon l'heure, 0x2B et plus = morceau créé). | sûr |
| `u16 Room_GetMusic(s32 arg0, s32 arg1)` | `0x02088254` | Renvoie la musique de la salle arg0 pour le moment arg1 (0 matin, 1 jour, 2 soir, 3 nuit), u16 à partir de +6. | sûr |
| `M2C_UNK **CInteractableMusicKeyboard_Dtor(M2C_UNK **arg0)` | `0x02095118` | Destructeur complet de l'interaction pour le mixeur musical (CInteractableMusicKeyboard) : détache l'acteur et prévient le GPMenu, sans libérer la mémoire. | sûr, original |
| `M2C_UNK **CInteractableMusicKeyboard_DeletingDtor(M2C_UNK **arg0)` | `0x0209513c` | Destructeur de l'interaction pour le mixeur musical (CInteractableMusicKeyboard) : détache l'acteur, prévient le GPMenu, puis libère la mémoire. | sûr, original |
| `u32 CInteractableMusicKeyboard_DoAction(u8 *arg0, u32 arg1)` | `0x02095168` | Mixeur musical : 0x29 faire de la musique (message 0xA) ou 0x2A une sonnerie (message 0xB) ; popup 0x6E1 si aucune partie n'est encore sauvegardée. | sûr, original |
| `void *CInteractableMusicKeyboard_Ctor(void *arg0, void *arg1)` | `0x0209527c` | Crée le « Music Mixer » (objet 0x1C) avec « Make music » (0x29) et « Make ringtone » (0x2A). | sûr, original |
| `void *CInteractableXamStereo_DeletingDtor(void *arg0)` | `0x0209aba0` | Destructeur de l'interaction pour la chaîne XAM (CInteractableXamStereo) : détache l'acteur, prévient le GPMenu, puis libère la mémoire. | sûr, original |
| `void *CInteractableXamStereo_Dtor(void *arg0)` | `0x0209abf0` | Destructeur complet de l'interaction pour la chaîne XAM (CInteractableXamStereo) : détache l'acteur et prévient le GPMenu, sans libérer la mémoire. | sûr, original |
| `s32 CInteractableXamStereo_DoAction(u8 *arg0, s32 arg1)` | `0x0209ac38` | Chaîne « XAM Satellite Stereo » : 0x1C « Examine » amène le joueur devant puis ouvre le menu 0x22 CHotelMusicMenu. | sûr, original |
| `void *CInteractableXamStereo_Ctor(void *arg0, s32 arg1, s32 arg2)` | `0x0209ade4` | Crée la « XAM Satellite Stereo » (objet 0x69) avec l'action « Examine » (0x1C). | sûr, original |
| `void CMusicGame_OnPlayerEvent(s32 arg0, s32 arg1, M2C_UNK arg2)` | `0x020a44d0` | Rappel du lecteur de musique pendant le mixeur : sur l'événement 4 (marqueur), transmet le battement arg2 à CMusicGame_Tick si le menu courant est bien le 18. | sûr |
| `void MusicSong_OnPlayerEvent(s32 a, s32 b, s32 c)` | `0x020a7850` | Rappel du lecteur pendant une chanson ou sonnerie du joueur : à chaque marqueur, rejoue les commandes enregistrées ; à l'arrêt (événement 6), rétablit le module et libère tout. | sûr |
| `void MusicSong_PlayRingtone(u8 *arg0)` | `0x020a7e8c` | Joue la sonnerie composée par le joueur n° arg0 (0 à 2), lue dans State+0x46DC (0x40 octets chacune), sur le lecteur 2 avec la musique 0x19. | sûr |
| `void MusicSong_Play(s32 arg0, u8 *arg1)` | `0x020a8068` | Joue une chanson du joueur : arg0 = emplacement sur la carte (pages « mus » et « snd »), ou arg1 non nul = données déjà en mémoire (0x3E0 + 0x3FE0 octets). | sûr |
| `void CMusicGame_OnMicFinished(s32 arg0, void *arg1)` | `0x020a8688` | Rappel de fin d'enregistrement du microphone : lève le bit 2 de +0xA6C du mixeur reçu en arg1. | sûr |
| `void CMusicGame_MixerThread(struct Func020a8698Obj *obj)` | `0x020a8698` | Fil séparé du mixeur musical : appelle SoundMixer_Mix toutes les +0x8BC millisecondes si le verrou est libre, jusqu'à ce que +0xA6D vaille 1. | sûr |
| `void CMusicGame_TrimRecording(s32 arg0, s16 *dst, s16 *src)` | `0x020a8774` | Cherche le début du son dans l'enregistrement micro arg2 (0xA000 échantillons 16 bits), puis copie 0x7FC0 échantillons dans arg1, complétés par du silence. | sûr |
| `void MusicSong_InitInstrument(u8 *arg0, s32 arg1)` | `0x020a8898` | Remplit l'échantillon et l'instrument du son enregistré par le joueur (0x7FC0 échantillons) avec une table de 0x78 notes ; arg1 non nul = données en 16 bits. | sûr |
| `void CMusicGame_StartPlayback(u8 *arg0, s32 arg1)` | `0x020a8acc` | Met la lecture en marche (bit 0x10 de +0xA52) ; arg1 non nul = repart du début avec les réglages d'origine et le premier motif. | sûr |
| `void CMusicGame_UnloadSong(void *arg0)` | `0x020a8c3c` | Rend au module son instrument et son échantillon d'origine, libère les cinq motifs reconstruits et arrête la musique. | sûr |
| `void CMusicGame_LoadSong(void *arg0)` | `0x020a8d98` | Lance le morceau +0x946, y remplace un instrument par le son du joueur, reconstruit ses motifs, calcule la durée d'un tick et arrondit le tempo à un multiple de 5. | sûr |
| `void MusicGame_EmitPreparedTracks(u8 **arg0, s32 *arg1, u8 *arg2)` | `0x020a9184` | Convertit les choix mis en attente par le bouton PREP en commandes : pistes à basculer (0), variation de piste 4 et changement 5, puis fin de liste (10). | sûr |
| `void MusicSong_ApplyTrackMask(P *p)` | `0x020a9278` | Rétablit ou coupe le volume des 32 voies du lecteur selon le masque de 8 pistes (+2) de l'état arg0, chaque piste occupant 4 voies. | sûr |
| `void MusicSong_BuildPatterns(Trk **arg0, s32 arg1)` | `0x020a93d8` | Reconstruit quatre motifs du module en ajoutant un marqueur à chaque ligne et en ôtant certains effets, plus un motif vide ; arg1 non nul = motif vide seulement. | sûr |
| `void MusicSong_RunKeyboardCommands(u8 *s, P *p)` | `0x020a9788` | Exécute les commandes du clavier arg0 jusqu'au code 10 : 1 note (13 = relâche), 2 octave haute, 3 octave basse, 9 mode tenu à trois notes. | sûr |
| `void MusicSong_RunMixerCommands(Cmd *cmds, Snd *s, u8 **tbl, s32 flag)` | `0x020a999c` | Exécute les commandes du mixeur : 0 piste, 4 instrument, 5 variation, 6 tempo (±5, de 50 à 200), 7 et 8 filtre, 10 fin ; arg3 = musique en marche. | sûr |
| `void CMusicGame_Tick(Obj *o, s32 tick)` | `0x020aa678` | Avance le mixeur d'un tick audio : change de motif, applique les filtres, puis rejoue l'enregistrement ou lit les commandes du joueur ; arg1 non nul = nouvelle ligne. | sûr |
| `void CMusicGame_StopAudio(void *arg0)` | `0x020ab484` | Demande l'arrêt du fil audio et l'attend, décharge le morceau, puis remet le rappel de musique et la lecture normale du stylet. | sûr |
| `void MusicPattern_WriteCell(void **arg0, u8 arg1, u8 arg2, u8 arg3, s32 arg4, u8 arg5, u8 arg6)` | `0x020ab6c0` | Écrit une cellule de motif compressée et avance le pointeur arg0 : voie, note, instrument, volume, effet et paramètre ; 0xFF signifie champ absent. | sûr |
| `void MusicPattern_ReadCell(u8 **src, u8 *a, u8 *b, u8 *c, u8 *d, u8 *e, u8 *f)` | `0x020ab950` | Lit une cellule de motif compressée et avance le pointeur arg0 : voie, note, instrument, volume, effet, paramètre ; champs absents à 0xFF, octet nul = fin de ligne. | sûr |
| `void MusicSong_DecodeKeyboard(BitStream *bs, Tok *p, s32 *count)` | `0x020abad4` | Décompresse la partie clavier d'une chanson depuis le flux arg0 vers les commandes arg1 ; codes de 4 bits : 0 à 13 note, 14 octave, 15 mode tenu. | sûr |
| `void MusicSong_EncodeKeyboard(void *obj, Cmd *p, s32 n)` | `0x020abc64` | Compresse les arg2 commandes de clavier arg1 dans le flux arg0 : nombre sur 16 bits, codes de 4 bits et durées de longueur variable. | sûr |
| `void MusicSong_DecodeTrackCommand(u8 **p, u32 bs, u8 *st)` | `0x020abe04` | Décode une commande qui suit une bascule de piste : code 0 à 7 = une piste, 14 = masque de 8 pistes, sinon passage à un autre genre de commande. | sûr |
| `void MusicSong_DecodeCommandArg(u8 **arg0, s32 arg1, s32 arg2, s32 arg3)` | `0x020abedc` | Lit et ajoute une commande du genre arg3 : 0 piste (3 bits), 2 et 3 réglages de filtre (5 bits), 4 tempo, instrument ou variation. | sûr |
| `s32 MusicSong_ReadDelay(void *arg0)` | `0x020ac034` | Lit dans le flux arg0 le nombre de battements avant la commande suivante, codé sur 2 bits (1, 2, 4) ou en longueur variable. | sûr |
| `void MusicSong_WriteDelay(s32 arg0, void *arg1)` | `0x020ac0fc` | Écrit dans le flux arg1 le nombre arg0 de battements d'attente, sur 2 bits pour 1, 2 ou 4, sinon en longueur variable. | sûr |
| `void MusicSong_EncodeCommandArg(u8 *arg0, void *arg1)` | `0x020ac230` | Écrit dans le flux arg1 le paramètre de la commande arg0, avec le nombre de bits propre à son genre (piste, filtre, tempo, instrument, variation). | sûr |
| `void MusicSong_DecodeMixer(BitStream *bs, Tok *toks, s32 *count, u8 *id, Hdr *hdr)` | `0x020ac318` | Décompresse la partie mixeur d'une chanson : morceau, pistes, tempo (50 + 5 × valeur), filtre, instrument, octave et variation de départ, puis la suite des commandes. | sûr |
| `void MusicSong_EncodeMixer(void *bs, Tok *p, s32 n, u32 id, Hdr *hdr)` | `0x020ac6d4` | Compresse la partie mixeur d'une chanson dans le flux arg0 : arg1 = commandes, arg2 = nombre, arg3 = morceau, arg4 = réglages de départ. | sûr |
| `void CMusicSaveMenu_EncodeImaAdpcm(s32 arg0, s32 *dst, s16 *src, s32 len)` | `0x020acb90` | Comprime arg3 échantillons 16 bits (arg2) en IMA ADPCM 4 bits dans arg1, avec un en-tête de 4 octets ; sert au son enregistré par le joueur. | sûr |
| `void Music_ResetChannel(u32 idx)` | `0x020d05c8` | Efface la voie arg0 du module musical courant (0x24 octets, à partir de +0x3C) et la détache de toute voix (0xFF) ; sans effet si arg0 = 0xFF. | sûr |
| `s32 Music_SlidePitch(s32 a, s32 b)` | `0x020d0620` | Renvoie la hauteur arg0 décalée de arg1 pas : glissement linéaire par tables si le bit 8 du module (+0x2F) est mis, sinon glissement par période façon Amiga. | sûr |
| `void Music_UpdateFade(void)` | `0x020d0774` | Rapproche le volume général du module (+0x38) de sa cible (+0x39), du pas +0x3A à chaque tick, et demande le recalcul du volume de ses voix. | sûr |
| `void Music_TickEnvelope(u8 i, s32 ch)` | `0x020d0858` | Avance d'un tick une enveloppe de la voix arg0 (arg1 : 0 volume, 1 panoramique, 2 hauteur), avec boucles ; coupe la voix si l'enveloppe finit à volume nul. | sûr |
| `void Music_TickTonePortamento(s32 arg0)` | `0x020d0974` | Fait glisser la hauteur de la voie arg0 vers la note visée (+0xC) à la vitesse +0x11, sans la dépasser (effet G). | sûr |
| `s32 Music_ApplyFineSlide(u8 *arg0, s32 arg1, u32 arg2)` | `0x020d0a1c` | Applique un glissement fin à la valeur arg0 selon le paramètre arg1 (0xFx vers le bas, 0xxF vers le haut), entre 0 et arg2 ; renvoie 0x10 si le glissement continue à chaque tick. | sûr |
| `void Music_CutModuleVoices(void)` | `0x020d0a80` | Coupe toutes les voix logicielles qui appartiennent au module musical courant (gMusicModule (0x021424d4)). | sûr |
| `void Music_UpdateVoiceVolume(s32 idx)` | `0x020d0ac8` | Calcule le volume gauche et droit de la voix arg0 : volumes de note, voie, instrument, module et musique, enveloppes de volume et de panoramique ; 0 pendant la coupure du tremor. | sûr |
| `void Music_UpdateVoicePitch(s32 idx)` | `0x020d0d14` | Calcule le pas de lecture de la voix arg0 d'après sa hauteur, les vibratos de l'échantillon et de la voie et l'enveloppe de hauteur. | sûr |
| `void Music_ReleaseVoice(u8 i, u32 flags)` | `0x020d0e9c` | Termine la voix arg0 selon arg1 : 0 coupure, 1 suite sans fondu, 2 relâchement, 3 fondu de sortie ; le bit 0x10 garde le lien avec la voie. | sûr |
| `void Music_UpdateVoices(void)` | `0x020d1040` | À chaque tick, avance pour toutes les voix du module le fondu de sortie et les trois enveloppes, puis recalcule volume et hauteur si besoin. | sûr |
| `void Music_TickEffects(void)` | `0x020d11c4` | Applique à chaque tick les effets continus de toutes les voies (glissements, vibrato, tremor, arpège, retrig, tempo, volume global), codés comme dans Impulse Tracker (1 = A, 26 = Z). | sûr |
| `void Music_StartRowEffect(s32 idx)` | `0x020d19c0` | Traite l'effet de la voie arg0 au début d'une ligne : vitesse, sauts, glissements fins, volume, position d'échantillon, effets S spéciaux, tempo, panoramique, marqueur Z. | sûr |
| `void Music_ApplyVolumeColumn(u8 idx)` | `0x020d23a4` | Applique la colonne de volume d'une voie du module (arg0 = voie) : 0-0x40 volume, puis glissements fins, pitch, panoramique 0x80-0xC0, portamento vers la note et vibrato. | sûr |
| `void Music_StartNote(s32 arg0)` | `0x020d25f8` | Démarre la note d'une voie (arg0) sur sa voix logicielle : choisit note et échantillon via les tables de l'instrument, calcule le pitch, puis les adresses de fin et de boucle. | sûr |
| `void Music_TriggerChannel(s32 arg0, s32 arg1)` | `0x020d2720` | Déclenche une voie (arg0) : coupe ou relâche les anciennes notes selon l'instrument (0x7E = coupure, 0x7F = relâchement), alloue une voix ; arg1 non nul = portamento, sans relancer la note. | sûr |
| `void Music_ProcessRow(void)` | `0x020d29a0` | Lit une ligne du pattern compressé du module courant : note, instrument, volume et effet de chaque voie, avec le retard de note (effet 0x13, paramètre 0xDx). | sûr |
| `s32 Music_AdvanceOrder(void)` | `0x020d2bdc` | Passe au pattern suivant de la liste d'ordre (0xFE = saut, 0xFF = fin) ; à la fin, boucle si le drapeau 1 de +0x29 est mis, sinon arrête et renvoie 1. | sûr |
| `void Music_LoadPatterns(void *s, Hdr *h, s32 useHeap)` | `0x020d2d1c` | Charge les patterns du module courant depuis SoundData.rom (arg0 = fichier, arg1 = en-tête, arg2 = tas au lieu de la réserve) ; la table de pointeurs va en +0xC. | sûr |
| `void Music_LoadSamples(Stream *s, Hdr *h, s32 useHeap)` | `0x020d2f00` | Charge les en-têtes d'échantillons (0x24 octets chacun, indices à partir de 1) et leurs données PCM 8 ou 16 bits pour le module courant ; mêmes arguments que le chargement des patterns. | sûr |
| `void Music_LoadInstruments(Stream *s, Hdr *h, s32 useHeap)` | `0x020d3270` | Charge les instruments du module courant (0x20 octets chacun) : tables de 0x78 notes et échantillons, plus trois enveloppes volume, panoramique et pitch, en partageant les données identiques. | sûr |
| `void Music_LoadSong(u16 id, s32 useHeap)` | `0x020d38f4` | Charge le morceau arg0 de SoundData.rom dans le module courant : tempo, vitesse, voies (64 au plus), liste d'ordre, instruments, échantillons et patterns ; arg1 = allouer sur le tas. | sûr |
| `u32 SoundMixer_AllocVoice(s32 a0, s32 a1, s32 a2, u8 *p3)` | `0x020d3b54` | Cherche une voix logicielle libre, sinon vole la voix de musique déjà relâchée dont le volume est le plus bas. Renvoie son numéro, ou 0xFF si aucune ne convient. | sûr |
| `void Music_FadeSlotVolume(s32 arg0, s8 arg1, s8 arg2, s8 arg3)` | `0x020d3c5c` | Fondu de volume du lecteur arg0 (0 à 2) : arg1 = départ (0xFF = inchangé), arg2 = volume visé (0x80 normal), arg3 = pas par tick (0 = immédiat). | sûr |
| `void Music_TickSlot(s32 arg0)` | `0x020d3cb8` | Avance d'un tick le lecteur arg0 s'il joue (+0x28 = 1) : libère les voix finies, lit la ligne ou l'ordre suivant, puis met à jour effets, fondu et enveloppes. | sûr |
| `void Music_RefreshSlotVolumes(s32 arg0)` | `0x020d3e78` | Recalcule le volume et le panoramique de toutes les voix actives du lecteur arg0 (4 = les trois lecteurs), par exemple après un changement du volume général de la musique. | sûr |
| `void Music_UpdateTickLength(s32 idx)` | `0x020d3f48` | Recalcule la durée d'un tick en échantillons (+0x18 et +0x1C) du lecteur arg0 (4 = tous) à partir de la fréquence de mixage et du tempo en BPM (+0x2D). | sûr |
| `void Music_SetSlotTempo(s32 arg0, u32 arg1)` | `0x020d41e4` | Change le tempo du lecteur arg0 : arg1 en BPM, limité entre 0x20 et 0xFF, écrit en +0x2D, puis recalcule la durée d'un tick. | sûr |
| `void Music_SeekSlot(s32 arg0, s8 arg1, u32 arg2)` | `0x020d423c` | Place le lecteur arg0 à la position arg1 de la liste d'ordre et saute arg2 lignes du pattern, puis remet à zéro les compteurs de tick. | sûr |
| `void Music_StopSlot(s32 arg)` | `0x020d43ec` | Arrête le lecteur arg0 (4 = tous) : envoie l'événement 6 au callback, coupe ses voix et libère ses données ; arrêter le jingle (1) relance la musique (0). | sûr |
| `void Music_ResumeSlot(s32 arg0)` | `0x020d4710` | Reprend le lecteur arg0 mis en pause : recopie ses voix sauvées en +0xD3C dans les voix libres, recalcule tempo et volumes, puis passe l'état +0x28 à 1. | sûr |
| `void Music_PauseSlot(s32 arg0)` | `0x020d4884` | Met en pause le lecteur arg0 : sauve ses voix actives en +0xD3C, les libère pour les autres sons et passe l'état +0x28 à 2. | sûr |
| `void Music_PlaySlot(s32 arg0, u16 arg1, u32 arg2)` | `0x020d498c` | Joue un morceau : arg0 = lecteur (0 musique, 1 jingle qui met la musique en pause, 2 sonnerie), arg1 = morceau, arg2 = drapeaux (1 = boucle, 4 = tas). | sûr |
| `void Music_FreeFinishedSlots(void)` | `0x020d4cac` | Parcourt les trois lecteurs et libère ceux qui sont chargés mais arrêtés (état +0x28 = 0) ; appelée à chaque image par la mise à jour du son. | sûr |
| `void Music_SetCallback(s32 arg0)` | `0x020d4d08` | Installe la fonction appelée par le lecteur de modules (arg0) ; elle reçoit un code d'événement : 0 fin, 1 boucle, 4 marqueur, 5 saut d'ordre, 6 arrêt. | sûr |
| `void Music_InitPlayer(void)` | `0x020d4d18` | Remet à zéro l'état des trois lecteurs de modules et réserve 500 000 octets (0x7A120) pour charger les morceaux de musique. | sûr |
| `void Music_OnPlayerEvent(s32 arg0, s32 arg1, s32 arg2)` | `0x020d4d7c` | Callback normal du lecteur : note la fin (bit 2) ou la boucle (bit 0x10) dans gSound (0x021424f8)+0xB, garde la valeur du marqueur en +4 et remonte la musique après une sonnerie. | sûr |
| `void Sound_SetPosition(s32 a, s32 b)` | `0x020d4e64` | Place un effet sonore dans le monde : arg0 = identifiant rendu au lancement, arg1 = pointeur vers la position x, y, z, ou 0 pour un son sans position. | sûr |
| `void Sound_SetVolume(M2C_UNK arg0, s32 arg1)` | `0x020d4edc` | Change le volume d'un effet sonore en cours : arg0 = identifiant rendu au lancement, arg1 = volume limité entre 0 et 0x40. | sûr |
| `void Sound_SetPitch(s32 a, s32 b)` | `0x020d4f64` | Change la hauteur d'un effet sonore en cours : arg0 = identifiant, arg1 = fréquence de lecture en Hz ; une valeur négative le joue à l'envers. | sûr |
| `void Sound_IsPlaying(void)` | `0x020d4fdc` | Renvoie 1 si l'effet sonore d'identifiant arg0 est encore en cours, sinon 0 ; simple appel au test de voix. | sûr |
| `s32 Music_StopRingtone(void)` | `0x020d4fe8` | Arrête le lecteur 2 (sonnerie de téléphone) et remonte le volume de la musique à 0x80 ; ne fait rien si le son est verrouillé (bit 0x20). | sûr |
| `s32 Music_StopAll(void)` | `0x020d508c` | Arrête les trois lecteurs, oublie la musique courante (0x2A en gSound (0x021424f8)+0xA) et efface l'état de pause ; ne fait rien si le bit 0x20 est mis. | sûr |
| `s32 Music_Resume(void)` | `0x020d5130` | Reprend la musique principale (lecteur 0) mise en pause et efface le bit 1 de gSound (0x021424f8)+0xB ; sans effet si le bit de verrouillage 0x20 est mis. | sûr |
| `s32 Music_Pause(void)` | `0x020d51cc` | Met en pause la musique principale (lecteur 0) et met le bit 1 de gSound (0x021424f8)+0xB ; sans effet si le bit de verrouillage 0x20 est mis. | sûr |
| `void Music_PlayRingtone(u32 arg0)` | `0x020d5268` | Joue la musique arg0 sur le lecteur 2 en baissant la musique de fond à 0x40 ; le jeu passe 0x19 à 0x1C pour les quatre sonneries de téléphone. | sûr |
| `s32 Music_PlayJingle(u32 arg0)` | `0x020d5368` | Joue une fois la musique arg0 sur le lecteur 1 ; la musique de fond est mise en pause puis reprend à la fin. Un numéro à partir de 0x2A donne 0. | sûr |
| `void Music_Play(u32 arg0)` | `0x020d544c` | Lance la musique de fond arg0 (0 à 0x29), ligne de gMusicTable (0x02136c10) : u16 morceau, u8 drapeaux. Ne la relance pas si elle joue déjà ; un numéro trop grand donne 0. | sûr |
| `void Sound_StopAll(void)` | `0x020d5570` | Arrête les 16 emplacements d'effets sonores ; la musique n'est pas touchée. Appelée notamment à la fermeture de la carte. | sûr |
| `void Sound_Stop(M2C_UNK arg0)` | `0x020d5604` | Arrête l'effet sonore dont l'identifiant (rendu au lancement) est arg0 et libère ses données ; sans effet si l'identifiant n'est plus valable. | sûr |
| `s32 Sound_PlayAt(s32 arg0, s32 arg1)` | `0x020d5680` | Joue l'effet sonore arg0 à la position arg1 (x, y, z, ou 0) avec une variante au hasard prise dans gSoundTable (0x02136cb8) et gSoundSamples (0x02137738). Renvoie l'identifiant, -1 si échec. | sûr |
| `s32 Sound_PlayIfStopped(s32 arg0, s32 arg1)` | `0x020d5814` | Joue l'effet sonore arg0 seulement si l'identifiant arg1 ne joue plus. Renvoie le nouvel identifiant, ou arg1 si l'ancien son est encore en cours. | sûr |
| `s32 Sound_Play(s32 arg0)` | `0x020d59bc` | Joue l'effet sonore arg0 : gSoundTable (0x02136cb8) donne nombre de variantes et première ligne, gSoundSamples (0x02137738) l'échantillon et la fréquence. Renvoie l'identifiant, -1 si échec. | sûr |
| `void Sound_ReleaseVideoChannels(void)` | `0x020d5b50` | Rend au jeu les canaux matériels 4 et 5 (masque 0x30 des canaux libres) après la fermeture d'une vidéo Bink. | sûr |
| `void Sound_ReserveVideoChannels(void)` | `0x020d5bd4` | Coupe les effets sonores qui occupent les canaux matériels 4 et 5, puis retire ces canaux du masque libre pour le son d'une vidéo Bink. | sûr |
| `void Sound_SetOutputFilter(S12 s, s32 d)` | `0x020d5cb8` | Applique un filtre à tout le mixage logiciel : la structure de 12 octets passée par valeur donne type, qualité, fréquence de coupure et fréquence d'échantillonnage. | sûr |
| `void Music_SetVolume(s32 a)` | `0x020d5d44` | Règle le volume général de la musique (arg0, 0 à 0x7F) et met à jour les voix en cours ; utilisée par le curseur des options. | sûr |
| `void Sound_SetMasterVolume(s32 a)` | `0x020d5dbc` | Règle le volume général des effets sonores (arg0, 0 à 0x7F) et met à jour les 16 emplacements ; utilisée par le curseur des options. | sûr |
| `void Sound_SetSoftwareVoiceCount(s32 arg0)` | `0x020d5e34` | Fixe le nombre de voix logicielles du mixeur (arg0, 0x20 au départ), coupe celles en trop et garde la valeur en gSound (0x021424f8)+9. | sûr |
| `void Music_SelectCallback(s32 arg0)` | `0x020d5ea8` | Choisit le callback du lecteur de musique dans la table gMusicCallbacks (0x021287c4) : arg0 = indice ; le mini-jeu musical remet l'indice 0 en quittant. | sûr |
| `void SoundFilter_MakeParams(Rec *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4)` | `0x020d5f2c` | Remplit les 12 octets de réglage d'un filtre : arg0 = sortie, arg1 = type, arg2 = fréquence d'échantillonnage, arg3 = fréquence de coupure, arg4 = qualité. | sûr |
| `void SoundFilter_MakeNone(S12 *arg0)` | `0x020d5f80` | Remplit dans arg0 un réglage de filtre de type 7, c'est-à-dire aucun filtre. | sûr |
| `void Sound_OnVBlank(void)` | `0x020d5fbc` | Appelée par le gestionnaire d'image de l'ITCM : vide la file de commandes son puis lance le mixage, ou le reporte (bit 0x40) si une fonction du son est en cours. | probable |
| `void Sound_Update(void)` | `0x020d6048` | Mise à jour du son à chaque image : place l'écoute à la position du joueur, calcule son axe droit depuis l'orientation de la caméra, libère les lecteurs et sons finis. | sûr |
| `void Sound_StartOutput(void)` | `0x020d62a0` | Relance la sortie du mixeur si le son est initialisé ; appelée après un accès long comme la sauvegarde. | sûr |
| `void Sound_StopOutput(void)` | `0x020d62f0` | Coupe la sortie du mixeur si le son est initialisé ; appelée avant un accès long, par exemple à la cartouche de sauvegarde. | sûr |
| `void Sound_Init(void)` | `0x020d637c` | Initialise tout le son du jeu : mixeur, 0x20 voix logicielles, callback de musique et système audio de Bink, puis démarre la sortie. Appelée par main. | sûr |
| `void SoundVoice_UpdateVolumePan(s32 h)` | `0x020d64d0` | Recalcule volume et panoramique d'un effet (arg0) ; en 3D : volume plein jusqu'à 25 unités du joueur, puis baisse, et silence à partir de 85 unités. | sûr |
| `void SoundVoice_SetupHwChannel(u32 h)` | `0x020d67f8` | Prépare le canal matériel d'un effet (arg0) : format PCM8, PCM16 ou ADPCM, boucle, volume, panoramique et fréquence. | sûr |
| `s32 SoundVoice_LoadSample(s32 idx, Voice *v, s32 flag, Param p)` | `0x020d6a00` | Charge l'échantillon arg0 de SoundData.rom dans la voix arg1 ; prend un canal matériel ou une voix logicielle, décode l'ADPCM au besoin et applique le filtre arg3. Renvoie 1 si réussi. | sûr |
| `void SoundMixer_StartTimers(void)` | `0x020d6ed4` | Démarre les minuteurs matériels 2 et 3 en cascade à la fréquence du mixeur ; appelée par l'alarme de lancement pour compter les échantillons joués. | sûr |
| `void SoundMixer_ApplyDeclick(s16 *buf, s32 n)` | `0x020d6f28` | Ajoute au tampon stéréo arg0 (arg1 échantillons) le reste des voix coupées, réduit d'un trente-deuxième à chaque échantillon, pour éviter les claquements. | sûr |
| `s32 SoundVoice_GetHandle(s32 arg0)` | `0x020d700c` | Construit l'identifiant de l'effet placé à l'emplacement arg0 (0 à 15) : emplacement dans les 8 bits bas, numéro d'échantillon au-dessus. | sûr |
| `void Sound_DecodeImaAdpcm(void *dst, u32 *src, u32 n, s32 is16)` | `0x020d7028` | Décode de l'IMA ADPCM : arg0 = sortie, arg1 = données avec en-tête de 4 octets, arg2 = nombre d'échantillons, arg3 = 1 pour sortir en 16 bits, 0 en 8 bits. | sûr |
| `void SoundMixer_CutVoice(s32 idx)` | `0x020d712c` | Coupe la voix logicielle arg0 et garde sa dernière valeur dans l'accumulateur anti-claquement gauche et droit du mixeur. | sûr |
| `void SoundVoice_SetPosition(u32 arg0, u32 *arg1)` | `0x020d7204` | Écrit la position 3D d'un effet valable (arg0) en +0x38, ou retire le mode 3D si arg1 vaut 0, puis recalcule volume et panoramique. | sûr |
| `void SoundVoice_SetVolume(u32 arg0, s32 arg1)` | `0x020d72dc` | Écrit le volume d'un effet valable (arg0), limité entre 0 et 0x40, puis recalcule son volume réel. | sûr |
| `void SoundVoice_SetPitch(u32 h, s32 t)` | `0x020d7388` | Change la fréquence de lecture d'un effet valable (arg0 = identifiant, arg1 = Hz) ; un changement de signe inverse le sens de lecture d'une voix logicielle. | sûr |
| `s32 SoundVoice_IsPlaying(u32 arg0)` | `0x020d761c` | Vérifie que l'identifiant arg0 désigne encore le même son chargé et non arrêté dans les 16 emplacements. Renvoie 1 ou 0. | sûr |
| `void SoundVoice_Stop(u32 idx, s32 mode)` | `0x020d767c` | Arrête un effet (arg0) : sur canal matériel, libération différée après la commande ; sur voix logicielle, coupure et libération immédiates. arg1 = mode d'attente. | sûr |
| `u32 SoundVoice_Play(u16 id, s32 flag, Param p, s32 *pos)` | `0x020d7808` | Lance l'échantillon arg0 dans un des 16 emplacements : arg1 = canal matériel permis, puis réglage de filtre et position 3D ou 0. Renvoie l'identifiant ou -1. | sûr |
| `void SoundFilter_ProcessRing(u8 *arg0, Ring *arg1, u32 arg2)` | `0x020d7afc` | Filtre arg2 échantillons d'un tampon circulaire (arg1) avec le filtre arg0, en 8 ou 16 bits, et garde l'historique pour la suite au retour du tampon. | sûr |
| `void SoundFilter_BiquadS8(s8 *in, s8 *out, u32 n, s16 *c, s8 *state)` | `0x020d7f84` | Filtre récursif du second ordre sur des échantillons 8 bits : entrée, sortie, nombre, cinq coefficients en 2.14 et état précédent. | sûr |
| `void SoundFilter_BiquadS16(s16 *in, s16 *out, u32 n, s16 *c, s16 *state)` | `0x020d809c` | Filtre récursif du second ordre sur des échantillons 16 bits : entrée, sortie, nombre, cinq coefficients en 2.14 et état précédent. | sûr |
| `void SoundFilter_ComputeCoefs(u8 *arg0)` | `0x020d81c4` | Calcule les cinq coefficients du filtre arg0 selon son type : 3 passe-bas, 4 passe-haut, 5 passe-bande, 6 coupe-bande, à partir de la fréquence et de la qualité. | sûr |
| `void SoundMixer_OnCaptureAlarm(void)` | `0x020d834c` | Alarme périodique de la capture : filtre la moitié prête des deux tampons de capture puis vide le cache pour qu'ils soient rejoués. | sûr |
| `void SoundMixer_StartCapture(void)` | `0x020d83b0` | Met en route les deux unités de capture sonore et rejoue leurs tampons par les canaux 1 et 3, avec filtre au besoin ; sans effet si aucun mode n'est choisi. | sûr |
| `void SoundMixer_SetFilter(Cfg cfg)` | `0x020d871c` | Installe un filtre sur les tampons gauche et droit du mixeur logiciel : types 0 et 1 préréglés, 2 à 6 calculés, 7 aucun. | sûr |
| `void SoundMixer_SetMusicVolume(s8 arg0)` | `0x020d87d4` | Écrit le volume général de la musique en gSoundMixer (0x02142848)+0x664 puis recalcule le volume des trois lecteurs. | sûr |
| `void SoundMixer_SetSfxVolume(s8 arg0)` | `0x020d87f0` | Écrit le volume général des effets en gSoundMixer (0x02142848)+0x665 puis recalcule le volume des 16 emplacements. | sûr |
| `void SoundMixer_SetVoiceCount(u8 n)` | `0x020d8828` | Fixe le nombre de voix logicielles mixées (arg0) et coupe les effets et notes de musique qui utilisaient les voix supprimées. | sûr |
| `void SoundMixer_SetRate(u32 arg0)` | `0x020d8948` | Change la fréquence de mixage (arg0 en Hz, 0x8000 par défaut) : arrête la sortie, recalcule période et tempos, puis la relance. | sûr |
| `void SoundMixer_Mix(void)` | `0x020d8a70` | Cœur du mixeur : mesure le temps joué par le minuteur 3, avance les trois lecteurs de musique et mixe les voix dans le tampon stéréo de 0x800 échantillons. | sûr |
| `void SoundVoice_ReleaseFinished(void)` | `0x020d8cb4` | Parcourt les 16 emplacements : libère la mémoire et le canal des effets terminés, et met à jour volume et panoramique des effets 3D encore actifs. | sûr |
| `void SoundMixer_Start(void)` | `0x020d8ea0` | Démarre la sortie si elle est arrêtée : vide les tampons, prépare les canaux 0 (gauche) et 2 (droite), la capture et l'alarme de départ. | sûr |
| `s32 SoundMixer_Stop(void)` | `0x020d8ff8` | Arrête les canaux et les minuteurs 2 et 3 du mixeur, puis note l'arrêt avec le bit 4 de gSoundMixer (0x02142848)+0xC. | sûr |
| `void SoundMixer_Init(void)` | `0x020d907c` | Ouvre SoundData.rom, réserve les tampons du mixeur et la table de bruit, règle les volumes à 0x7F, 16 voix et une fréquence de 0x8000 Hz. | sûr |
| `void SND_SetOutputSelector(M2C_UNK arg0, M2C_UNK arg1, M2C_UNK arg2, s32 arg3)` | `0x020fd174` | Fonction de bibliothèque : son. | sûr, bibliothèque |
| `void SND_SetMasterVolume(M2C_UNK arg0)` | `0x020fd1a8` | Fonction de bibliothèque : son. | sûr, bibliothèque |
| `void SND_SetupChannelPcm(s32 arg0, s32 arg1, M2C_UNK arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 arg8, s32 arg9)` | `0x020fd1d4` | Fonction de bibliothèque : son. | sûr, bibliothèque |
| `void SND_SetChannelPan(s32 arg0, s32 arg1)` | `0x020fd22c` | Fonction de bibliothèque : son. | sûr, bibliothèque |
| `void SND_SetChannelVolume(M2C_UNK arg0, M2C_UNK arg1, M2C_UNK arg2)` | `0x020fd258` | Fonction de bibliothèque : son. | sûr, bibliothèque |
| `void SND_SetChannelTimer(s32 arg0, s32 arg1)` | `0x020fd28c` | Fonction de bibliothèque : son. | sûr, bibliothèque |
| `void SND_UnlockChannel(s32 arg0, s32 arg1)` | `0x020fd2b8` | Fonction de bibliothèque : son. | sûr, bibliothèque |
| `void SND_LockChannel(s32 arg0, s32 arg1)` | `0x020fd2e4` | Fonction de bibliothèque : son. | sûr, bibliothèque |
| `void SND_SetupAlarm(M2C_UNK arg0, M2C_UNK arg1, M2C_UNK arg2, M2C_UNK arg3, s32 arg4)` | `0x020fd310` | Fonction de bibliothèque : son. | sûr, bibliothèque |
| `void SND_SetupCapture(s32 arg0, s32 arg1, M2C_UNK arg2, M2C_UNK arg3, s32 arg4, s32 arg5, s32 arg6)` | `0x020fd354` | Fonction de bibliothèque : son. | sûr, bibliothèque |
| `void SND_StopTimer(u32 arg0, u32 arg1, u32 alarmMask, u32 arg3)` | `0x020fd3a0` | Fonction de bibliothèque : son. | sûr, bibliothèque |
| `void SND_StartTimer(s32 arg0, s32 arg1, s32 arg2, s32 arg3)` | `0x020fd410` | Fonction de bibliothèque : son. | sûr, bibliothèque |
| `void SND_Init(void)` | `0x020fd444` | Fonction de bibliothèque : son. | sûr, bibliothèque |
| `s32 SND_CountWaitingCommand(void)` | `0x020fd600` | Fonction de bibliothèque : son. | sûr, bibliothèque |
| `s32 SND_CountReservedCommand(void)` | `0x020fd620` | Fonction de bibliothèque : son. | probable, bibliothèque |
| `s32 SND_CountFreeCommand(void)` | `0x020fd660` | Fonction de bibliothèque : son. | sûr, bibliothèque |
| `s32 SND_IsFinishedCommandTag(s32 arg0)` | `0x020fd6a0` | Fonction de bibliothèque : son. | sûr, bibliothèque |
| `s32 SND_GetCurrentCommandTag(void)` | `0x020fd6f4` | Fonction de bibliothèque : son. | sûr, bibliothèque |
| `void SND_WaitForFreeCommand(s32 arg0)` | `0x020fd734` | Fonction de bibliothèque : son. | sûr, bibliothèque |
| `void SND_WaitForCommandProc(s32 arg0)` | `0x020fd7c4` | Fonction de bibliothèque : son. | sûr, bibliothèque |
| `BOOL SND_FlushCommand(u32 flags)` | `0x020fd854` | Fonction de bibliothèque : son. | sûr, bibliothèque |
| `void SND_PushCommand(s32 arg0)` | `0x020fda14` | Fonction de bibliothèque : son. | sûr, bibliothèque |
| `s32 SND_AllocCommand(s32 arg0)` | `0x020fda5c` | Fonction de bibliothèque : son. | sûr, bibliothèque |
| `UnkSndCommand *SND_RecvCommandReply(u32 flags)` | `0x020fdaf8` | Fonction de bibliothèque : son. | sûr, bibliothèque |
| `void SND_CommandInit(void)` | `0x020fdc2c` | Fonction de bibliothèque : son. | sûr, bibliothèque |
| `void SNDi_CallAlarmHandler(s32 arg0)` | `0x020fdd44` | Fonction de bibliothèque : son. | sûr, bibliothèque |
| `u8 SNDi_SetAlarmHandler(s32 arg0, s32 arg1, s32 arg2)` | `0x020fdda4` | Fonction de bibliothèque : son. | sûr, bibliothèque |
| `void SNDi_IncAlarmId(s32 arg0)` | `0x020fddd4` | Fonction de bibliothèque : son. | sûr, bibliothèque |
| `void SND_AlarmInit(void)` | `0x020fddf4` | Fonction de bibliothèque : son. | sûr, bibliothèque |
| `void SNDi_InitSharedWork(UnkSndSharedWork *work)` | `0x020fde24` | Fonction de bibliothèque : son. | sûr, bibliothèque |
| `u16 SND_GetChannelStatus(void)` | `0x020fded8` | Fonction de bibliothèque : son. | sûr, bibliothèque |

### itcm

ITCM (mémoire rapide), toujours chargé, 9 fonctions.

| Fonction | Adresse | Rôle | Fiabilité |
| --- | --- | --- | --- |
| `void Sound_MixVoices(void)` | `0x01ff8330` | Mélange les voix logicielles listées en gSoftwareVoices (0x02142548) (24 octets chacune) dans les tampons gauche et droit 16 bits, puis limite à ±0x7F00 ; r0 = nombre d'échantillons. | probable |
| `void Sound_Resample8Fast(void)` | `0x01ff870c` | Boucle interne du mixeur : lit une voix 8 bits par groupes de 4 échantillons avec interpolation linéaire et volumes gauche/droite, sans test de fin. | probable |
| `void Sound_Resample8Slow(void)` | `0x01ff87d8` | Boucle interne du mixeur pour une voix 8 bits jouée plus lentement que sa fréquence : ne lit un nouvel échantillon que lorsque la fraction déborde. | probable |
| `void Sound_Resample8Loop(void)` | `0x01ff8880` | Boucle interne du mixeur pour une voix 8 bits : interpole, applique les volumes et revient au point de boucle en fin d'échantillon. | probable |
| `void Sound_Resample8OneShot(void)` | `0x01ff8994` | Boucle interne du mixeur pour une voix 8 bits sans boucle : interpole, applique les volumes et s'arrête à la fin de l'échantillon. | probable |
| `void Sound_Resample16Fast(void)` | `0x01ff8a80` | Boucle interne du mixeur : lit une voix 16 bits par groupes de 4 échantillons avec interpolation linéaire et volumes gauche/droite, sans test de fin. | probable |
| `void Sound_Resample16Slow(void)` | `0x01ff8b58` | Boucle interne du mixeur pour une voix 16 bits jouée plus lentement que sa fréquence : nouvel échantillon lu seulement quand la fraction déborde. | probable |
| `void Sound_Resample16Loop(void)` | `0x01ff8c00` | Boucle interne du mixeur pour une voix 16 bits : interpole, applique les volumes et revient au point de boucle en fin d'échantillon. | probable |
| `void Sound_Resample16OneShot(void)` | `0x01ff8d14` | Boucle interne du mixeur pour une voix 16 bits sans boucle : interpole, applique les volumes et s'arrête à la fin de l'échantillon. | probable |
