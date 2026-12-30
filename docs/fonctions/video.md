# Vidéos

*Les Sims 2 (DS), version Europe `ASJP`. [Retour à l’index](README.md)*

Les films sont des fichiers `.bik` : `Video_Open` (`0x02048d84`) les ouvre, `Video_Update` (`0x02048be0`) avance d'une image, `Video_Close` (`0x02048b7c`) ferme. Le décodage est celui de la bibliothèque Bink (`BinkOpen`, `BinkVideo_...`, `BinkAudio_...`).

### Pour un mod

- **Passer les vidéos** : faites rendre 1 à `Video_IsFinished` (`0x02048bd8`) ; le jeu ferme alors le film comme s'il était terminé. Non essayé.
- **Remplacer une vidéo** : l'app sait réimporter un film dans ce format, sans code.

## Toutes les fonctions

119 fonctions. *Fiabilité* : voir la [légende](README.md#légende).

### main

Module principal, toujours chargé, 119 fonctions.

| Fonction | Adresse | Rôle | Fiabilité |
| --- | --- | --- | --- |
| `void Video_FreeCallback(void)` | `0x020489fc` | Rappel de libération donné au lecteur Bink : rend le bloc avec Mem_Free. | sûr |
| `void Video_AllocCallback(M2C_UNK arg0)` | `0x02048a08` | Rappel d'allocation donné au lecteur Bink : réserve la mémoire dans le tas 3. | sûr |
| `void Video_CenterRects(Obj *o)` | `0x02048a1c` | Centre les rectangles source et destination de la vidéo dans l'écran de 256 x 192 pixels. | sûr |
| `s32 Video_Close(Unk02048b7c *obj)` | `0x02048b7c` | Ferme la vidéo Bink en cours et libère ses tampons. | sûr |
| `u8 Video_IsFinished(void *arg0)` | `0x02048bd8` | Renvoie l'octet +4 du lecteur vidéo : 1 quand la vidéo est terminée. | sûr |
| `u8 Video_Update(u8 *arg0, s32 arg1)` | `0x02048be0` | Décode et affiche l'image suivante de la vidéo arg0 ; arg1 = 1 force l'affichage, renvoie 1 à la fin. | sûr |
| `s32 Video_Open(void *arg0, void *arg1)` | `0x02048d84` | Ouvre la vidéo Bink dont le nom est en arg1+4, en ajoutant l'extension « .bik ». | sûr |
| `Unk02048f7c *Video_Dtor(Unk02048f7c *obj)` | `0x02048f7c` | Destructeur du lecteur vidéo Bink global : ferme la vidéo et libère ses ressources. | sûr |
| `void Video_Ctor(void *arg0)` | `0x02048fe4` | Constructeur du lecteur vidéo Bink global : aucun fichier ouvert, champs à zéro. | sûr |
| `void Video_ParamsCtor(void *arg0)` | `0x02049028` | Remplit les paramètres de lecture par défaut d'une vidéo : plein écran, 256 x 192 pixels. | sûr |
| `void CVideoScreenMenu_Dtor(M2C_UNK **arg0)` | `0x02058f24` | Destructeur de l'écran vidéo : remet les tables virtuelles, sans libérer la mémoire de l'objet. | sûr, original |
| `M2C_UNK **CVideoScreenMenu_DeletingDtor(M2C_UNK **arg0)` | `0x02058f40` | Destructeur de l'écran vidéo : remet les tables virtuelles, puis libère la mémoire de l'objet. | sûr, original |
| `void CVideoScreenMenu_Stop(void)` | `0x02058f70` | Ferme l'écran vidéo : arrête la vidéo si elle joue encore et remet la mémoire vidéo 3D en mode 4. | sûr, original |
| `void CVideoScreenMenu_Update(void *arg0)` | `0x02058fb8` | Avance la vidéo ; à la fin, ouvre le menu +0x24 sur l'écran principal et le menu +0x28 sur l'autre, avec la salle State+0x50 si c'est la vidéo 0. | sûr, original |
| `void CVideoScreenMenu_Start(u8 *arg0)` | `0x02059088` | Joue la vidéo numéro +0x2C : 0 Movies/Alien, 1 Movies/RatFemale, 2 Movies/RatMale, 3 Movies/Sims1, sur la couche 3 en mode mémoire vidéo 5. | sûr, original |
| `unsigned int RADTimerRead(void)` | `0x020daea8` | Horloge de la bibliothèque Bink : renvoie le nombre de millisecondes écoulées depuis le premier appel, calculé avec le compteur de temps de la DS. | sûr, bibliothèque |
| `void *BinkSound_OpenSystem(u32 arg0)` | `0x020dafa0` | Donne à Bink la sortie son de la DS : les 16 bits bas de arg0 sont les canaux permis (0x30 dans le jeu), les suivants les alarmes. Renvoie la fonction d'ouverture. | sûr |
| `s32 BinkSound_Open(void *arg0, s32 arg1, s32 arg2, s32 arg3)` | `0x020dafe8` | Ouvre une piste sonore Bink : arg1 = fréquence, arg2 = bits, arg3 = nombre de voies ; remplit les fonctions de la structure de 0x17C octets. Renvoie 1 si réussi. | sûr |
| `void BinkSound_Close(u8 *arg0)` | `0x020db0f4` | Ferme une piste sonore Bink : la coupe, arrête canaux et alarme, les rend au jeu puis libère le tampon. | sûr |
| `s32 BinkSound_Pause(void *arg0, s32 arg1)` | `0x020db124` | Écrit l'état de pause (arg1) d'une piste sonore Bink en +0x84 et le renvoie ; la piste joue du silence tant qu'il vaut 1. | sûr |
| `s32 BinkSound_SetOnOff(Func020db130Obj *arg0, s32 arg1)` | `0x020db130` | Active ou coupe une piste sonore Bink : écrit arg1 en +0x64 et le renvoie ; à 0, la sortie est remplie de silence. | sûr |
| `void BinkSound_SetPan(void *arg0, s32 arg1)` | `0x020db13c` | Règle le panoramique d'une piste Bink (arg1 de 0 à 0x10000, 0x8000 au centre) ; en stéréo, ajuste le volume des deux canaux. | sûr |
| `void BinkSound_SetVolume(u8 *o, s32 v)` | `0x020db1a4` | Règle le volume d'une piste Bink (arg1 de 0 à 0x7FFF) sur ses canaux matériels, en tenant compte du panoramique en stéréo. | sûr |
| `s32 BinkSound_Unlock(void)` | `0x020db2c0` | Fonction de déverrouillage du tampon son de Bink, vide sur DS car l'alarme copie elle-même les données ; renvoie toujours 0. | sûr |
| `s32 BinkSound_Lock(void)` | `0x020db2c8` | Fonction de verrouillage du tampon son de Bink, vide sur DS car l'alarme copie elle-même les données ; renvoie toujours 0. | sûr |
| `s32 BinkSound_Ready(void *arg0)` | `0x020db2d0` | Appelée par Bink pour savoir si la piste accepte du son : démarre les canaux au premier appel, puis renvoie toujours 0. | sûr |
| `s32 BinkSound_SetupChannels(Strm *s)` | `0x020db2fc` | Prépare le tampon circulaire en quatre parties, les canaux PCM8 ou PCM16 (un ou deux) et l'alarme périodique d'une piste sonore Bink. Renvoie 1 si réussi. | sûr |
| `void BinkSound_OnAlarm(Func020db4b8Obj *arg0)` | `0x020db4b8` | Alarme de remplissage d'une piste sonore Bink : appelle la fonction mono ou stéréo placée en +0xAC de la piste. | sûr |
| `void BinkSound_FillStereo(u8 *arg0)` | `0x020db4d0` | Remplit le quart suivant du tampon d'une piste stéréo en séparant gauche et droite, ou met du silence si la piste est coupée, en pause ou à court de données. | sûr |
| `void BinkSound_FillMono(u8 *arg0)` | `0x020db66c` | Remplit le quart suivant du tampon d'une piste mono par simple copie, ou met du silence si la piste est coupée, en pause ou à court de données. | sûr |
| `void BinkSound_StopChannels(void *arg0)` | `0x020db788` | Arrête les canaux et l'alarme d'une piste sonore Bink et attend que l'ordre soit traité par l'ARM7. | sûr |
| `void BinkSound_StartChannels(Snd *s)` | `0x020db7e0` | Démarre ensemble le ou les canaux matériels d'une piste sonore Bink et son alarme de remplissage. | sûr |
| `s32 BinkSound_FreeChannels(Obj *o)` | `0x020db818` | Déverrouille les canaux d'une piste sonore Bink et les remet, avec l'alarme, dans les masques de ressources libres. | sûr |
| `s32 BinkSound_AllocChannels(Obj *p)` | `0x020db8c4` | Prend une alarme et un canal libres (deux canaux en stéréo) pour une piste sonore Bink et les verrouille. Renvoie 0 s'il en manque. | sûr |
| `s32 BinkFile_Open(void *arg0, void *arg1, s32 arg2)` | `0x020dba28` | Ouvre la source d'une vidéo Bink dans la structure d'entrée arg0 : chemin, identifiant de fichier ou fichier déjà ouvert selon les drapeaux arg2. Renvoie 1 si réussi. | sûr |
| `s32 BinkFile_BackgroundControl(void *arg0, s32 arg1)` | `0x020dbb14` | Suspend (bit 1) ou reprend (bit 2) la lecture d'avance du fichier Bink ; le bit 0x80000000 demande une lecture immédiate. Renvoie l'état de suspension. | sûr |
| `u32 BinkFile_Idle(Func020dbb68Obj *o)` | `0x020dbb68` | Lit d'avance un bloc de 0x1000 octets de la vidéo dans le tampon circulaire s'il reste de la place. Renvoie le nombre d'octets lus. | sûr |
| `void BinkFile_Close(Func020dbd1cObj *s)` | `0x020dbd1c` | Ferme le fichier de la vidéo Bink, sauf s'il a été fourni déjà ouvert par l'appelant. | sûr |
| `void BinkFile_SetInfo(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4)` | `0x020dbd5c` | Donne au lecteur de fichier Bink son tampon (arg1), sa taille arrondie à 0x1000 (arg2), la taille du fichier (arg3) et le débit simulé (arg4). | sûr |
| `s32 BinkFile_GetBufferSize(void *arg0, s32 arg1)` | `0x020dbd9c` | Arrondit la taille de tampon demandée (arg1) au multiple de 0x1000 supérieur et la renvoie. | sûr |
| `u32 BinkFile_ReadFrame(Func020dbdb8Obj *o, s32 unused, u32 pos, u8 *dst, u32 size)` | `0x020dbdb8` | Lit une image compressée : arg2 = position, arg3 = destination, arg4 = taille ; sert d'abord le tampon d'avance puis lit la cartouche. Renvoie les octets lus. | sûr |
| `void BinkFile_SimulateSpeed(u8 *arg0, s32 arg1, u32 arg2)` | `0x020dc090` | Attend le temps voulu après une lecture de arg1 octets pour imiter un support plus lent, selon le débit en +0xBC. | sûr |
| `s32 BinkFile_ReadHeader(u8 *arg0, s32 arg1, s32 arg2, s32 arg3)` | `0x020dc120` | Lit une partie de l'en-tête de la vidéo : arg1 = position ou -1 pour continuer, arg2 = destination, arg3 = taille ; note une erreur si la lecture est incomplète. | sûr |
| `void RADSetMemory(void *a, void *b)` | `0x020dc1f0` | Donne à Bink les fonctions d'allocation (arg0) et de libération (arg1) du jeu, à appeler avant d'ouvrir une vidéo. | sûr, bibliothèque |
| `s32 Bink_SetTracksOnOff(Player *p, s32 arg1)` | `0x020dc1f4` | Active (arg1 non nul) ou coupe toutes les pistes sonores d'une vidéo Bink et remet la synchronisation à zéro. Renvoie 1 si une piste est active. | sûr |
| `s32 BinkPause(u8 *a0, s32 a1)` | `0x020dc314` | Met en pause (arg1 = 1) ou reprend (0) une vidéo Bink avec toutes ses pistes et corrige le temps écoulé. Renvoie l'état de pause (+0xDC). | sûr, bibliothèque |
| `s32 BinkWait(void *arg0)` | `0x020dc404` | Dit s'il faut encore attendre avant l'image suivante : renvoie 1 pour attendre, 0 quand il est temps de décoder ; en attente, lit le fichier d'avance. | sûr, bibliothèque |
| `void Bink_RecordFrameTime(u8 *arg0, s32 arg1)` | `0x020dc5bc` | Mesure la durée de l'image qui se termine et garde les deux images les plus lentes de la vidéo (+0x278 à +0x284). | sûr |
| `void BinkClose(void *arg0)` | `0x020dc614` | Ferme une vidéo Bink : met en pause, ferme les pistes sonores et le fichier, libère les tampons puis la structure. | sûr, bibliothèque |
| `void BinkNextFrame(C *c)` | `0x020dc6e8` | Passe à l'image suivante d'une vidéo Bink et lance sa lecture ; après la dernière, revient à la première et relance le son. | sûr, bibliothèque |
| `void Bink_RecordBlitTime(void *arg0, s32 arg1)` | `0x020dc82c` | Ajoute au total +0x29C le temps passé depuis le début de l'affichage de l'image (+0x264), puis remet ce début à zéro. | sûr |
| `s32 BinkShouldSkip(void *arg0)` | `0x020dc854` | Renvoie 1 si la vidéo a pris plus de deux images de retard et que l'affichage devrait être sauté, sinon 0 ; le jeu évite alors la copie. | sûr |
| `s32 BinkDoFrame(C *c)` | `0x020dc8d4` | Décode l'image courante d'une vidéo Bink : décompresse le son des pistes puis l'image, et tient les statistiques de temps. Renvoie 1 si l'image est ignorée. | sûr, bibliothèque |
| `s32 BinkCopyToBufferRect(Func020dcdbcObj *o, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5, u32 x, u32 y, u32 w, u32 h, u32 flags)` | `0x020dcdbc` | Copie un rectangle de l'image décodée vers un tampon : destination, pas en octets, hauteur, position x et y, rectangle source, drapeaux de format. Renvoie 1 si sautée. | sûr |
| `void BinkCopyToBuffer(s32 *pos, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6)` | `0x020dd15c` | Copie toute l'image décodée vers un tampon : arg1 = destination, arg2 = pas en octets, arg3 = hauteur, arg4 et arg5 = position, arg6 = format (9 = RGB555). | sûr, bibliothèque |
| `Bink *BinkOpen_FromFileId(const char *name, u32 flags)` | `0x020dd1a4` | Ouvre une vidéo Bink depuis un identifiant de fichier NitroFS (arg0) au lieu d'un chemin ; arg1 = drapeaux. Renvoie la structure Bink ou 0. | sûr |
| `Bink *BinkOpen(const char *name, u32 flags)` | `0x020dd1ac` | Ouvre une vidéo Bink (marques BIKf à BIKi) : lit l'en-tête, réserve plans et tampons, ouvre les pistes sonores et lit d'avance. Renvoie la structure ou 0 avec un message d'erreur. | sûr, bibliothèque |
| `void BinkGetFrameBuffersInfo(void *arg0, void *arg1)` | `0x020de184` | Remplit la description des plans Y, Cr, Cb et alpha d'une vidéo (tailles arrondies à 8, une ou deux images selon le type) avant leur allocation. | probable |
| `u32 Bink_GetHighest1SecRate(s32 n, u32 *arr, s32 step, s32 *outIdx, s32 *outFlag)` | `0x020de270` | Cherche la seconde la plus lourde de la vidéo dans la table des positions d'images (arg1). Renvoie sa taille, écrit l'image de départ et si toutes les images sont des clés. | sûr |
| `void Bink_ReadFrameData(u8 *arg0, s32 arg1)` | `0x020de31c` | Rend courante l'image arg1 et charge ses données compressées depuis la mémoire ou le fichier, puis met à jour le numéro d'image (+0xC). | sûr |
| `void Bink_StartSyncTimer(void *arg0)` | `0x020de414` | Démarre l'horloge de synchronisation de la vidéo (+0x268) et l'image de référence (+0x26C) si elle n'est pas encore lancée. | sûr |
| `void Bink_ServiceSound(Func020DE448Obj *arg0)` | `0x020de448` | Envoie à la sortie le son déjà décodé de chaque piste tant qu'il y a de la place, avec conversion en 8 bits si besoin. | sûr |
| `u32 BinkSound_PadBuffer(void *arg0)` | `0x020de6a4` | Ajoute du silence dans le tampon d'une piste pour atteindre l'avance voulue (+0x4C) au redémarrage du son. Renvoie la durée ajoutée en millisecondes. | sûr |
| `void BinkSound_ConvertTo8Bit(s8 *arg0, s16 *arg1, u32 arg2)` | `0x020de774` | Convertit des échantillons 16 bits signés (arg1) en 8 bits non signés (arg0) sur arg2 octets d'entrée. | sûr |
| `s32 BinkSetSoundSystem(s32 (*arg0)(M2C_UNK), M2C_UNK arg1)` | `0x020de798` | Choisit la sortie son des vidéos Bink : arg0 = fonction du système, arg1 = son paramètre. Refuse d'en changer si des pistes sont ouvertes. Renvoie 1 si réussi. | sûr, bibliothèque |
| `void BinkSetError(u8 *arg0)` | `0x020de834` | Copie le texte d'erreur arg0 dans le tampon gBinkError (0x02142f08), par exemple « Not a Bink file. ». | sûr, bibliothèque |
| `void Bink_AllocBlocks(Func020de85cObj *arg0, s32 arg1)` | `0x020de85c` | Alloue la structure et tous les blocs demandés d'avance en une fois, et ajoute leur taille au total de mémoire de la vidéo (+0x290). | sûr |
| `void BinkYuv_SelectConverter(void *arg0, void *arg1)` | `0x020de9ac` | Cherche dans la table gBinkYuvConverters (0x021387b8) le convertisseur de couleurs qui accepte le format demandé (arg0 = drapeaux, arg1 = alpha présent) ; aucun choix laisse la copie sans effet. | sûr |
| `void BinkYuv_BlitMasked(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4, u8 *msk, u32 mpitch, void *src, u32 x, u32 y, u32 w, u32 h, u32 flags)` | `0x020dea10` | Convertit et copie seulement les blocs de 16 pixels marqués comme changés dans le masque de l'image Bink. | sûr |
| `void BinkYuv_BlitAll(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4, void *src, u32 x, u32 y, u32 w, u32 h, u32 flags)` | `0x020def50` | Convertit et copie tous les pixels du rectangle demandé depuis les plans YUV de l'image Bink, sans regarder le masque des changements. | sûr |
| `Ctx BinkYuv_InitBlit(s32 a1, u32 a2, u32 a3, u32 a4, u32 a5, Src *src, u32 a7, s32 a8, u32 a9, u32 a10, u32 flags, void *buf)` | `0x020df1b0` | Prépare une copie d'image Bink : pointeurs des plans Y, Cr, Cb et alpha, pas de ligne, zoom, mode gris et inversion de couleurs selon les drapeaux. | sûr |
| `void BinkYuv_SetScaleMode(s32 arg0)` | `0x020df558` | Choisit les fonctions de copie selon l'agrandissement demandé (arg0) : largeur doublée, hauteur doublée ou les deux. | sûr |
| `void BinkYuv_ConvertTwice(Obj *o, u32 a, u32 b)` | `0x020df60c` | Convertit deux fois la même ligne source sur deux lignes de sortie pour doubler la hauteur de l'image. | sûr |
| `s32 BinkYuv_StoreRowTwice(void *arg0, s32 arg1, s32 arg2, s32 arg3)` | `0x020df6c8` | Écrit deux fois la ligne convertie, sur deux lignes de sortie, avec la fonction de copie gardée en +0x7C ; utilisée pour la hauteur doublée. | sûr |
| `s32 BinkYuv_StoreWideRowTwice(void *arg0, s32 arg1, s32 arg2, s32 arg3)` | `0x020df718` | Écrit deux fois la ligne convertie en doublant sa largeur (fonction en +0x74), pour un zoom de deux dans les deux sens. | sûr |
| `void BinkYuv_SetPixelFormat(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6, s32 a7)` | `0x020df768` | Règle le format des pixels de sortie (décalages et nombre de bits) puis prépare les valeurs de tramage de chaque composante. | sûr |
| `s32 BinkYuv_StorePixelFormat(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7)` | `0x020df830` | Garde les huit paramètres du format de pixel et calcule le masque alpha. Renvoie 1 s'ils ont changé, 0 s'ils sont identiques. | sûr |
| `void BinkAudio_Close(u8 *arg0)` | `0x020df908` | Libère le décodeur audio Bink d'une piste (arg0), alloué en un seul bloc. | sûr |
| `void BinkAudio_DecodeBlock(u8 *arg0, s32 *arg1, s32 *arg2, s32 arg3, s32 *arg4)` | `0x020df90c` | Décode un bloc audio Bink et fond son début avec la fin du bloc précédent ; rend l'adresse et la taille du son, et l'adresse des données suivantes. | sûr |
| `Dec *BinkAudio_Open(u32 rate, u32 ch, u32 flags)` | `0x020dfa1c` | Crée un décodeur audio Bink : arg0 = fréquence, arg1 = voies, arg2 = 1 pour la version DCT ; choisit des blocs de 512, 1024 ou 2048 et calcule les bandes. | sûr |
| `u32 BinkAudio_DecodeTransform(s32 n, s32 a1, u32 count, u32 flags, s32 a4, s32 a5, s32 a6, u32 *src, u32 m, u32 *bounds)` | `0x020dfc24` | Décompresse les coefficients d'un bloc audio, les déquantifie puis applique la DCT ou la FFT inverse et sort du PCM 16 bits. Renvoie les octets lus. | sûr |
| `void BinkAudio_ReadCoefs(u8 *obj, u32 n, BitStream *bs, s32 *tbl, u32 *bounds)` | `0x020dff58` | Lit les coefficients d'un bloc audio dans le flux de bits, par groupes de même taille, et les multiplie par le quantificateur de leur bande. | sûr |
| `void BinkAudio_InterleaveToS16(s32 *dst, s32 *src, s32 gain, s32 n)` | `0x020e01ec` | Convertit deux voies en virgule fixe en PCM 16 bits stéréo entrelacé avec gain et limitation : arg0 = sortie, arg1 = source, arg3 = nombre par voie. | sûr |
| `void BinkAudio_ConvertToS16(s16 *dst, s32 *src, s32 gain, u32 n)` | `0x020e0268` | Convertit une voie en virgule fixe en PCM 16 bits avec gain et limitation : arg0 = sortie, arg1 = source, arg2 = gain, arg3 = nombre. | sûr |
| `s32 BinkAudio_UnpackFloat(s32 arg0)` | `0x020e0380` | Convertit une valeur de 29 bits du flux audio (5 bits d'exposant, 23 de mantisse, 1 de signe) en nombre à virgule flottante. | sûr |
| `u32 BinkVideo_DecodeFrame(Dec *d, s32 p1, s32 p2, u8 *p, s32 a5, s32 a6, u32 flags, u32 flags2)` | `0x020e03c8` | Décode tous les plans d'une image Bink : alpha si présent, luminance, puis les deux chrominances sauf en mode gris. Renvoie le nombre de blocs inchangés. | sûr |
| `BinkVideo_DecodePlane` | `0x020e05dc` | Décode un plan de l'image par blocs de 8x8 : copie, mouvement, remplissage, motif, suites, résidu ou DCT, y compris les blocs agrandis en 16x16. | sûr |
| `void BinkVideo_GetBundleSizes(void *arg0, u32 arg1)` | `0x020e22c0` | Calcule la taille des neuf tampons de lecture du décodeur (types, sous-types, couleurs, motifs, mouvements, DC, suites) selon la largeur arg1. | sûr |
| `s32 BinkVideo_GetBundleSize(s32 arg0, u32 arg1, u32 arg2, s32 arg3)` | `0x020e23ac` | Calcule la taille en octets d'un tampon de lecture du décodeur selon la largeur, le nombre de bits par valeur et le nombre de valeurs par bloc. | sûr |
| `void BinkVideo_ReadDcs(Dec *d, BitStream *bs)` | `0x020e23e4` | Lit une série de coefficients DC des blocs DCT : première valeur complète, puis des écarts par groupes de huit, signés ou non. | sûr |
| `void BinkVideo_ReadMotionValues(Dec *d, BitStream *bs)` | `0x020e2690` | Lit une série de déplacements signés (x ou y) des blocs de mouvement, avec un arbre de Huffman ou une valeur répétée. | sûr |
| `void BinkVideo_ReadPatterns(Dec *d, BitStream *bs)` | `0x020e2898` | Lit une série de lignes de motif de 8 bits, chacune formée de deux quartets codés en Huffman. | sûr |
| `void BinkVideo_ReadRuns(Dec *d, BitStream *bs)` | `0x020e2a48` | Lit une série de longueurs de suites pour les blocs à répétition, codées en Huffman ou données par une valeur répétée. | sûr |
| `void BinkVideo_ReadColors(Dec *d, BitStream *bs, Ctx *ctx)` | `0x020e2bf8` | Lit une série de couleurs de 8 bits : quartet haut selon le contexte précédent parmi 16 arbres, puis quartet bas ; format récent de Bink. | sûr |
| `void BinkVideo_ReadColorsOld(Dec *d, BitStream *bs, Ctx *ctx)` | `0x020e2e5c` | Lit une série de couleurs comme la version récente, mais convertit chaque valeur signée en ajoutant 0x80 ; sert aux anciens fichiers Bink (drapeau 0x8000). | sûr |
| `void BinkVideo_ReadBlockTypes(Dec *d, BitStream *bs)` | `0x020e30dc` | Lit une série de types de blocs codés en Huffman ; les codes 12 à 15 répètent le type précédent plusieurs fois. | sûr |
| `void BinkVideo_ReadColorTrees(s32 arg0, M2C_UNK arg1, void *arg2)` | `0x020e3328` | Lit les 16 arbres de Huffman du quartet haut des couleurs, puis celui du quartet bas, et remet le contexte à zéro. | sûr |
| `void BinkVideo_ReadBundleTree(PermDec *d, BitStream *bs)` | `0x020e3394` | Lit dans le flux l'arbre de Huffman d'un tampon de lecture (arg0) du décodeur vidéo. | sûr |
| `void BinkVideo_ReadTree(BitStream *bs, u32 *base, u32 *size, u8 *perm)` | `0x020e33ac` | Lit un arbre de Huffman : numéro d'une des 16 tables fixes puis ordre des 16 symboles, donné en liste ou par fusions successives. | sûr |
| `s32 BinkVideo_MergeSymbols(u32 mask, u8 *dst, u8 *srcA, u8 *srcB, s32 n)` | `0x020e3a64` | Fusionne deux listes de symboles (arg2, arg3) de arg4 éléments selon les bits de arg0 vers arg1. Renvoie le nombre de bits utilisés. | sûr |
| `void BinkVideo_InitBundle(s32 arg0, void *arg1, s32 arg2, u32 arg3, s32 arg4, s32 arg5, s32 arg6)` | `0x020e3aec` | Prépare un tampon de lecture du décodeur : adresse, nombre de bits du compteur selon la largeur, bits par valeur et valeur de décalage du signe. | sûr |
| `s32 BinkYuv_Init5551Alpha(u32 flags, s32 en)` | `0x020e3d7c` | Choisit la conversion vers des pixels 15 bits de la DS avec bit alpha (format 8) si la vidéo contient un plan alpha. Renvoie 1 si le format convient. | sûr |
| `void BinkYuv_ConvertRow5551Alpha(void)` | `0x020e3e38` | Convertit une ligne YUV et son plan alpha en pixels 15 bits de la DS, deux par deux avec tramage ; alpha à partir de 0x80 met le bit 15. | sûr |
| `s32 BinkYuv_Init555(s32 arg0)` | `0x020e40b0` | Choisit la conversion vers des pixels 15 bits de la DS sans alpha (formats 8 et 9). Renvoie 1 si le format convient, sinon 0. | sûr |
| `void BinkYuv_StoreRowDouble16(void)` | `0x020e4164` | Copie une ligne de pixels 16 bits (arg2 à arg3) vers arg1 en écrivant chaque pixel deux fois. Renvoie la fin de la sortie. | sûr |
| `u8 *BinkYuv_StoreRow16(s32 arg0, u8 *arg1, s32 arg2, s32 arg3)` | `0x020e41f8` | Copie une ligne de pixels 16 bits déjà convertie (arg2 à arg3) vers arg1. Renvoie la fin de la sortie. | sûr |
| `void BinkYuv_ConvertRow555(void)` | `0x020e4224` | Convertit une ligne YUV en pixels 15 bits de la DS, deux par deux, avec tramage ; le bit alpha reste à 0. | sûr |
| `s32 BinkYuv_Init332(s32 arg0)` | `0x020e4468` | Choisit la conversion vers des pixels 8 bits (3 bits rouge, 3 vert, 2 bleu, format 0). Renvoie 1 si le format convient, sinon 0. | sûr |
| `void BinkYuv_StoreRowDouble8(void)` | `0x020e4508` | Copie une ligne de pixels 8 bits (arg2 à arg3) vers arg1 en écrivant chaque pixel deux fois. Renvoie la fin de la sortie. | sûr |
| `u8 *BinkYuv_StoreRow8(s32 arg0, u8 *arg1, s32 arg2, s32 arg3)` | `0x020e45ec` | Copie une ligne de pixels 8 bits déjà convertie (arg2 à arg3) vers arg1. Renvoie la fin de la sortie. | sûr |
| `void BinkYuv_ConvertRow332(void)` | `0x020e4618` | Convertit une ligne YUV en pixels 8 bits au format 3-3-2, deux par deux, avec tramage. | sûr |
| `void BinkVideo_IdctAdd(u8 *out, s32 stride, s16 *in, s32 qi, u8 *pred, u32 pstride)` | `0x020ea66c` | DCT inverse 8x8 avec quantification (arg3 = niveau), ajoutée au bloc de référence arg4 : bloc de mouvement avec correction. | sûr |
| `void BinkVideo_IdctPutScaled(u8 *dst, s32 pitch, s16 *in, s32 q)` | `0x020eaa1c` | DCT inverse d'un bloc intra agrandi en 16x16, avec la table de quantification choisie par arg3 dans gBinkQuantTables (0x02128e60). | sûr |
| `void BinkVideo_IdctPut(u8 *dst, s32 pitch, s16 *in, s32 q)` | `0x020eaa2c` | DCT inverse d'un bloc intra 8x8, avec la table de quantification choisie par arg3 dans gBinkQuantTables (0x02128e60). | sûr |
| `void BinkVideo_IdctPutScaledCore(u8 *out, s32 stride, s16 *in, s32 *q)` | `0x020eaa3c` | Calcule la DCT inverse d'un bloc 8x8 déquantifié et l'écrit en 16x16 en doublant chaque pixel ; arg3 = table de quantification. | sûr |
| `void BinkVideo_IdctPutCore(u8 *out, s32 stride, s16 *in, s32 *q)` | `0x020eadd8` | Calcule la DCT inverse d'un bloc 8x8 déquantifié et l'écrit dans l'image ; arg1 = pas de ligne, arg3 = table de quantification. | sûr |
| `void BinkVideo_AddResidue(u8 *dst, s32 stride, BitStream *bs, s32 count, u8 *ref, s32 refStride)` | `0x020eb118` | Lit un bloc de résidu puis l'ajoute au bloc 8x8 de référence (arg4) et l'écrit dans l'image ; arg3 = nombre de corrections permis. | sûr |
| `void BinkVideo_ReadResidue(s8 *coef, BitStream *bs, s32 count)` | `0x020eb694` | Lit les corrections d'un bloc 8x8 plan de bits par plan de bits, jusqu'à arg2 corrections ; résultat signé dans arg0. | sûr |
| `void BinkVideo_ReadDctCoefs(u16 *dst, BitStream *bs)` | `0x020ebb68` | Lit les 63 coefficients AC d'un bloc DCT plan de bits par plan de bits et les range dans l'ordre des lignes ; le coefficient DC est lu ailleurs. | sûr |
