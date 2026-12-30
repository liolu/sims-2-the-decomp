# Heure et météo

*Les Sims 2 (DS), version Europe `ASJP`. [Retour à l’index](README.md)*

Le jeu suit l'horloge de la console : date à State+0x47F0, heure à +0x4800, secondes à +0x480C. Au chargement, `State_CatchUpClock` (`0x02064058`) rattrape le temps passé (saleté, factures, clients). La pluie dépend de la date et de l'heure (`State_IsRainForecast` (`0x0206453c`)).

### Pour un mod

- **Pluie** : faites répondre `State_IsRaining` (`0x020644b8`) comme vous voulez.
- **Ambiance** (brouillard, ciel) : `Weather_Set` (`0x0208ab54`), de 0 à 11.
- **Moment de la journée** : `Time_GetDayPeriod` (`0x0204d1a0`) rend 0 matin, 1 jour, 2 soir, 3 nuit.
- Ne reculez pas l'horloge : le jeu le remarque, et lance une invasion d'aliens.

```lua
-- il pleut tout le temps (0 = jamais)
nds.hook(0x020644b8, function() return 1, 0 end)
```

## Toutes les fonctions

30 fonctions. *Fiabilité* : voir la [légende](README.md#légende).

### main

Module principal, toujours chargé, 30 fonctions.

| Fonction | Adresse | Rôle | Fiabilité |
| --- | --- | --- | --- |
| `M2C_UNK **CWeatherController_Dtor(M2C_UNK **arg0)` | `0x02028ac0` | Destructeur du contrôleur qui change le temps ou le ciel (type 0x34) : détruit ses paramètres (+0x18) puis la partie de base. | sûr, original |
| `u8 **CWeatherController_DeletingDtor(u8 **arg0)` | `0x02028af0` | Destructeur avec suppression du contrôleur qui change le temps ou le ciel (type 0x34) : détruit ses paramètres, puis libère la mémoire. | sûr, original |
| `s32 CWeatherController_GetParams(s32 arg0)` | `0x02028b28` | Renvoie l’adresse des paramètres (+0x18) du contrôleur qui change le temps ou le ciel (type 0x34). | sûr, original |
| `void CWeatherController_Update(u8 *arg0)` | `0x02028b30` | Lance la transition du ciel vers le type +0x2C (State +0x4648), puis se termine aussitôt ou, si +0x30, quand elle atteint 1.0. | sûr, original |
| `void CWeatherController_SetParams(u8 *arg0, u8 *arg1)` | `0x02028bb8` | Règle le contrôleur qui change le temps ou le ciel (type 0x34) : copie la vitesse de transition (+0x10), le type visé (+0x14) et l’attente de la fin (+0x18). | sûr, original |
| `void *CWeatherController_Ctor(u8 *arg0, u8 *arg1)` | `0x02028bf8` | Constructeur du contrôleur qui change le temps ou le ciel (type 0x34) : vitesse 1.0, type 0, sans attente. | sûr, original |
| `void *CWeatherControllerParams_Ctor(void *arg0)` | `0x02028c84` | Constructeur des paramètres de CWeatherController : vitesse de transition 1.0 (+0x10), type 0 (+0x14) et pas d’attente de la fin (+0x18). | sûr |
| `void Script_OpSetRainOverride(s32 arg0, u8 *arg1)` | `0x02040740` | Commande de script 0x43 : force la pluie en écrivant p0 en State+0x4650 (0 = calcul normal, 2 = pluie, autre = sec) et rafraîchit l'éclairage de la salle. | probable |
| `s8 *Time_FormatText(void *arg0, u8 hour, u8 min, u8 sec, u8 *out, s32 id)` | `0x0204ce0c` | Écrit dans arg4 le texte arg5 en remplaçant @h, @m, @s et @a par l'heure ; format 12 h si @a est présent. | sûr |
| `void Time_FormatClock(void *arg0, s32 arg1, s32 arg2)` | `0x0204d168` | Écrit dans arg1 l'heure de l'horloge arg0 (heure en +0x10) selon le modèle de texte arg2. | sûr |
| `s32 Time_GetDayPeriod(void *arg0)` | `0x0204d1a0` | Renvoie le moment de la journée : 0 matin (6 à 9 h), 1 jour (10 à 16 h), 2 soir (17 à 19 h), 3 nuit. | sûr |
| `void Time_ReadRtcAsync(s32 arg0, M2C_UNK arg1)` | `0x0204d1d8` | Lance la lecture asynchrone de la date (arg0) et de l'heure (arg0+0x10) de la console ; arg1 = rappel de fin. | sûr |
| `void Time_ReadRtc(s32 arg0, s32 arg1)` | `0x0204d1f0` | Lit l'horloge de la console dans arg0 : bit 1 de arg1 pour l'heure, bit 2 pour la date. | sûr |
| `void Time_ReadDateTime(s32 arg0)` | `0x0204d254` | Lit à la fois la date et l'heure de la console dans la structure arg0. | sûr |
| `s32 Time_DateTimeCtor(s32 arg0)` | `0x0204d268` | Constructeur de la structure date et heure : met ses champs à zéro. | sûr |
| `void Timestamp_Assign(s32 *arg0, s32 *arg1)` | `0x02061dec` | Copie une date en secondes (s32) de arg1 vers arg0 ; opérateur d'affectation généré par le compilateur. | sûr |
| `void State_CatchUpClock(u8 *o)` | `0x02064058` | Relit l'horloge de la console dans State+0x47F0 et +0x480C (secondes), puis rattrape le temps passé depuis +0x4810 pour les PNJ, la saleté et les chantiers. | sûr |
| `void State_MarkPauseTime(u8 *arg0)` | `0x02064180` | Au début d'une pause, copie l'heure du jeu (+0x480C) dans +0x4810 si cette date est vide, pour rattraper ensuite le temps écoulé. | sûr |
| `void State_OnClockRead(void)` | `0x0206430c` | Fonction appelée quand l'horloge de la console a été lue : convertit la date State+0x47F0 et l'heure +0x4800 en secondes dans +0x480C. | sûr |
| `void State_RequestClock(s32 arg0)` | `0x020643dc` | Lance la lecture sans attente de l'horloge de la console vers State+0x47F0 ; la conversion en secondes se fait à la fin de la lecture. | sûr |
| `s32 State_IsRaining(u8 *arg0)` | `0x020644b8` | Renvoie 1 s'il pleut : d'abord le réglage forcé +0x4651, puis +0x4650 (2 = pluie, autre = pas de pluie), sinon la météo calculée d'après l'heure du jeu. | sûr |
| `s32 State_IsRainForecast(s32 dummy, V3 v)` | `0x0206453c` | Renvoie 1 si la météo est à la pluie à la date arg1 : tirage fixé par la date, trois périodes par jour, 0x26 chances sur 256. Sert aussi à la prédiction du voyant (0x937, 0x938). | sûr |
| `void Weather_SampleTrack(void *self, Track *e, Fx32 t, Fx32 *x, Fx32 *alpha, Fx32 *r, Fx32 *g, Fx32 *b, u16 *fog)` | `0x02089dfc` | Calcule brouillard, couleur, transparence et décalage de l'ambiance arg1 pour l'angle de caméra arg2, entre deux clés de 12 octets ; 0x8000 = valeur absente. | sûr |
| `void Weather_Update(Env *o)` | `0x0208a13c` | Mise à jour de l'ambiance extérieure (State+0x4648) : transition entre deux ambiances, brouillard 3D, image de fond animée du plan 3 et effet de chaleur. | sûr |
| `void Weather_Set(Env *o, u8 idx, Fx32 s)` | `0x0208ab54` | Demande l'ambiance arg1 (0 à 11, table gWeatherTable (0x02133494) de 16 octets) avec la vitesse de transition arg2 ; une valeur spéciale (data_0213e584) l'applique tout de suite. | sûr |
| `void Weather_SetOverride(u8 *arg0, u8 arg1, Fx v)` | `0x0208af5c` | Mémorise l'ambiance imposée arg1 (+9) et sa vitesse de transition arg2 (+0xC), par exemple par un script ou un duel social. | probable |
| `void Weather_Ctor(void *arg0)` | `0x0208af74` | Constructeur de l'ambiance extérieure : ambiance 1, transition terminée, aucune image de fond (0xFFFF). | sûr |
| `char *Time_FormatDate(s32 *t, char *out, const char *fmt)` | `0x020d9320` | Écrit une date en texte : arg0 = secondes, arg1 = sortie (aussi renvoyée), arg2 = format proche de PHP avec les codes d, D, m, M, Y, h, H, i, s précédés de %. | sûr |
| `void Time_GetClock(Hms *arg0, s32 *arg1)` | `0x020d9868` | Convertit un temps en secondes (arg1) en heure, minute et seconde, écrites en trois mots dans arg0. | sûr |
| `Dt Time_GetDate(s32 *arg1)` | `0x020d9920` | Convertit un temps en secondes en quatre mots : année depuis 2000, mois de 1 à 12, jour, jour de la semaine (0 = dimanche), avec les années bissextiles. | sûr |
