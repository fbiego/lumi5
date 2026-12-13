/**
 * @file lumia_gen.c
 */

/*********************
 *      INCLUDES
 *********************/

#include "lumia.h"

#if defined(LV_USE_XML) && LV_USE_XML
#include "widgets/wd_keyboard/wd_keyboard_private_gen.h"
#endif /* LV_USE_XML */

/*********************
 *      DEFINES
 *********************/

/**********************
 *      TYPEDEFS
 **********************/

/**********************
 *  STATIC PROTOTYPES
 **********************/

static void check_font(lv_font_t ** font, const char * name);

/**********************
 *  STATIC VARIABLES
 **********************/

static uint32_t lumia_target = LUMIA_COMPILE_TARGET;

/*----------------
 * Translations
 *----------------*/

#ifndef LV_EDITOR_PREVIEW
    static const char * translation_languages[] = {"en", "de", "pt", "hu", "fr", "es", NULL};
    static const char * translation_tags[] = {"about", "accent_color", "accounts", "accounts_summary", "add_stream_link", "airplane_mode", "alarm_choices", "alarm_weekdays", "alarm_weekend", "alarms", "albums", "amber", "antenna", "antenna_info", "antenna_specs", "app_choices", "app_details", "app_management", "apps", "apps_summary", "audio_codec_specs", "auto_rotate", "automatic_time", "available_networks", "average", "battery", "boards", "brightness", "brown", "browse_boards", "browse_manufacturers", "browse_packages", "browse_projects", "browse_utilities", "bubble_level", "build_version", "built_in_apps", "calculator", "calendar", "calibrate", "call", "camera", "camera_roll", "camera_specs", "cancel", "check_automatically", "check_updates", "choose_city", "clear_history", "clock", "cobalt", "connectivity", "connectivity_summary", "contacts", "countdown", "crimson", "current_date_time", "cyan", "dark_mode", "device", "device_clock", "device_lock", "device_profile", "devices", "devices_summary", "display_specs", "double_tap_wake", "eject", "eject_card", "elapsed_time", "emerald", "enable", "enable_screen_lock", "esp32_c6_specs", "esp32_p4_specs", "espnow_wifi_info", "espverse_board_count", "espverse_flash_count", "espverse_stats", "example_alarms", "expansion", "expansion_info", "external_antenna", "external_storage", "featured", "files", "firmware_version", "first_item", "flash_psram_specs", "flashes", "focus", "folder", "green", "hide_navigation_swipe", "history", "home_screen", "home_tiles_opacity", "import_microsd", "imported", "imu_specs", "indigo", "inspect_rs485", "internet_radio", "items", "keep_screen_charging", "keyboard_sounds", "landscape", "language", "language_choices", "lap", "laps", "length_mass_temperature", "level", "level_example", "library", "lime", "loading", "loading_totals", "locations", "lock_screen", "magenta", "manufacturers", "mauve", "measurement", "messages", "meter_response", "microphone_input", "microphone_specs", "mount_card", "music", "music_categories", "nav_theme_color", "navigation_bar", "new_alarm", "new_contact", "new_event", "new_folder", "new_timer", "next", "next_three_days", "no_calculations", "no_laps", "no_photos", "no_recordings", "no_results", "no_track", "none", "not_synced", "notification", "notifications", "notifications_summary", "olive", "opacity", "orange", "orientation", "ota_updates", "pause", "peak", "permissions", "personalization", "personalization_summary", "phone", "photos", "pictures", "pink", "pitch", "play", "popup_banner", "preview_build_version", "preview_firmware_version", "preview_lumia_version", "preview_lvgl_version", "preview_radio_version", "preview_recovery_version", "preview_unavailable", "previous", "projects", "quick_timers", "radio_build_checking", "radio_build_number", "radio_build_unavailable", "radio_build_unversioned", "reboot_recovery", "record", "record_audio", "record_formats", "record_locations", "recorder", "recordings", "recovery_build_number", "recovery_build_unknown", "red", "refresh", "refresh_weather", "removable_storage", "reset", "reset_peak", "restart", "results_load_failed", "roll", "rs485_baud", "rs485_specs", "rtc_specs", "sample_catalog", "sample_folder", "sample_mobile", "sample_work", "save", "save_alarm", "save_contact", "save_name", "saved_alarms", "saved_stations", "scan_microsd", "scan_networks", "schedule", "screen_lock_sounds", "screen_timeout", "search", "second_item", "select_item", "send", "serial_monitor", "set_manually", "set_zero", "settings", "show_system_apps", "shutdown", "sign_in", "software", "sound_level", "sound_meter", "sounds", "speaker_specs", "split", "standard", "start", "steel", "stop", "stopwatch", "store", "sync_now", "system", "system_information", "system_recovery", "system_recovery_info", "system_summary", "system_volume", "taupe", "tea", "teal", "test", "theme", "three_minutes", "tilt", "time_language", "time_language_summary", "time_offset", "time_save_failed", "time_set_manually", "time_sync_failed", "time_sync_off", "time_sync_start_failed", "time_sync_wifi", "time_synced", "time_syncing", "time_zone", "timeout_choices", "timer_choices", "timers", "total", "totals_load_failed", "twenty_five_minutes", "unit_converter", "update_now", "updates", "updates_summary", "usb_drive", "usb_host_power", "usb_info", "use_24_hours", "violet", "volume", "waiting_microphone", "waiting_sensor", "weather", "weather_choose_help", "weather_city_name", "weather_clear", "weather_connect", "weather_credits", "weather_day_range", "weather_drizzle", "weather_enter_city", "weather_fog", "weather_freezing_drizzle", "weather_freezing_rain", "weather_hail", "weather_load_failed", "weather_local_time", "weather_location", "weather_long_query", "weather_mostly_clear", "weather_no_cities", "weather_offline", "weather_open_failed", "weather_overcast", "weather_partly_cloudy", "weather_pending", "weather_rain", "weather_rain_showers", "weather_refresh_failed", "weather_refresh_start_failed", "weather_save_failed", "weather_search_failed", "weather_search_start_failed", "weather_search_wifi", "weather_searching", "weather_select_match", "weather_short_query", "weather_snow", "weather_snow_showers", "weather_thunderstorms", "weather_today_range", "weather_unavailable", "weather_updating", "weather_wait_request", "wifi_info", "workbench_tools", "yellow", NULL};
    static const char * translation_texts[] = {
        "About", "Info", "Acerca de", "Névjegy", "À propos", "Acerca de", /* about */
        "Accent Color", "Akzentfarbe", "Cor de destaque", "Kiemelőszín", "Couleur d’accentuation", "Color de énfasis", /* accent_color */
        "Accounts", "Konten", "Contas", "Fiókok", "Comptes", "Cuentas", /* accounts */
        "Device profile, sign-in", "Geräteprofil, Anmeldung", "Perfil do dispositivo, início de sessão", "Eszközprofil, bejelentkezés", "Profil de l’appareil, connexion", "Perfil del dispositivo, inicio de sesión", /* accounts_summary */
        "Add stream link", "Stream-Link hinzufügen", "Adicionar ligação de rádio", "Adás hivatkozásának hozzáadása", "Ajouter un lien de diffusion", "Añadir enlace de emisión", /* add_stream_link */
        "Airplane", "Flugmodus", "Modo de avião", "Repülőgép mód", "Mode avion", "Modo avión", /* airplane_mode */
        "Once\nWeekdays\nWeekends\nDaily", "Einmal\nWerktags\nAm Wochenende\nTäglich", "Uma vez\nDias úteis\nFim de semana\nDiariamente", "Egyszer\nHétköznap\nHétvégén\nNaponta", "Une fois\nJours ouvrés\nWeek-end\nTous les jours", "Una vez\nDías laborables\nFines de semana\nA diario", /* alarm_choices */
        "Morning  /  Weekdays", "Morgens  /  Werktage", "Manhã  /  Dias úteis", "Reggel  /  Hétköznapok", "Matin  /  Jours ouvrés", "Mañana  /  Días laborables", /* alarm_weekdays */
        "Weekend  /  Saturday and Sunday", "Wochenende  /  Samstag und Sonntag", "Fim de semana  /  Sábado e domingo", "Hétvége  /  Szombat és vasárnap", "Week-end  /  Samedi et dimanche", "Fin de semana  /  Sábado y domingo", /* alarm_weekend */
        "Alarms", "Wecker", "Alarmes", "Ébresztők", "Alarmes", "Alarmas", /* alarms */
        "Albums", "Alben", "Álbuns", "Albumok", "Albums", "Álbumes", /* albums */
        "Amber", "Bernstein", "Âmbar", "Borostyán", "Ambre", "Ámbar", /* amber */
        "Antenna", "Antenne", "Antena", "Antenna", "Antenne", "Antena", /* antenna */
        "The Tab5 supports its internal antenna or an external MMCX antenna.", "Das Tab5 unterstützt die interne oder eine externe MMCX-Antenne.", "O Tab5 suporta a antena interna ou uma antena MMCX externa.", "A Tab5 belső vagy külső MMCX-antennát használhat.", "Le Tab5 accepte son antenne interne ou une antenne MMCX externe.", "La Tab5 admite su antena interna o una antena MMCX externa.", /* antenna_info */
        "Built-in 3D antenna & MMCX external antenna port", "Integrierte 3D-Antenne und externer MMCX-Anschluss", "Antena 3D integrada e porta MMCX para antena externa", "Beépített 3D antenna és külső MMCX antennacsatlakozó", "Antenne 3D intégrée et connecteur MMCX externe", "Antena 3D integrada y puerto MMCX para antena externa", /* antenna_specs */
        "Settings\nCamera\nFiles\nRecorder", "Einstellungen\nKamera\nDateien\nDiktiergerät", "Definições\nCâmara\nFicheiros\nGravador", "Beállítások\nKamera\nFájlok\nHangrögzítő", "Paramètres\nAppareil photo\nFichiers\nEnregistreur", "Configuración\nCámara\nArchivos\nGrabadora", /* app_choices */
        "App details", "App-Details", "Detalhes da aplicação", "Alkalmazás adatai", "Détails de l’application", "Detalles de la aplicación", /* app_details */
        "App management", "App-Verwaltung", "Gestão de aplicações", "Alkalmazáskezelés", "Gestion des applications", "Gestión de aplicaciones", /* app_management */
        "Apps", "Apps", "Aplicações", "Alkalmazások", "Applications", "Aplicaciones", /* apps */
        "Built-in apps, app management", "Vorinstallierte Apps und Verwaltung", "Aplicações integradas e gestão", "Beépített alkalmazások és kezelés", "Applications intégrées et gestion", "Aplicaciones integradas y gestión", /* apps_summary */
        "ES8388 audio codec", "ES8388-Audiocodec", "Codec de áudio ES8388", "ES8388 audiokodek", "Codec audio ES8388", "Códec de audio ES8388", /* audio_codec_specs */
        "Auto Rotate", "Automatisch drehen", "Rotação automática", "Automatikus forgatás", "Rotation automatique", "Rotación automática", /* auto_rotate */
        "Set time automatically", "Uhrzeit automatisch einstellen", "Definir a hora automaticamente", "Idő automatikus beállítása", "Régler l’heure automatiquement", "Ajustar la hora automáticamente", /* automatic_time */
        "Available networks", "Verfügbare Netzwerke", "Redes disponíveis", "Elérhető hálózatok", "Réseaux disponibles", "Redes disponibles", /* available_networks */
        "Average", "Durchschnitt", "Média", "Átlag", "Moyenne", "Promedio", /* average */
        "Battery", "Akku", "Bateria", "Akkumulátor", "Batterie", "Batería", /* battery */
        "Boards", "Boards", "Placas", "Fejlesztőpanelek", "Cartes", "Placas", /* boards */
        "Brightness", "Helligkeit", "Brilho", "Fényerő", "Luminosité", "Brillo", /* brightness */
        "Brown", "Braun", "Castanho", "Barna", "Marron", "Marrón", /* brown */
        "Browse Boards", "Boards ansehen", "Ver placas", "Panelek böngészése", "Voir les cartes", "Ver placas", /* browse_boards */
        "Browse Manufacturers", "Hersteller ansehen", "Ver fabricantes", "Gyártók böngészése", "Voir les fabricants", "Ver fabricantes", /* browse_manufacturers */
        "Browse packages on microSD", "Pakete auf microSD ansehen", "Ver pacotes no microSD", "Csomagok böngészése a microSD-n", "Consulter les paquets sur microSD", "Ver paquetes en microSD", /* browse_packages */
        "Browse Projects", "Projekte ansehen", "Ver projetos", "Projektek böngészése", "Voir les projets", "Ver proyectos", /* browse_projects */
        "Browse lightweight utilities for your tablet.", "Kompakte Tools für dein Tablet entdecken.", "Descobre utilitários leves para o tablet.", "Könnyű segédprogramok a táblagéphez.", "Découvrez des utilitaires légers pour votre tablette.", "Explora utilidades ligeras para tu tableta.", /* browse_utilities */
        "Bubble level", "Libelle", "Nível de bolha", "Buborékos vízmérték", "Niveau à bulle", "Nivel de burbuja", /* bubble_level */
        "Build version: %u", "Build-Version: %u", "Compilação: %u", "Buildszám: %u", "Numéro de build : %u", "Compilación: %u", /* build_version */
        "Built-in apps", "Vorinstallierte Apps", "Aplicações integradas", "Beépített alkalmazások", "Applications intégrées", "Aplicaciones integradas", /* built_in_apps */
        "Calculator", "Rechner", "Calculadora", "Számológép", "Calculatrice", "Calculadora", /* calculator */
        "Calendar", "Kalender", "Calendário", "Naptár", "Calendrier", "Calendario", /* calendar */
        "Calibrate", "Kalibrieren", "Calibrar", "Kalibrálás", "Étalonner", "Calibrar", /* calibrate */
        "Call", "Anrufen", "Ligar", "Hívás", "Appeler", "Llamar", /* call */
        "Camera", "Kamera", "Câmara", "Kamera", "Appareil photo", "Cámara", /* camera */
        "Camera roll", "Aufnahmen", "Rolo da câmara", "Kameraképek", "Pellicule", "Carrete", /* camera_roll */
        "SC2356 2MP camera", "SC2356-Kamera mit 2 MP", "Câmara SC2356 de 2 MP", "SC2356 kamera, 2 MP", "Caméra SC2356 de 2 Mpx", "Cámara SC2356 de 2 MP", /* camera_specs */
        "Cancel", "Abbrechen", "Cancelar", "Mégse", "Annuler", "Cancelar", /* cancel */
        "Check automatically", "Automatisch prüfen", "Procurar automaticamente", "Automatikus keresés", "Vérifier automatiquement", "Buscar automáticamente", /* check_automatically */
        "Check for updates", "Nach Updates suchen", "Procurar atualizações", "Frissítések keresése", "Rechercher des mises à jour", "Buscar actualizaciones", /* check_updates */
        "Choose city", "Stadt wählen", "Escolher cidade", "Város kiválasztása", "Choisir une ville", "Elegir ciudad", /* choose_city */
        "Clear history", "Verlauf löschen", "Limpar histórico", "Előzmények törlése", "Effacer l’historique", "Borrar historial", /* clear_history */
        "Clock", "Uhr", "Relógio", "Óra", "Horloge", "Reloj", /* clock */
        "Cobalt", "Kobalt", "Cobalto", "Kobalt", "Cobalt", "Cobalto", /* cobalt */
        "Connectivity", "Verbindungen", "Conectividade", "Kapcsolatok", "Connectivité", "Conectividad", /* connectivity */
        "Wi-Fi, antenna", "Wi-Fi, Antenne", "Wi-Fi, antena", "Wi-Fi, antenna", "Wi-Fi, antenne", "Wi-Fi, antena", /* connectivity_summary */
        "Contacts", "Kontakte", "Contactos", "Névjegyek", "Contacts", "Contactos", /* contacts */
        "Countdown", "Countdown", "Contagem decrescente", "Visszaszámlálás", "Compte à rebours", "Cuenta atrás", /* countdown */
        "Crimson", "Karminrot", "Carmesim", "Karmazsin", "Cramoisi", "Carmesí", /* crimson */
        "Current date and time", "Aktuelles Datum und Uhrzeit", "Data e hora atuais", "Jelenlegi dátum és idő", "Date et heure actuelles", "Fecha y hora actuales", /* current_date_time */
        "Cyan", "Cyan", "Ciano", "Cián", "Cyan", "Cian", /* cyan */
        "Dark Mode", "Dunkelmodus", "Modo escuro", "Sötét mód", "Mode sombre", "Modo oscuro", /* dark_mode */
        "Device", "Gerät", "Dispositivo", "Eszköz", "Appareil", "Dispositivo", /* device */
        "Device clock", "Geräteuhr", "Relógio do dispositivo", "Eszköz órája", "Horloge de l’appareil", "Reloj del dispositivo", /* device_clock */
        "Device Lock", "Gerätesperre", "Bloqueio do dispositivo", "Eszközzár", "Verrouillage de l’appareil", "Bloqueo del dispositivo", /* device_lock */
        "Device profile", "Geräteprofil", "Perfil do dispositivo", "Eszközprofil", "Profil de l’appareil", "Perfil del dispositivo", /* device_profile */
        "Devices", "Geräte", "Dispositivos", "Eszközök", "Appareils", "Dispositivos", /* devices */
        "USB, microSD, expansion", "USB, microSD, Erweiterung", "USB, microSD, expansão", "USB, microSD, bővítés", "USB, microSD, extension", "USB, microSD, expansión", /* devices_summary */
        "5-inch IPS TFT display, resolution 1280x720 (720P)", "5-Zoll-IPS-TFT-Display, 1280 × 720 (720p)", "Ecrã IPS TFT de 5 polegadas, 1280 × 720 (720p)", "5 hüvelykes IPS TFT kijelző, 1280 × 720 (720p)", "Écran IPS TFT 5 pouces, 1280 × 720 (720p)", "Pantalla IPS TFT de 5 pulgadas, 1280 × 720 (720p)", /* display_specs */
        "Double tap to wakeup", "Zum Aufwecken doppelt tippen", "Tocar duas vezes para ativar", "Ébresztés dupla koppintással", "Toucher deux fois pour réveiller", "Tocar dos veces para activar", /* double_tap_wake */
        "Eject", "Auswerfen", "Ejetar", "Kiadás", "Éjecter", "Expulsar", /* eject */
        "Eject card", "Karte auswerfen", "Ejetar cartão", "Kártya kiadása", "Éjecter la carte", "Expulsar tarjeta", /* eject_card */
        "Elapsed time", "Verstrichene Zeit", "Tempo decorrido", "Eltelt idő", "Temps écoulé", "Tiempo transcurrido", /* elapsed_time */
        "Emerald", "Smaragd", "Esmeralda", "Smaragd", "Émeraude", "Esmeralda", /* emerald */
        "Enable", "Aktivieren", "Ativar", "Engedélyezés", "Activer", "Activar", /* enable */
        "Enable screen lock", "Bildschirmsperre aktivieren", "Ativar bloqueio de ecrã", "Képernyőzár bekapcsolása", "Activer le verrouillage de l’écran", "Activar bloqueo de pantalla", /* enable_screen_lock */
        "ESP32-C6 wireless module 2.4 GHz Wi-Fi 6", "ESP32-C6-Funkmodul mit 2,4-GHz-Wi-Fi 6", "Módulo sem fios ESP32-C6 com Wi-Fi 6 a 2,4 GHz", "ESP32-C6 vezeték nélküli modul, 2,4 GHz-es Wi-Fi 6", "Module sans fil ESP32-C6, Wi-Fi 6 à 2,4 GHz", "Módulo inalámbrico ESP32-C6 con Wi-Fi 6 de 2,4 GHz", /* esp32_c6_specs */
        "ESP32-P4 dual-core MCU", "ESP32-P4-Dual-Core-Mikrocontroller", "Microcontrolador ESP32-P4 de dois núcleos", "Kétmagos ESP32-P4 mikrovezérlő", "Microcontrôleur ESP32-P4 double cœur", "Microcontrolador ESP32-P4 de doble núcleo", /* esp32_p4_specs */
        "Turning on ESP-NOW disables Wi-Fi unless it is connected on channel 1.", "Beim Aktivieren von ESP-NOW wird Wi-Fi deaktiviert, wenn es nicht auf Kanal 1 verbunden ist.", "Ativar o ESP-NOW desliga o Wi-Fi se a ligação não estiver no canal 1.", "Az ESP-NOW bekapcsolásakor a Wi-Fi kikapcsol, ha nem az 1. csatornán kapcsolódik.", "L’activation d’ESP-NOW coupe le Wi-Fi si la connexion n’utilise pas le canal 1.", "Al activar ESP-NOW se desactiva el Wi-Fi si la conexión no usa el canal 1.", /* espnow_wifi_info */
        "Boards: %u", "Boards: %u", "Placas: %u", "Fejlesztőpanelek: %u", "Cartes : %u", "Placas: %u", /* espverse_board_count */
        "Flashes: %u", "Flash-Vorgänge: %u", "Gravações: %u", "Firmware-írások: %u", "Installations : %u", "Flasheos: %u", /* espverse_flash_count */
        "ESPverse Stats", "ESPverse-Statistik", "Estatísticas do ESPverse", "ESPverse-statisztikák", "Statistiques ESPverse", "Estadísticas de ESPverse", /* espverse_stats */
        "Example alarms", "Beispielwecker", "Exemplos de alarmes", "Példaébresztők", "Exemples d’alarmes", "Ejemplos de alarmas", /* example_alarms */
        "Expansion", "Erweiterung", "Expansão", "Bővítés", "Extension", "Expansión", /* expansion */
        "RS-485, Port A, and M5-Bus for supported peripherals.", "RS-485, Port A und M5-Bus für kompatible Peripherie.", "RS-485, Porta A e M5-Bus para periféricos compatíveis.", "RS-485, A port és M5-Bus a támogatott perifériákhoz.", "RS-485, port A et M5-Bus pour les périphériques compatibles.", "RS-485, puerto A y M5-Bus para periféricos compatibles.", /* expansion_info */
        "External Antenna", "Externe Antenne", "Antena externa", "Külső antenna", "Antenne externe", "Antena externa", /* external_antenna */
        "External storage", "Externer Speicher", "Armazenamento externo", "Külső tároló", "Stockage externe", "Almacenamiento externo", /* external_storage */
        "Featured", "Empfohlen", "Em destaque", "Kiemelt", "À la une", "Destacados", /* featured */
        "Files", "Dateien", "Ficheiros", "Fájlok", "Fichiers", "Archivos", /* files */
        "Firmware version: %s", "Firmware-Version: %s", "Versão do firmware: %s", "Firmware-verzió: %s", "Version du micrologiciel : %s", "Versión del firmware: %s", /* firmware_version */
        "First item", "Erstes Element", "Primeiro item", "Első elem", "Premier élément", "Primer elemento", /* first_item */
        "16MB Flash & 32MB Octal PSRAM", "16 MB Flash und 32 MB Octal-PSRAM", "16 MB de flash e 32 MB de PSRAM octal", "16 MB flash és 32 MB oktális PSRAM", "16 Mo de flash et 32 Mo de PSRAM octale", "16 MB de flash y 32 MB de PSRAM octal", /* flash_psram_specs */
        "Flashes", "Flash-Vorgänge", "Gravações", "Firmware-írások", "Installations", "Flasheos", /* flashes */
        "Focus", "Fokus", "Concentração", "Fókusz", "Concentration", "Concentración", /* focus */
        "Folder", "Ordner", "Pasta", "Mappa", "Dossier", "Carpeta", /* folder */
        "Green", "Grün", "Verde", "Zöld", "Vert", "Verde", /* green */
        "Swipe to hide Navigation bar", "Wischen, um die Navigationsleiste auszublenden", "Deslizar para ocultar a barra de navegação", "Navigációs sáv elrejtése csúsztatással", "Balayer pour masquer la barre de navigation", "Deslizar para ocultar la barra de navegación", /* hide_navigation_swipe */
        "History", "Verlauf", "Histórico", "Előzmények", "Historique", "Historial", /* history */
        "Home Screen", "Startbildschirm", "Ecrã inicial", "Kezdőképernyő", "Écran d’accueil", "Pantalla de inicio", /* home_screen */
        "Home tiles opacity", "Deckkraft der Startkacheln", "Opacidade dos mosaicos do ecrã inicial", "Kezdőképernyő-csempék átlátszatlansága", "Opacité des vignettes d’accueil", "Opacidad de los mosaicos de inicio", /* home_tiles_opacity */
        "Import from microSD", "Von microSD importieren", "Importar do microSD", "Importálás microSD-ről", "Importer depuis la carte microSD", "Importar desde microSD", /* import_microsd */
        "Imported", "Importiert", "Importadas", "Importált", "Importées", "Importadas", /* imported */
        "BMI270 6-axis sensor", "BMI270-Sensor mit 6 Achsen", "Sensor BMI270 de 6 eixos", "BMI270 6 tengelyes érzékelő", "Capteur BMI270 à 6 axes", "Sensor BMI270 de 6 ejes", /* imu_specs */
        "Indigo", "Indigo", "Índigo", "Indigó", "Indigo", "Índigo", /* indigo */
        "Inspect RS-485 traffic", "RS-485-Daten prüfen", "Analisar tráfego RS-485", "RS-485-forgalom vizsgálata", "Examiner le trafic RS-485", "Inspeccionar el tráfico RS-485", /* inspect_rs485 */
        "Internet Radio", "Internetradio", "Rádio online", "Internetrádió", "Radio Internet", "Radio por Internet", /* internet_radio */
        "Items", "Elemente", "Itens", "Elemek", "Éléments", "Elementos", /* items */
        "Keep screen on if charger is connected", "Bildschirm beim Laden eingeschaltet lassen", "Manter o ecrã ligado durante o carregamento", "Kijelző bekapcsolva tartása töltés közben", "Laisser l’écran allumé pendant la charge", "Mantener la pantalla encendida durante la carga", /* keep_screen_charging */
        "Keyboard sounds", "Tastaturtöne", "Sons do teclado", "Billentyűzethangok", "Sons du clavier", "Sonidos del teclado", /* keyboard_sounds */
        "Landscape", "Querformat", "Horizontal", "Fekvő", "Paysage", "Horizontal", /* landscape */
        "Language", "Sprache", "Idioma", "Nyelv", "Langue", "Idioma", /* language */
        "English\nDeutsch\nPortuguês\nMagyar\nFrançais\nEspañol", "English\nDeutsch\nPortuguês\nMagyar\nFrançais\nEspañol", "English\nDeutsch\nPortuguês\nMagyar\nFrançais\nEspañol", "English\nDeutsch\nPortuguês\nMagyar\nFrançais\nEspañol", "English\nDeutsch\nPortuguês\nMagyar\nFrançais\nEspañol", "English\nDeutsch\nPortuguês\nMagyar\nFrançais\nEspañol", /* language_choices */
        "Lap", "Runde", "Volta", "Kör", "Tour", "Vuelta", /* lap */
        "Laps", "Runden", "Voltas", "Körök", "Tours", "Vueltas", /* laps */
        "Length, mass, and temperature", "Länge, Masse und Temperatur", "Comprimento, massa e temperatura", "Hosszúság, tömeg és hőmérséklet", "Longueur, masse et température", "Longitud, masa y temperatura", /* length_mass_temperature */
        "Level", "Wasserwaage", "Nível", "Vízmérték", "Niveau", "Nivel", /* level */
        "The centered bubble is an example.", "Die mittige Blase dient als Beispiel.", "A bolha centrada é um exemplo.", "A középen lévő buborék csak példa.", "La bulle centrée est un exemple.", "La burbuja centrada es un ejemplo.", /* level_example */
        "Library", "Mediathek", "Biblioteca", "Könyvtár", "Bibliothèque", "Biblioteca", /* library */
        "Lime", "Limette", "Lima", "Limezöld", "Vert lime", "Verde lima", /* lime */
        "Loading…", "Wird geladen…", "A carregar…", "Betöltés…", "Chargement…", "Cargando…", /* loading */
        "Loading totals…", "Gesamtzahlen werden geladen…", "A carregar os totais…", "Összesítések betöltése…", "Chargement des totaux…", "Cargando totales…", /* loading_totals */
        "Locations", "Speicherorte", "Localizações", "Helyek", "Emplacements", "Ubicaciones", /* locations */
        "Lock Screen", "Sperrbildschirm", "Ecrã de bloqueio", "Zárolási képernyő", "Écran verrouillé", "Pantalla de bloqueo", /* lock_screen */
        "Magenta", "Magenta", "Magenta", "Bíbor", "Magenta", "Magenta", /* magenta */
        "Manufacturers", "Hersteller", "Fabricantes", "Gyártók", "Fabricants", "Fabricantes", /* manufacturers */
        "Mauve", "Malve", "Malva", "Mályva", "Mauve", "Malva", /* mauve */
        "Measurement", "Messung", "Medição", "Mérés", "Mesure", "Medición", /* measurement */
        "Messages", "Nachrichten", "Mensagens", "Üzenetek", "Messages", "Mensajes", /* messages */
        "Fast response\nSlow response", "Schnelle Reaktion\nLangsame Reaktion", "Resposta rápida\nResposta lenta", "Gyors válasz\nLassú válasz", "Réponse rapide\nRéponse lente", "Respuesta rápida\nRespuesta lenta", /* meter_response */
        "Microphone input", "Mikrofoneingang", "Entrada do microfone", "Mikrofonbemenet", "Entrée microphone", "Entrada de micrófono", /* microphone_input */
        "ES7210 AEC dual microphones", "Zwei ES7210-AEC-Mikrofone", "Dois microfones ES7210 com AEC", "Két ES7210 mikrofon visszhangszűréssel", "Deux micros ES7210 avec AEC", "Dos micrófonos ES7210 con AEC", /* microphone_specs */
        "Mount card", "Karte einbinden", "Montar cartão", "Kártya csatolása", "Monter la carte", "Montar tarjeta", /* mount_card */
        "Music", "Musik", "Música", "Zene", "Musique", "Música", /* music */
        "Songs\nAlbums\nArtists", "Titel\nAlben\nInterpreten", "Faixas\nÁlbuns\nArtistas", "Dalok\nAlbumok\nElőadók", "Titres\nAlbums\nArtistes", "Canciones\nÁlbumes\nArtistas", /* music_categories */
        "Apply theme color to Navbar", "Designfarbe auf Navigationsleiste anwenden", "Aplicar a cor do tema à barra de navegação", "Témaszín alkalmazása a navigációs sávra", "Appliquer la couleur du thème à la barre de navigation", "Aplicar el color del tema a la barra de navegación", /* nav_theme_color */
        "Navigation Bar", "Navigationsleiste", "Barra de navegação", "Navigációs sáv", "Barre de navigation", "Barra de navegación", /* navigation_bar */
        "New alarm", "Neuer Wecker", "Novo alarme", "Új ébresztő", "Nouvelle alarme", "Nueva alarma", /* new_alarm */
        "New contact", "Neuer Kontakt", "Novo contacto", "Új névjegy", "Nouveau contact", "Nuevo contacto", /* new_contact */
        "New event", "Neuer Termin", "Novo evento", "Új esemény", "Nouvel événement", "Nuevo evento", /* new_event */
        "New folder", "Neuer Ordner", "Nova pasta", "Új mappa", "Nouveau dossier", "Nueva carpeta", /* new_folder */
        "New timer", "Neuer Timer", "Novo temporizador", "Új időzítő", "Nouveau minuteur", "Nuevo temporizador", /* new_timer */
        "Next", "Weiter", "Seguinte", "Következő", "Suivant", "Siguiente", /* next */
        "Next three days", "Nächste drei Tage", "Próximos três dias", "A következő három nap", "Trois prochains jours", "Próximos tres días", /* next_three_days */
        "No calculations yet.", "Noch keine Berechnungen.", "Ainda sem cálculos.", "Még nincsenek számítások.", "Aucun calcul pour l’instant.", "Aún no hay cálculos.", /* no_calculations */
        "No laps recorded.", "Keine Runden erfasst.", "Sem voltas registadas.", "Nincsenek rögzített körök.", "Aucun tour enregistré.", "No se han registrado vueltas.", /* no_laps */
        "No photos in the library.", "Keine Fotos in der Mediathek.", "Sem fotografias na biblioteca.", "Nincsenek fotók a könyvtárban.", "Aucune photo dans la bibliothèque.", "No hay fotos en la biblioteca.", /* no_photos */
        "No recordings yet.", "Noch keine Aufnahmen.", "Ainda sem gravações.", "Még nincsenek felvételek.", "Aucun enregistrement pour l’instant.", "Aún no hay grabaciones.", /* no_recordings */
        "No results found.", "Keine Ergebnisse gefunden.", "Nenhum resultado encontrado.", "Nincs találat.", "Aucun résultat.", "No se encontraron resultados.", /* no_results */
        "No track selected", "Kein Titel ausgewählt", "Nenhuma faixa selecionada", "Nincs kiválasztott zeneszám", "Aucun titre sélectionné", "Ninguna pista seleccionada", /* no_track */
        "None", "Keine", "Nenhum", "Nincs", "Aucun", "Ninguno", /* none */
        "Not yet synced", "Noch nicht synchronisiert", "Ainda não sincronizado", "Még nincs szinkronizálva", "Pas encore synchronisé", "Aún no se ha sincronizado", /* not_synced */
        "Notification", "Benachrichtigung", "Notificação", "Értesítés", "Notification", "Notificación", /* notification */
        "Notifications", "Benachrichtigungen", "Notificações", "Értesítések", "Notifications", "Notificaciones", /* notifications */
        "Notification, Sounds & tests", "Benachrichtigungen, Töne und Tests", "Notificações, sons e testes", "Értesítések, hangok és tesztek", "Notifications, sons et tests", "Notificaciones, sonidos y pruebas", /* notifications_summary */
        "Olive", "Olivgrün", "Verde-azeitona", "Olívazöld", "Olive", "Verde oliva", /* olive */
        "Opacity", "Deckkraft", "Opacidade", "Átlátszatlanság", "Opacité", "Opacidad", /* opacity */
        "Orange", "Orange", "Laranja", "Narancs", "Orange", "Naranja", /* orange */
        "Orientation", "Ausrichtung", "Orientação", "Tájolás", "Orientation", "Orientación", /* orientation */
        "Over-the-air updates", "Drahtlose Updates", "Atualizações sem fios", "Vezeték nélküli frissítések", "Mises à jour sans fil", "Actualizaciones inalámbricas", /* ota_updates */
        "Pause", "Pause", "Pausa", "Szünet", "Pause", "Pausa", /* pause */
        "Peak", "Spitzenwert", "Pico", "Csúcsérték", "Pic", "Pico", /* peak */
        "Permissions", "Berechtigungen", "Permissões", "Engedélyek", "Autorisations", "Permisos", /* permissions */
        "Personalization", "Personalisierung", "Personalização", "Személyre szabás", "Personnalisation", "Personalización", /* personalization */
        "Themes, Wallpapers, Lock Screen", "Designs, Hintergründe, Sperrbildschirm", "Temas, fundos, ecrã de bloqueio", "Témák, hátterek, zárolási képernyő", "Thèmes, fonds d’écran, écran verrouillé", "Temas, fondos, pantalla de bloqueo", /* personalization_summary */
        "Phone", "Telefon", "Telefone", "Telefon", "Téléphone", "Teléfono", /* phone */
        "Photos", "Fotos", "Fotografias", "Fotók", "Photos", "Fotos", /* photos */
        "Pictures", "Bilder", "Imagens", "Képek", "Images", "Imágenes", /* pictures */
        "Pink", "Rosa", "Rosa", "Rózsaszín", "Rose", "Rosa", /* pink */
        "Pitch", "Nickwinkel", "Inclinação longitudinal", "Bólintás", "Tangage", "Cabeceo", /* pitch */
        "Play", "Abspielen", "Reproduzir", "Lejátszás", "Lire", "Reproducir", /* play */
        "Popup banner", "Pop-up-Banner", "Faixa emergente", "Felugró sáv", "Bannière contextuelle", "Aviso emergente", /* popup_banner */
        "Build version: 2", "Build-Version: 2", "Compilação: 2", "Buildszám: 2", "Numéro de build : 2", "Compilación: 2", /* preview_build_version */
        "Firmware version: v1.1", "Firmware-Version: v1.1", "Versão do firmware: v1.1", "Firmware-verzió: v1.1", "Version du micrologiciel : v1.1", "Versión del firmware: v1.1", /* preview_firmware_version */
        "Lumia UI version: v0.4", "Lumia-Version: v0.4", "Versão da interface Lumia: v0.4", "Lumia felület verziója: v0.4", "Version de l’interface Lumia : v0.4", "Versión de la interfaz Lumia: v0.4", /* preview_lumia_version */
        "LVGL version: v9.6.0", "LVGL-Version: v9.6.0", "Versão do LVGL: v9.6.0", "LVGL-verzió: v9.6.0", "Version de LVGL : v9.6.0", "Versión de LVGL: v9.6.0", /* preview_lvgl_version */
        "C6 Radio version: 1", "C6-Funkversion: 1", "Versão do rádio C6: 1", "C6 rádióverzió: 1", "Version radio C6 : 1", "Versión de radio C6: 1", /* preview_radio_version */
        "Recovery version: 1", "Wiederherstellungsversion: 1", "Versão de recuperação: 1", "Helyreállítási verzió: 1", "Version de récupération : 1", "Versión de recuperación: 1", /* preview_recovery_version */
        "Preview unavailable", "Vorschau nicht verfügbar", "Pré-visualização indisponível", "Az előnézet nem érhető el", "Aperçu indisponible", "Vista previa no disponible", /* preview_unavailable */
        "Previous", "Zurück", "Anterior", "Előző", "Précédent", "Anterior", /* previous */
        "Projects", "Projekte", "Projetos", "Projektek", "Projets", "Proyectos", /* projects */
        "Quick timers", "Schnelltimer", "Temporizadores rápidos", "Gyors időzítők", "Minuteurs rapides", "Temporizadores rápidos", /* quick_timers */
        "C6 radio build: Checking…", "C6-Funk-Build: wird geprüft…", "Compilação do rádio C6: a verificar…", "C6 rádió buildszáma: ellenőrzés…", "Build radio C6 : vérification…", "Compilación de radio C6: comprobando…", /* radio_build_checking */
        "C6 radio build: %u", "C6-Funk-Build: %u", "Compilação do rádio C6: %u", "C6 rádió buildszáma: %u", "Build radio C6 : %u", "Compilación de radio C6: %u", /* radio_build_number */
        "C6 radio build: Unavailable", "C6-Funk-Build: nicht verfügbar", "Compilação do rádio C6: indisponível", "C6 rádió buildszáma: nem érhető el", "Build radio C6 : indisponible", "Compilación de radio C6: no disponible", /* radio_build_unavailable */
        "C6 radio build: Unversioned", "C6-Funk-Build: ohne Version", "Compilação do rádio C6: sem versão", "C6 rádió buildszáma: nincs verziószám", "Build radio C6 : sans version", "Compilación de radio C6: sin versión", /* radio_build_unversioned */
        "Reboot to recovery", "Im Wiederherstellungsmodus neu starten", "Reiniciar no modo de recuperação", "Újraindítás helyreállítási módban", "Redémarrer en mode récupération", "Reiniciar en modo de recuperación", /* reboot_recovery */
        "Record", "Aufnehmen", "Gravar", "Felvétel", "Enregistrer", "Grabar", /* record */
        "Record audio", "Audio aufnehmen", "Gravar áudio", "Hangfelvétel", "Enregistrer du son", "Grabar audio", /* record_audio */
        "WAV\nCompressed audio", "WAV\nKomprimiertes Audio", "WAV\nÁudio comprimido", "WAV\nTömörített hang", "WAV\nAudio compressé", "WAV\nAudio comprimido", /* record_formats */
        "Save to microSD\nSave to internal storage", "Auf microSD speichern\nIm internen Speicher speichern", "Guardar no microSD\nGuardar no armazenamento interno", "Mentés microSD-re\nMentés a belső tárolóra", "Enregistrer sur microSD\nEnregistrer en mémoire interne", "Guardar en microSD\nGuardar en el almacenamiento interno", /* record_locations */
        "Recorder", "Diktiergerät", "Gravador", "Hangrögzítő", "Enregistreur", "Grabadora", /* recorder */
        "Recordings", "Aufnahmen", "Gravações", "Felvételek", "Enregistrements", "Grabaciones", /* recordings */
        "Recovery build: %u", "Wiederherstellungs-Build: %u", "Compilação de recuperação: %u", "Helyreállítási build: %u", "Build de récupération : %u", "Compilación de recuperación: %u", /* recovery_build_number */
        "Recovery build: Unknown", "Wiederherstellungs-Build: unbekannt", "Compilação de recuperação: desconhecida", "Helyreállítási build: ismeretlen", "Build de récupération : inconnu", "Compilación de recuperación: desconocida", /* recovery_build_unknown */
        "Red", "Rot", "Vermelho", "Piros", "Rouge", "Rojo", /* red */
        "Refresh", "Aktualisieren", "Atualizar", "Frissítés", "Actualiser", "Actualizar", /* refresh */
        "Refresh weather", "Wetter aktualisieren", "Atualizar meteorologia", "Időjárás frissítése", "Actualiser la météo", "Actualizar el tiempo", /* refresh_weather */
        "Removable storage", "Wechselspeicher", "Armazenamento amovível", "Cserélhető tároló", "Stockage amovible", "Almacenamiento extraíble", /* removable_storage */
        "Reset", "Zurücksetzen", "Repor", "Visszaállítás", "Réinitialiser", "Restablecer", /* reset */
        "Reset peak", "Spitzenwert zurücksetzen", "Repor pico", "Csúcsérték törlése", "Réinitialiser le pic", "Restablecer el pico", /* reset_peak */
        "Restart", "Neustart", "Reiniciar", "Újraindítás", "Redémarrer", "Reiniciar", /* restart */
        "Could not load results. Tap to retry.", "Ergebnisse konnten nicht geladen werden. Tippe für einen neuen Versuch.", "Não foi possível carregar os resultados. Toca para tentar novamente.", "Az eredmények betöltése sikertelen. Koppintson az újrapróbálkozáshoz.", "Impossible de charger les résultats. Touchez pour réessayer.", "No se pudieron cargar los resultados. Toca para reintentar.", /* results_load_failed */
        "Roll", "Rollwinkel", "Inclinação lateral", "Billenés", "Roulis", "Alabeo", /* roll */
        "RS-485 baud rate", "RS-485-Baudrate", "Taxa de transmissão RS-485", "RS-485 átviteli sebesség", "Débit RS-485", "Velocidad en baudios de RS-485", /* rs485_baud */
        "RS485 interface", "RS-485-Schnittstelle", "Interface RS-485", "RS-485 interfész", "Interface RS-485", "Interfaz RS-485", /* rs485_specs */
        "RX8130CE real-time clock", "RX8130CE-Echtzeituhr", "Relógio de tempo real RX8130CE", "RX8130CE valós idejű óra", "Horloge temps réel RX8130CE", "Reloj en tiempo real RX8130CE", /* rtc_specs */
        "Sample catalog", "Beispielkatalog", "Catálogo de exemplo", "Példakatalógus", "Catalogue d’exemple", "Catálogo de ejemplo", /* sample_catalog */
        "Example folder", "Beispielordner", "Pasta de exemplo", "Példamappa", "Dossier d’exemple", "Carpeta de ejemplo", /* sample_folder */
        "Mobile  /  Example contact", "Mobil  /  Beispielkontakt", "Telemóvel  /  Contacto de exemplo", "Mobil  /  Példanévjegy", "Mobile  /  Exemple de contact", "Móvil  /  Contacto de ejemplo", /* sample_mobile */
        "Work  /  Example contact", "Geschäftlich  /  Beispielkontakt", "Trabalho  /  Contacto de exemplo", "Munkahely  /  Példanévjegy", "Travail  /  Exemple de contact", "Trabajo  /  Contacto de ejemplo", /* sample_work */
        "Save", "Speichern", "Guardar", "Mentés", "Enregistrer", "Guardar", /* save */
        "Save alarm", "Wecker speichern", "Guardar alarme", "Ébresztő mentése", "Enregistrer l’alarme", "Guardar alarma", /* save_alarm */
        "Save contact", "Kontakt speichern", "Guardar contacto", "Névjegy mentése", "Enregistrer le contact", "Guardar contacto", /* save_contact */
        "Save name", "Namen speichern", "Guardar nome", "Név mentése", "Enregistrer le nom", "Guardar nombre", /* save_name */
        "Saved alarms", "Gespeicherte Wecker", "Alarmes guardados", "Mentett ébresztők", "Alarmes enregistrées", "Alarmas guardadas", /* saved_alarms */
        "Saved Stations", "Gespeicherte Sender", "Estações guardadas", "Mentett állomások", "Stations enregistrées", "Emisoras guardadas", /* saved_stations */
        "Scan microSD", "microSD durchsuchen", "Pesquisar no microSD", "microSD keresése", "Parcourir la carte microSD", "Explorar microSD", /* scan_microsd */
        "Scan for networks", "Nach Netzwerken suchen", "Procurar redes", "Hálózatok keresése", "Rechercher des réseaux", "Buscar redes", /* scan_networks */
        "Schedule", "Termine", "Agenda", "Program", "Agenda", "Agenda", /* schedule */
        "Screen lock sounds", "Töne der Bildschirmsperre", "Sons do bloqueio de ecrã", "Képernyőzár hangjai", "Sons de verrouillage de l’écran", "Sonidos de bloqueo de pantalla", /* screen_lock_sounds */
        "Screen Timeout", "Bildschirm-Timeout", "Tempo limite do ecrã", "Képernyő-időkorlát", "Délai de veille de l’écran", "Tiempo de espera de pantalla", /* screen_timeout */
        "Search", "Suchen", "Pesquisar", "Keresés", "Rechercher", "Buscar", /* search */
        "Second item", "Zweites Element", "Segundo item", "Második elem", "Deuxième élément", "Segundo elemento", /* second_item */
        "Select an item", "Element auswählen", "Selecionar um item", "Válasszon egy elemet", "Sélectionner un élément", "Selecciona un elemento", /* select_item */
        "Send", "Senden", "Enviar", "Küldés", "Envoyer", "Enviar", /* send */
        "Serial monitor", "Serieller Monitor", "Monitor série", "Soros monitor", "Moniteur série", "Monitor serie", /* serial_monitor */
        "Set Manually", "Manuell einstellen", "Definir manualmente", "Kézi beállítás", "Régler manuellement", "Ajustar manualmente", /* set_manually */
        "Set zero", "Nullpunkt setzen", "Definir zero", "Nullázás", "Régler le zéro", "Fijar el cero", /* set_zero */
        "Settings", "Einstellungen", "Definições", "Beállítások", "Paramètres", "Configuración", /* settings */
        "Show system apps", "System-Apps anzeigen", "Mostrar aplicações do sistema", "Rendszeralkalmazások megjelenítése", "Afficher les applications système", "Mostrar aplicaciones del sistema", /* show_system_apps */
        "Shutdown", "Ausschalten", "Desligar", "Kikapcsolás", "Éteindre", "Apagar", /* shutdown */
        "Sign-in", "Anmeldung", "Início de sessão", "Bejelentkezés", "Connexion", "Inicio de sesión", /* sign_in */
        "Software", "Software", "Software", "Szoftver", "Logiciel", "Software", /* software */
        "Sound level", "Schallpegel", "Nível sonoro", "Hangszint", "Niveau sonore", "Nivel sonoro", /* sound_level */
        "Sound Meter", "Schallpegelmesser", "Sonómetro", "Hangszintmérő", "Sonomètre", "Sonómetro", /* sound_meter */
        "Sounds", "Töne", "Sons", "Hangok", "Sons", "Sonidos", /* sounds */
        "1W speaker + 3.5mm headphone jack", "1-W-Lautsprecher und 3,5-mm-Kopfhörerbuchse", "Altifalante de 1 W e saída de auscultadores de 3,5 mm", "1 W-os hangszóró és 3,5 mm-es fejhallgató-csatlakozó", "Haut-parleur de 1 W et prise casque de 3,5 mm", "Altavoz de 1 W y conector de auriculares de 3,5 mm", /* speaker_specs */
        "Split", "Zwischenzeit", "Tempo parcial", "Részidő", "Temps intermédiaire", "Tiempo parcial", /* split */
        "Standard", "Standard", "Padrão", "Normál", "Standard", "Estándar", /* standard */
        "Start", "Starten", "Iniciar", "Indítás", "Démarrer", "Iniciar", /* start */
        "Steel", "Stahlgrau", "Cinza-aço", "Acélszürke", "Gris acier", "Gris acero", /* steel */
        "Stop", "Stopp", "Parar", "Leállítás", "Arrêter", "Detener", /* stop */
        "Stopwatch", "Stoppuhr", "Cronómetro", "Stopper", "Chronomètre", "Cronómetro", /* stopwatch */
        "Store", "Store", "Loja", "Áruház", "Boutique", "Tienda", /* store */
        "Sync Now", "Jetzt synchronisieren", "Sincronizar agora", "Szinkronizálás most", "Synchroniser maintenant", "Sincronizar ahora", /* sync_now */
        "System", "System", "Sistema", "Rendszer", "Système", "Sistema", /* system */
        "System information", "Systeminformationen", "Informações do sistema", "Rendszerinformációk", "Informations système", "Información del sistema", /* system_information */
        "System Recovery", "Systemwiederherstellung", "Recuperação do sistema", "Rendszer-helyreállítás", "Récupération du système", "Recuperación del sistema", /* system_recovery */
        "Install a firmware update from MicroSD card using the System recovery. Reboot to recovery then select the update.", "Firmware-Update von einer microSD-Karte installieren. Starte dazu die Systemwiederherstellung und wähle das Update aus.", "Instala uma atualização de firmware a partir de um cartão microSD. Reinicia no modo de recuperação e seleciona a atualização.", "Firmware-frissítés telepítése microSD-kártyáról. Indítsa újra helyreállítási módban, majd válassza ki a frissítést.", "Installez une mise à jour depuis une carte microSD. Redémarrez en mode récupération, puis sélectionnez la mise à jour.", "Instala una actualización de firmware desde una tarjeta microSD. Reinicia en modo de recuperación y selecciona la actualización.", /* system_recovery_info */
        "Display, Battery, Sounds", "Anzeige, Akku, Töne", "Ecrã, bateria, sons", "Kijelző, akkumulátor, hangok", "Écran, batterie, sons", "Pantalla, batería, sonidos", /* system_summary */
        "System Volume", "Systemlautstärke", "Volume do sistema", "Rendszerhangerő", "Volume du système", "Volumen del sistema", /* system_volume */
        "Taupe", "Graubraun", "Cinzento-acastanhado", "Szürkésbarna", "Taupe", "Gris topo", /* taupe */
        "Tea", "Tee", "Chá", "Tea", "Thé", "Té", /* tea */
        "Teal", "Petrol", "Verde-azulado", "Kékeszöld", "Sarcelle", "Verde azulado", /* teal */
        "Test", "Test", "Teste", "Teszt", "Test", "Prueba", /* test */
        "Theme", "Design", "Tema", "Téma", "Thème", "Tema", /* theme */
        "3 minutes", "3 Minuten", "3 minutos", "3 perc", "3 minutes", "3 minutos", /* three_minutes */
        "Tilt", "Neigung", "Inclinação", "Dőlés", "Inclinaison", "Inclinación", /* tilt */
        "Time & Language", "Zeit und Sprache", "Hora e idioma", "Idő és nyelv", "Heure et langue", "Hora e idioma", /* time_language */
        "Date, time, device language", "Datum, Uhrzeit, Gerätesprache", "Data, hora, idioma do dispositivo", "Dátum, idő, eszköz nyelve", "Date, heure, langue de l’appareil", "Fecha, hora, idioma del dispositivo", /* time_language_summary */
        "Time Offset", "Zeitversatz", "Desvio horário", "Időeltolódás", "Décalage horaire", "Desfase horario", /* time_offset */
        "Could not save the time. Try again.", "Uhrzeit konnte nicht gespeichert werden. Erneut versuchen.", "Não foi possível guardar a hora. Tenta novamente.", "Az idő mentése sikertelen. Próbálja újra.", "Impossible d’enregistrer l’heure. Réessayez.", "No se pudo guardar la hora. Inténtalo de nuevo.", /* time_save_failed */
        "Time set manually.", "Uhrzeit manuell eingestellt.", "Hora definida manualmente.", "Az idő kézzel lett beállítva.", "Heure réglée manuellement.", "Hora ajustada manualmente.", /* time_set_manually */
        "Could not reach the time server. Try again.", "Uhrzeit konnte nicht synchronisiert werden. Erneut versuchen.", "Não foi possível sincronizar a hora. Tenta novamente.", "Az idő szinkronizálása sikertelen. Próbálja újra.", "Impossible de synchroniser l’heure. Réessayez.", "No se pudo sincronizar la hora. Inténtalo de nuevo.", /* time_sync_failed */
        "Automatic sync is off.", "Automatische Synchronisierung ist deaktiviert.", "A sincronização automática está desativada.", "Az automatikus szinkronizálás ki van kapcsolva.", "La synchronisation automatique est désactivée.", "La sincronización automática está desactivada.", /* time_sync_off */
        "Could not start time sync. Try again.", "Zeitsynchronisierung konnte nicht gestartet werden. Erneut versuchen.", "Não foi possível iniciar a sincronização. Tenta novamente.", "Az időszinkronizálás nem indítható. Próbálja újra.", "Impossible de lancer la synchronisation. Réessayez.", "No se pudo iniciar la sincronización. Inténtalo de nuevo.", /* time_sync_start_failed */
        "Connect to Wi-Fi to sync.", "Zum Synchronisieren mit Wi-Fi verbinden.", "Liga-te ao Wi-Fi para sincronizar.", "A szinkronizáláshoz csatlakozzon Wi-Fi-hálózathoz.", "Connectez-vous au Wi-Fi pour synchroniser.", "Conéctate a una red Wi-Fi para sincronizar.", /* time_sync_wifi */
        "Synced from the time server.", "Mit dem Zeitserver synchronisiert.", "Sincronizado com o servidor de hora.", "Szinkronizálva az időkiszolgálóval.", "Synchronisé avec le serveur de temps.", "Sincronizado con el servidor de hora.", /* time_synced */
        "Syncing…", "Wird synchronisiert…", "A sincronizar…", "Szinkronizálás…", "Synchronisation…", "Sincronizando…", /* time_syncing */
        "Time zone", "Zeitzone", "Fuso horário", "Időzóna", "Fuseau horaire", "Zona horaria", /* time_zone */
        "30 Seconds\n1 Minute\n5 Minutes\n10 Minutes", "30 Sekunden\n1 Minute\n5 Minuten\n10 Minuten", "30 segundos\n1 minuto\n5 minutos\n10 minutos", "30 másodperc\n1 perc\n5 perc\n10 perc", "30 secondes\n1 minute\n5 minutes\n10 minutes", "30 segundos\n1 minuto\n5 minutos\n10 minutos", /* timeout_choices */
        "5 minutes\n10 minutes\n15 minutes\n25 minutes", "5 Minuten\n10 Minuten\n15 Minuten\n25 Minuten", "5 minutos\n10 minutos\n15 minutos\n25 minutos", "5 perc\n10 perc\n15 perc\n25 perc", "5 minutes\n10 minutes\n15 minutes\n25 minutes", "5 minutos\n10 minutos\n15 minutos\n25 minutos", /* timer_choices */
        "Timers", "Timer", "Temporizadores", "Időzítők", "Minuteurs", "Temporizadores", /* timers */
        "Total", "Gesamt", "Total", "Összesen", "Total", "Total", /* total */
        "Could not load totals. Tap to retry.", "Gesamtzahlen konnten nicht geladen werden. Tippe für einen neuen Versuch.", "Não foi possível carregar os totais. Toca para tentar novamente.", "Az összesítések betöltése sikertelen. Koppintson az újrapróbálkozáshoz.", "Impossible de charger les totaux. Touchez pour réessayer.", "No se pudieron cargar los totales. Toca para reintentar.", /* totals_load_failed */
        "25 minutes", "25 Minuten", "25 minutos", "25 perc", "25 minutes", "25 minutos", /* twenty_five_minutes */
        "Unit converter", "Einheitenumrechner", "Conversor de unidades", "Mértékegység-átváltó", "Convertisseur d’unités", "Conversor de unidades", /* unit_converter */
        "Update Now", "Jetzt aktualisieren", "Atualizar agora", "Frissítés most", "Mettre à jour", "Actualizar ahora", /* update_now */
        "Updates", "Updates", "Atualizações", "Frissítések", "Mises à jour", "Actualizaciones", /* updates */
        "Firmware updates & installation", "Firmware-Updates und Installation", "Atualizações e instalação de firmware", "Firmware-frissítések és telepítés", "Mises à jour et installation du micrologiciel", "Actualizaciones e instalación de firmware", /* updates_summary */
        "USB drive", "USB-Laufwerk", "Unidade USB", "USB-meghajtó", "Clé USB", "Unidad USB", /* usb_drive */
        "USB host power", "USB-Host-Stromversorgung", "Alimentação USB do anfitrião", "USB-gazda tápellátása", "Alimentation de l’hôte USB", "Alimentación del host USB", /* usb_host_power */
        "USB-A host for peripherals. USB-C for charging and firmware flashing.", "USB-A-Host für Peripherie. USB-C zum Laden und Flashen der Firmware.", "USB-A para periféricos. USB-C para carregar e gravar firmware.", "USB-A a perifériákhoz. USB-C töltéshez és a firmware írásához.", "USB-A pour les périphériques. USB-C pour la charge et l’installation du micrologiciel.", "USB-A para periféricos. USB-C para cargar e instalar firmware.", /* usb_info */
        "Use 24-hour time", "24-Stunden-Format verwenden", "Usar formato de 24 horas", "24 órás formátum használata", "Utiliser le format 24 heures", "Usar formato de 24 horas", /* use_24_hours */
        "Violet", "Violett", "Violeta", "Ibolya", "Violet", "Violeta", /* violet */
        "Volume", "Lautstärke", "Volume", "Hangerő", "Volume", "Volumen", /* volume */
        "Waiting for microphone input.", "Warte auf das Mikrofonsignal.", "À espera do sinal do microfone.", "Várakozás a mikrofon jelére.", "En attente du signal du microphone.", "Esperando la señal del micrófono.", /* waiting_microphone */
        "Waiting for a sensor reading", "Warte auf Sensordaten", "À espera de dados do sensor", "Várakozás az érzékelő adataira", "En attente des données du capteur", "Esperando datos del sensor", /* waiting_sensor */
        "Weather", "Wetter", "Meteorologia", "Időjárás", "Météo", "Tiempo", /* weather */
        "Choose a city to see its weather.", "Wähle eine Stadt für die Wettervorhersage.", "Escolhe uma cidade para ver o tempo.", "Az időjáráshoz válasszon várost.", "Choisissez une ville pour voir la météo.", "Elige una ciudad para ver el tiempo.", /* weather_choose_help */
        "City name", "Stadtname", "Nome da cidade", "Város neve", "Nom de la ville", "Nombre de la ciudad", /* weather_city_name */
        "Clear", "Klar", "Céu limpo", "Derült", "Dégagé", "Despejado", /* weather_clear */
        "Connect to Wi-Fi to load weather.", "Für Wetterdaten mit Wi-Fi verbinden.", "Liga-te ao Wi-Fi para carregar a meteorologia.", "Az időjárás betöltéséhez csatlakozzon Wi-Fi-hálózathoz.", "Connectez-vous au Wi-Fi pour charger la météo.", "Conéctate a una red Wi-Fi para cargar el tiempo.", /* weather_connect */
        "Weather by Open-Meteo · City data by GeoNames", "Wetter: Open-Meteo · Ortsdaten: GeoNames", "Meteorologia: Open-Meteo · Cidades: GeoNames", "Időjárás: Open-Meteo · Városadatok: GeoNames", "Météo : Open-Meteo · Villes : GeoNames", "Tiempo: Open-Meteo · Ciudades: GeoNames", /* weather_credits */
        "%s  /  %d°C high  /  %d°C low", "%s  /  Max. %d °C  /  Min. %d °C", "%s  /  Máx. %d °C  /  Mín. %d °C", "%s  /  Max. %d °C  /  Min. %d °C", "%s  /  Max. %d °C  /  Min. %d °C", "%s  /  Máx. %d °C  /  Mín. %d °C", /* weather_day_range */
        "Drizzle", "Nieselregen", "Chuvisco", "Szitálás", "Bruine", "Llovizna", /* weather_drizzle */
        "Enter your city name.", "Gib deinen Stadtnamen ein.", "Introduz o nome da tua cidade.", "Adja meg a város nevét.", "Saisissez le nom de votre ville.", "Introduce el nombre de tu ciudad.", /* weather_enter_city */
        "Fog", "Nebel", "Nevoeiro", "Köd", "Brouillard", "Niebla", /* weather_fog */
        "Freezing drizzle", "Gefrierender Nieselregen", "Chuvisco gelado", "Ónos szitálás", "Bruine verglaçante", "Llovizna helada", /* weather_freezing_drizzle */
        "Freezing rain", "Gefrierender Regen", "Chuva gelada", "Ónos eső", "Pluie verglaçante", "Lluvia helada", /* weather_freezing_rain */
        "Thunderstorms with hail", "Gewitter mit Hagel", "Trovoadas com granizo", "Zivatarok jégesővel", "Orages avec grêle", "Tormentas con granizo", /* weather_hail */
        "Could not load weather. Try Refresh.", "Wetterdaten konnten nicht geladen werden. Versuche es erneut.", "Não foi possível carregar a meteorologia. Tenta atualizar.", "Az időjárás betöltése sikertelen. Próbálja frissíteni.", "Impossible de charger la météo. Essayez d’actualiser.", "No se pudo cargar el tiempo. Prueba a actualizar.", /* weather_load_failed */
        "Conditions at %.5s local time · %.10s", "Wetter um %.5s Ortszeit · %.10s", "Condições às %.5s, hora local · %.10s", "Időjárás %.5s helyi időkor · %.10s", "Conditions à %.5s, heure locale · %.10s", "Condiciones a las %.5s, hora local · %.10s", /* weather_local_time */
        "Weather location", "Wetterstandort", "Localidade", "Időjárás helyszíne", "Lieu des prévisions", "Ubicación del pronóstico", /* weather_location */
        "Try a shorter city name.", "Versuche einen kürzeren Stadtnamen.", "Tenta um nome de cidade mais curto.", "Próbáljon rövidebb városnevet.", "Essayez un nom de ville plus court.", "Prueba con un nombre de ciudad más corto.", /* weather_long_query */
        "Mostly clear", "Überwiegend klar", "Predominantemente limpo", "Többnyire derült", "Plutôt dégagé", "Mayormente despejado", /* weather_mostly_clear */
        "No matching cities. Try a different name.", "Keine passende Stadt gefunden. Versuche einen anderen Namen.", "Nenhuma cidade encontrada. Tenta outro nome.", "Nincs találat. Próbáljon másik nevet.", "Aucune ville correspondante. Essayez un autre nom.", "No hay ciudades que coincidan. Prueba con otro nombre.", /* weather_no_cities */
        "Offline. Showing the last forecast.", "Offline. Letzte Vorhersage wird angezeigt.", "Sem ligação. A mostrar a última previsão.", "Nincs kapcsolat. Az utolsó előrejelzés látható.", "Hors ligne. Dernières prévisions affichées.", "Sin conexión. Se muestra el último pronóstico.", /* weather_offline */
        "Could not open Weather.", "Wetter-App konnte nicht geöffnet werden.", "Não foi possível abrir a meteorologia.", "Az Időjárás nem nyitható meg.", "Impossible d’ouvrir Météo.", "No se pudo abrir Tiempo.", /* weather_open_failed */
        "Overcast", "Bedeckt", "Encoberto", "Borult", "Couvert", "Cubierto", /* weather_overcast */
        "Partly cloudy", "Teilweise bewölkt", "Parcialmente nublado", "Részben felhős", "Partiellement nuageux", "Parcialmente nublado", /* weather_partly_cloudy */
        "Forecast pending.", "Wettervorhersage steht noch aus.", "Previsão pendente.", "Az előrejelzés még nem érkezett meg.", "Prévisions en attente.", "Pronóstico pendiente.", /* weather_pending */
        "Rain", "Regen", "Chuva", "Eső", "Pluie", "Lluvia", /* weather_rain */
        "Rain showers", "Regenschauer", "Aguaceiros", "Záporok", "Averses", "Chubascos", /* weather_rain_showers */
        "Refresh failed. Showing the last forecast.", "Aktualisierung fehlgeschlagen. Letzte Vorhersage wird angezeigt.", "A atualização falhou. A mostrar a última previsão.", "A frissítés sikertelen. Az utolsó előrejelzés látható.", "Actualisation échouée. Dernières prévisions affichées.", "No se pudo actualizar. Se muestra el último pronóstico.", /* weather_refresh_failed */
        "Could not start weather refresh. Try again.", "Wetteraktualisierung konnte nicht gestartet werden. Erneut versuchen.", "Não foi possível iniciar a atualização. Tenta novamente.", "A frissítés nem indítható. Próbálja újra.", "Impossible de lancer l’actualisation. Réessayez.", "No se pudo iniciar la actualización. Inténtalo de nuevo.", /* weather_refresh_start_failed */
        "Could not save this city. Try again.", "Die Stadt konnte nicht gespeichert werden. Erneut versuchen.", "Não foi possível guardar a cidade. Tenta novamente.", "A város mentése sikertelen. Próbálja újra.", "Impossible d’enregistrer la ville. Réessayez.", "No se pudo guardar la ciudad. Inténtalo de nuevo.", /* weather_save_failed */
        "City search failed. Try again.", "Stadtsuche fehlgeschlagen. Erneut versuchen.", "A pesquisa falhou. Tenta novamente.", "A városkeresés sikertelen. Próbálja újra.", "La recherche a échoué. Réessayez.", "La búsqueda de ciudades falló. Inténtalo de nuevo.", /* weather_search_failed */
        "Could not start the search. Try again in a moment.", "Die Suche konnte nicht gestartet werden. Versuche es gleich noch einmal.", "Não foi possível iniciar a pesquisa. Tenta novamente dentro de instantes.", "A keresés nem indítható. Próbálja újra egy pillanat múlva.", "Impossible de lancer la recherche. Réessayez dans un instant.", "No se pudo iniciar la búsqueda. Inténtalo de nuevo en un momento.", /* weather_search_start_failed */
        "Connect to Wi-Fi to search for a city.", "Für die Stadtsuche mit Wi-Fi verbinden.", "Liga-te ao Wi-Fi para procurar uma cidade.", "A városkereséshez csatlakozzon Wi-Fi-hálózathoz.", "Connectez-vous au Wi-Fi pour rechercher une ville.", "Conéctate a una red Wi-Fi para buscar una ciudad.", /* weather_search_wifi */
        "Searching for cities…", "Städte werden gesucht…", "A procurar cidades…", "Városok keresése…", "Recherche de villes…", "Buscando ciudades…", /* weather_searching */
        "Select a matching city", "Passende Stadt auswählen", "Selecionar uma cidade correspondente", "Válasszon egy várost a találatok közül", "Sélectionner la ville correspondante", "Seleccionar una ciudad de la lista", /* weather_select_match */
        "Enter at least two characters.", "Gib mindestens zwei Zeichen ein.", "Introduz pelo menos dois caracteres.", "Adjon meg legalább két karaktert.", "Saisissez au moins deux caractères.", "Introduce al menos dos caracteres.", /* weather_short_query */
        "Snow", "Schnee", "Neve", "Hó", "Neige", "Nieve", /* weather_snow */
        "Snow showers", "Schneeschauer", "Aguaceiros de neve", "Hózáporok", "Averses de neige", "Chubascos de nieve", /* weather_snow_showers */
        "Thunderstorms", "Gewitter", "Trovoadas", "Zivatarok", "Orages", "Tormentas", /* weather_thunderstorms */
        "High %d°C  /  Low %d°C", "Höchstwert %d °C  /  Tiefstwert %d °C", "Máx. %d °C  /  Mín. %d °C", "Max. %d °C  /  Min. %d °C", "Max. %d °C  /  Min. %d °C", "Máx. %d °C  /  Mín. %d °C", /* weather_today_range */
        "Conditions unavailable", "Wetterdaten nicht verfügbar", "Condições indisponíveis", "Időjárási adatok nem érhetők el", "Conditions indisponibles", "Condiciones no disponibles", /* weather_unavailable */
        "Updating weather…", "Wetter wird aktualisiert…", "A atualizar a meteorologia…", "Időjárás frissítése…", "Météo en cours d’actualisation…", "Actualizando el tiempo…", /* weather_updating */
        "Please wait for the current request to finish.", "Warte, bis die aktuelle Anfrage abgeschlossen ist.", "Aguarda a conclusão do pedido atual.", "Várja meg az aktuális kérés befejezését.", "Attendez la fin de la requête en cours.", "Espera a que termine la solicitud actual.", /* weather_wait_request */
        "2.4 GHz Wi-Fi 6 through the ESP32-C6 wireless module.", "2,4-GHz-Wi-Fi 6 über das ESP32-C6-Funkmodul.", "Wi-Fi 6 a 2,4 GHz através do módulo sem fios ESP32-C6.", "2,4 GHz-es Wi-Fi 6 az ESP32-C6 vezeték nélküli modullal.", "Wi-Fi 6 à 2,4 GHz via le module sans fil ESP32-C6.", "Wi-Fi 6 de 2,4 GHz mediante el módulo inalámbrico ESP32-C6.", /* wifi_info */
        "Workbench tools", "Werkstattwerkzeuge", "Ferramentas de bancada", "Műhelyeszközök", "Outils d’atelier", "Herramientas de taller", /* workbench_tools */
        "Yellow", "Gelb", "Amarelo", "Sárga", "Jaune", "Amarillo", /* yellow */
    };
#endif

/**********************
 *  GLOBAL VARIABLES
 **********************/

/*--------------------
 *  Permanent screens
 *-------------------*/

/*----------------
 * Fonts
 *----------------*/

lv_font_t * font_inter_24;
extern lv_font_t font_inter_24_data;
lv_font_t * font_inter_36;
extern lv_font_t font_inter_36_data;
lv_font_t * font_inter_42;
extern lv_font_t font_inter_42_data;
lv_font_t * font_inter_96;
extern lv_font_t font_inter_96_data;
lv_font_t * font_inter_120;
extern lv_font_t font_inter_120_data;

/*----------------
 * Images
 *----------------*/

/* Targets: any */
const void * icon_camera = NULL;
extern const void * icon_camera_data;
const void * icon_alarm = NULL;
extern const void * icon_alarm_data;
const void * icon_battery = NULL;
extern const void * icon_battery_data;
const void * icon_dark_mode = NULL;
extern const void * icon_dark_mode_data;
const void * icon_window = NULL;
extern const void * icon_window_data;
const void * icon_back = NULL;
extern const void * icon_back_data;
const void * icon_screen_off = NULL;
extern const void * icon_screen_off_data;
const void * icon_airplane = NULL;
extern const void * icon_airplane_data;
const void * icon_rotation = NULL;
extern const void * icon_rotation_data;
const void * icon_wifi = NULL;
extern const void * icon_wifi_data;
const void * icon_settings = NULL;
extern const void * icon_settings_data;
const void * icon_brightness = NULL;
extern const void * icon_brightness_data;
const void * icon_app_settings = NULL;
extern const void * icon_app_settings_data;
const void * icon_app_alarms = NULL;
extern const void * icon_app_alarms_data;
const void * icon_app_calculator = NULL;
extern const void * icon_app_calculator_data;
const void * icon_app_calendar = NULL;
extern const void * icon_app_calendar_data;
const void * icon_app_clock = NULL;
extern const void * icon_app_clock_data;
const void * icon_app_contacts = NULL;
extern const void * icon_app_contacts_data;
const void * icon_app_files = NULL;
extern const void * icon_app_files_data;
const void * icon_app_message = NULL;
extern const void * icon_app_message_data;
const void * icon_app_music = NULL;
extern const void * icon_app_music_data;
const void * icon_app_phone = NULL;
extern const void * icon_app_phone_data;
const void * icon_app_photos = NULL;
extern const void * icon_app_photos_data;
const void * icon_app_radio = NULL;
extern const void * icon_app_radio_data;
const void * icon_app_recorder = NULL;
extern const void * icon_app_recorder_data;
const void * icon_app_stopwatch = NULL;
extern const void * icon_app_stopwatch_data;
const void * icon_app_store = NULL;
extern const void * icon_app_store_data;
const void * icon_app_timer = NULL;
extern const void * icon_app_timer_data;
const void * icon_app_weather = NULL;
extern const void * icon_app_weather_data;
const void * icon_app_sound = NULL;
extern const void * icon_app_sound_data;
const void * icon_app_level = NULL;
extern const void * icon_app_level_data;
const void * icon_settings_time = NULL;
extern const void * icon_settings_time_data;
const void * icon_settings_apps = NULL;
extern const void * icon_settings_apps_data;
const void * icon_settings_accounts = NULL;
extern const void * icon_settings_accounts_data;
const void * icon_settings_updates = NULL;
extern const void * icon_settings_updates_data;
const void * icon_settings_about = NULL;
extern const void * icon_settings_about_data;
const void * icon_settings_connectivity = NULL;
extern const void * icon_settings_connectivity_data;
const void * icon_settings_devices = NULL;
extern const void * icon_settings_devices_data;
const void * icon_settings_system = NULL;
extern const void * icon_settings_system_data;
const void * icon_settings_personalization = NULL;
extern const void * icon_settings_personalization_data;
const void * img_backpack_landscape = NULL;
extern const void * img_backpack_landscape_data;
const void * img_backpack_portrait = NULL;
extern const void * img_backpack_portrait_data;
const void * img_backpack_preview = NULL;
extern const void * img_backpack_preview_data;
const void * img_islands_landscape = NULL;
extern const void * img_islands_landscape_data;
const void * img_islands_portrait = NULL;
extern const void * img_islands_portrait_data;
const void * img_islands_preview = NULL;
extern const void * img_islands_preview_data;
const void * img_night_camp_landscape = NULL;
extern const void * img_night_camp_landscape_data;
const void * img_night_camp_portrait = NULL;
extern const void * img_night_camp_portrait_data;
const void * img_night_camp_preview = NULL;
extern const void * img_night_camp_preview_data;
const void * img_windows_10_dark_landscape = NULL;
extern const void * img_windows_10_dark_landscape_data;
const void * img_windows_10_dark_portrait = NULL;
extern const void * img_windows_10_dark_portrait_data;
const void * img_windows_10_dark_preview = NULL;
extern const void * img_windows_10_dark_preview_data;
const void * icon_lvgl = NULL;
extern const void * icon_lvgl_data;
const void * icon_bluetooth = NULL;
extern const void * icon_bluetooth_data;
const void * img_lvgl_preview = NULL;
extern const void * img_lvgl_preview_data;
const void * icon_arrow_left = NULL;
extern const void * icon_arrow_left_data;
const void * icon_arrow_right = NULL;
extern const void * icon_arrow_right_data;
const void * icon_minus_sign = NULL;
extern const void * icon_minus_sign_data;
const void * icon_plus_sign = NULL;
extern const void * icon_plus_sign_data;
const void * img_lvgl_landscape = NULL;
extern const void * img_lvgl_landscape_data;
const void * img_lvgl_portrait = NULL;
extern const void * img_lvgl_portrait_data;
const void * img_lvgl_logo_white = NULL;
extern const void * img_lvgl_logo_white_data;
const void * icon_lock = NULL;
extern const void * icon_lock_data;
const void * icon_backspace = NULL;
extern const void * icon_backspace_data;
const void * icon_charge = NULL;
extern const void * icon_charge_data;
const void * img_m5stack_128 = NULL;
extern const void * img_m5stack_128_data;
const void * icon_music_next = NULL;
extern const void * icon_music_next_data;
const void * icon_music_pause = NULL;
extern const void * icon_music_pause_data;
const void * icon_music_play = NULL;
extern const void * icon_music_play_data;
const void * icon_music_previous = NULL;
extern const void * icon_music_previous_data;
const void * icon_piano = NULL;
extern const void * icon_piano_data;
const void * icon_brainstorm = NULL;
extern const void * icon_brainstorm_data;
const void * icon_microchip = NULL;
extern const void * icon_microchip_data;
const void * icon_send = NULL;
extern const void * icon_send_data;
const void * img_m5stack_64 = NULL;
extern const void * img_m5stack_64_data;
const void * icon_notification = NULL;
extern const void * icon_notification_data;
const void * img_notification = NULL;
extern const void * img_notification_data;
const void * icon_espnow = NULL;
extern const void * icon_espnow_data;

/*----------------
 * Global styles
 *----------------*/

lv_style_t style_base_light;
lv_style_t style_base_grey;
lv_style_t style_base_dark;
lv_style_t style_text_light;
lv_style_t style_text_grey;
lv_style_t style_text_dark;
lv_style_t style_image_light;
lv_style_t style_image_grey;
lv_style_t style_image_dark;
lv_style_t style_landscape_right_pad;
lv_style_t style_portrait_bottom_pad;
lv_style_t style_top_pad;
lv_style_t style_obj_pressed;
lv_style_t style_icon_pressed;

/*----------------
 * Subjects
 *----------------*/

lv_subject_t * sb_placeholder_int;
lv_subject_t * sb_system_theme;
lv_subject_t * sb_system_orientation;
lv_subject_t * sb_system_auto_rotate;
lv_subject_t * sb_system_brightness;
lv_subject_t * sb_system_time;
lv_subject_t * sb_system_date;
lv_subject_t * sb_system_theme_color;
lv_subject_t * sb_home_tile_opa;
lv_subject_t * sb_home_tile_expand;
lv_subject_t * sb_system_pad_right;
lv_subject_t * sb_system_pad_bottom;
lv_subject_t * sb_navbar_opa;
lv_subject_t * sb_navbar_theme_color;
lv_subject_t * sb_navbar_follow_theme;
lv_subject_t * sb_navbar_visible;
lv_subject_t * sb_navbar_hideable;
lv_subject_t * sb_status_view_visible;
lv_subject_t * sb_lockscreen_visible;
lv_subject_t * sb_homescreen_wallpaper;
lv_subject_t * sb_lockscreen_wallpaper;
lv_subject_t * sb_battery_percent;
lv_subject_t * sb_battery_voltage_mv;
lv_subject_t * sb_battery_current_ma;
lv_subject_t * sb_battery_power_mw;
lv_subject_t * sb_battery_charge_state;
lv_subject_t * sb_battery_presence;
lv_subject_t * sb_battery_charge_enabled;
lv_subject_t * sb_screen_lock;
lv_subject_t * sb_preview_usb_host_power;
lv_subject_t * sb_system_wifi_enabled;
lv_subject_t * sb_system_espnow_enabled;
lv_subject_t * sb_wifi_connected;
lv_subject_t * sb_wifi_connected_name;
lv_subject_t * sb_preview_external_antenna;
lv_subject_t * sb_preview_show_system_apps;
lv_subject_t * sb_preview_automatic_time;
lv_subject_t * sb_preview_use_24_hour_time;
lv_subject_t * sb_preview_automatic_sync;
lv_subject_t * sb_preview_automatic_update_checks;
lv_subject_t * sb_sounds_lock;
lv_subject_t * sb_sounds_keyboard;
lv_subject_t * sb_wake_double_tap;
lv_subject_t * sb_screen_timeout;
lv_subject_t * sb_screen_charger_on;
lv_subject_t * sb_system_volume;
lv_subject_t * sb_system_time_offset;
lv_subject_t * sb_system_airplane;
lv_subject_t * sb_system_bluetooth;
lv_subject_t * sb_media_volume;
lv_subject_t * sb_media_artist;
lv_subject_t * sb_media_track;
lv_subject_t * sb_media_app;
lv_subject_t * sb_media_state;
lv_subject_t * sb_split_selection;
lv_subject_t * sb_notification_count;
lv_subject_t * sb_notification_sounds;
lv_subject_t * sb_notification_peek;

/**********************
 *      MACROS
 **********************/

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

void lumia_init_gen(const char * asset_path)
{

    /*----------------
     * Fonts
     *----------------*/

    /* Targets: any */

    #if LUMIA_CHECK_COMPILE_TARGET(LUMIA_TARGET_ALL)
    if (lumia_check_target(LUMIA_TARGET_ALL)) {
        if (!font_inter_24) {
            /* font_inter_24 */
            /* get font 'font_inter_24' from a C array */
            font_inter_24 = &font_inter_24_data;

        }
        if (!font_inter_36) {
            /* font_inter_36 */
            /* get font 'font_inter_36' from a C array */
            font_inter_36 = &font_inter_36_data;

        }
        if (!font_inter_42) {
            /* font_inter_42 */
            /* get font 'font_inter_42' from a C array */
            font_inter_42 = &font_inter_42_data;

        }
        if (!font_inter_96) {
            /* font_inter_96 */
            /* get font 'font_inter_96' from a C array */
            font_inter_96 = &font_inter_96_data;

        }
        if (!font_inter_120) {
            /* font_inter_120 */
            /* get font 'font_inter_120' from a C array */
            font_inter_120 = &font_inter_120_data;

        }
    }
    #endif

    /*----------------
     * Images
     *----------------*/

    /* Targets: any */
    #if LUMIA_CHECK_COMPILE_TARGET(LUMIA_TARGET_ALL)
    if (lumia_check_target(LUMIA_TARGET_ALL)) {
        /* icon_camera */
        if (!icon_camera) {
            icon_camera = &icon_camera_data;
        }
        /* icon_alarm */
        if (!icon_alarm) {
            icon_alarm = &icon_alarm_data;
        }
        /* icon_battery */
        if (!icon_battery) {
            icon_battery = &icon_battery_data;
        }
        /* icon_dark_mode */
        if (!icon_dark_mode) {
            icon_dark_mode = &icon_dark_mode_data;
        }
        /* icon_window */
        if (!icon_window) {
            icon_window = &icon_window_data;
        }
        /* icon_back */
        if (!icon_back) {
            icon_back = &icon_back_data;
        }
        /* icon_screen_off */
        if (!icon_screen_off) {
            icon_screen_off = &icon_screen_off_data;
        }
        /* icon_airplane */
        if (!icon_airplane) {
            icon_airplane = &icon_airplane_data;
        }
        /* icon_rotation */
        if (!icon_rotation) {
            icon_rotation = &icon_rotation_data;
        }
        /* icon_wifi */
        if (!icon_wifi) {
            icon_wifi = &icon_wifi_data;
        }
        /* icon_settings */
        if (!icon_settings) {
            icon_settings = &icon_settings_data;
        }
        /* icon_brightness */
        if (!icon_brightness) {
            icon_brightness = &icon_brightness_data;
        }
        /* icon_app_settings */
        if (!icon_app_settings) {
            icon_app_settings = &icon_app_settings_data;
        }
        /* icon_app_alarms */
        if (!icon_app_alarms) {
            icon_app_alarms = &icon_app_alarms_data;
        }
        /* icon_app_calculator */
        if (!icon_app_calculator) {
            icon_app_calculator = &icon_app_calculator_data;
        }
        /* icon_app_calendar */
        if (!icon_app_calendar) {
            icon_app_calendar = &icon_app_calendar_data;
        }
        /* icon_app_clock */
        if (!icon_app_clock) {
            icon_app_clock = &icon_app_clock_data;
        }
        /* icon_app_contacts */
        if (!icon_app_contacts) {
            icon_app_contacts = &icon_app_contacts_data;
        }
        /* icon_app_files */
        if (!icon_app_files) {
            icon_app_files = &icon_app_files_data;
        }
        /* icon_app_message */
        if (!icon_app_message) {
            icon_app_message = &icon_app_message_data;
        }
        /* icon_app_music */
        if (!icon_app_music) {
            icon_app_music = &icon_app_music_data;
        }
        /* icon_app_phone */
        if (!icon_app_phone) {
            icon_app_phone = &icon_app_phone_data;
        }
        /* icon_app_photos */
        if (!icon_app_photos) {
            icon_app_photos = &icon_app_photos_data;
        }
        /* icon_app_radio */
        if (!icon_app_radio) {
            icon_app_radio = &icon_app_radio_data;
        }
        /* icon_app_recorder */
        if (!icon_app_recorder) {
            icon_app_recorder = &icon_app_recorder_data;
        }
        /* icon_app_stopwatch */
        if (!icon_app_stopwatch) {
            icon_app_stopwatch = &icon_app_stopwatch_data;
        }
        /* icon_app_store */
        if (!icon_app_store) {
            icon_app_store = &icon_app_store_data;
        }
        /* icon_app_timer */
        if (!icon_app_timer) {
            icon_app_timer = &icon_app_timer_data;
        }
        /* icon_app_weather */
        if (!icon_app_weather) {
            icon_app_weather = &icon_app_weather_data;
        }
        /* icon_app_sound */
        if (!icon_app_sound) {
            icon_app_sound = &icon_app_sound_data;
        }
        /* icon_app_level */
        if (!icon_app_level) {
            icon_app_level = &icon_app_level_data;
        }
        /* icon_settings_time */
        if (!icon_settings_time) {
            icon_settings_time = &icon_settings_time_data;
        }
        /* icon_settings_apps */
        if (!icon_settings_apps) {
            icon_settings_apps = &icon_settings_apps_data;
        }
        /* icon_settings_accounts */
        if (!icon_settings_accounts) {
            icon_settings_accounts = &icon_settings_accounts_data;
        }
        /* icon_settings_updates */
        if (!icon_settings_updates) {
            icon_settings_updates = &icon_settings_updates_data;
        }
        /* icon_settings_about */
        if (!icon_settings_about) {
            icon_settings_about = &icon_settings_about_data;
        }
        /* icon_settings_connectivity */
        if (!icon_settings_connectivity) {
            icon_settings_connectivity = &icon_settings_connectivity_data;
        }
        /* icon_settings_devices */
        if (!icon_settings_devices) {
            icon_settings_devices = &icon_settings_devices_data;
        }
        /* icon_settings_system */
        if (!icon_settings_system) {
            icon_settings_system = &icon_settings_system_data;
        }
        /* icon_settings_personalization */
        if (!icon_settings_personalization) {
            icon_settings_personalization = &icon_settings_personalization_data;
        }
        /* img_backpack_landscape */
        if (!img_backpack_landscape) {
            img_backpack_landscape = &img_backpack_landscape_data;
        }
        /* img_backpack_portrait */
        if (!img_backpack_portrait) {
            img_backpack_portrait = &img_backpack_portrait_data;
        }
        /* img_backpack_preview */
        if (!img_backpack_preview) {
            img_backpack_preview = &img_backpack_preview_data;
        }
        /* img_islands_landscape */
        if (!img_islands_landscape) {
            img_islands_landscape = &img_islands_landscape_data;
        }
        /* img_islands_portrait */
        if (!img_islands_portrait) {
            img_islands_portrait = &img_islands_portrait_data;
        }
        /* img_islands_preview */
        if (!img_islands_preview) {
            img_islands_preview = &img_islands_preview_data;
        }
        /* img_night_camp_landscape */
        if (!img_night_camp_landscape) {
            img_night_camp_landscape = &img_night_camp_landscape_data;
        }
        /* img_night_camp_portrait */
        if (!img_night_camp_portrait) {
            img_night_camp_portrait = &img_night_camp_portrait_data;
        }
        /* img_night_camp_preview */
        if (!img_night_camp_preview) {
            img_night_camp_preview = &img_night_camp_preview_data;
        }
        /* img_windows_10_dark_landscape */
        if (!img_windows_10_dark_landscape) {
            img_windows_10_dark_landscape = &img_windows_10_dark_landscape_data;
        }
        /* img_windows_10_dark_portrait */
        if (!img_windows_10_dark_portrait) {
            img_windows_10_dark_portrait = &img_windows_10_dark_portrait_data;
        }
        /* img_windows_10_dark_preview */
        if (!img_windows_10_dark_preview) {
            img_windows_10_dark_preview = &img_windows_10_dark_preview_data;
        }
        /* icon_lvgl */
        if (!icon_lvgl) {
            icon_lvgl = &icon_lvgl_data;
        }
        /* icon_bluetooth */
        if (!icon_bluetooth) {
            icon_bluetooth = &icon_bluetooth_data;
        }
        /* img_lvgl_preview */
        if (!img_lvgl_preview) {
            img_lvgl_preview = &img_lvgl_preview_data;
        }
        /* icon_arrow_left */
        if (!icon_arrow_left) {
            icon_arrow_left = &icon_arrow_left_data;
        }
        /* icon_arrow_right */
        if (!icon_arrow_right) {
            icon_arrow_right = &icon_arrow_right_data;
        }
        /* icon_minus_sign */
        if (!icon_minus_sign) {
            icon_minus_sign = &icon_minus_sign_data;
        }
        /* icon_plus_sign */
        if (!icon_plus_sign) {
            icon_plus_sign = &icon_plus_sign_data;
        }
        /* img_lvgl_landscape */
        if (!img_lvgl_landscape) {
            img_lvgl_landscape = &img_lvgl_landscape_data;
        }
        /* img_lvgl_portrait */
        if (!img_lvgl_portrait) {
            img_lvgl_portrait = &img_lvgl_portrait_data;
        }
        /* img_lvgl_logo_white */
        if (!img_lvgl_logo_white) {
            img_lvgl_logo_white = &img_lvgl_logo_white_data;
        }
        /* icon_lock */
        if (!icon_lock) {
            icon_lock = &icon_lock_data;
        }
        /* icon_backspace */
        if (!icon_backspace) {
            icon_backspace = &icon_backspace_data;
        }
        /* icon_charge */
        if (!icon_charge) {
            icon_charge = &icon_charge_data;
        }
        /* img_m5stack_128 */
        if (!img_m5stack_128) {
            img_m5stack_128 = &img_m5stack_128_data;
        }
        /* icon_music_next */
        if (!icon_music_next) {
            icon_music_next = &icon_music_next_data;
        }
        /* icon_music_pause */
        if (!icon_music_pause) {
            icon_music_pause = &icon_music_pause_data;
        }
        /* icon_music_play */
        if (!icon_music_play) {
            icon_music_play = &icon_music_play_data;
        }
        /* icon_music_previous */
        if (!icon_music_previous) {
            icon_music_previous = &icon_music_previous_data;
        }
        /* icon_piano */
        if (!icon_piano) {
            icon_piano = &icon_piano_data;
        }
        /* icon_brainstorm */
        if (!icon_brainstorm) {
            icon_brainstorm = &icon_brainstorm_data;
        }
        /* icon_microchip */
        if (!icon_microchip) {
            icon_microchip = &icon_microchip_data;
        }
        /* icon_send */
        if (!icon_send) {
            icon_send = &icon_send_data;
        }
        /* img_m5stack_64 */
        if (!img_m5stack_64) {
            img_m5stack_64 = &img_m5stack_64_data;
        }
        /* icon_notification */
        if (!icon_notification) {
            icon_notification = &icon_notification_data;
        }
        /* img_notification */
        if (!img_notification) {
            img_notification = &img_notification_data;
        }
        /* icon_espnow */
        if (!icon_espnow) {
            icon_espnow = &icon_espnow_data;
        }
    }
    #endif

    /*----------------
     * Global styles
     *----------------*/

    static bool style_inited = false;

    if (!style_inited) {
        /*Init all styles*/
        lv_style_init(&style_base_light);
        lv_style_init(&style_base_grey);
        lv_style_init(&style_base_dark);
        lv_style_init(&style_text_light);
        lv_style_init(&style_text_grey);
        lv_style_init(&style_text_dark);
        lv_style_init(&style_image_light);
        lv_style_init(&style_image_grey);
        lv_style_init(&style_image_dark);
        lv_style_init(&style_landscape_right_pad);
        lv_style_init(&style_portrait_bottom_pad);
        lv_style_init(&style_top_pad);
        lv_style_init(&style_obj_pressed);
        lv_style_init(&style_icon_pressed);

        lv_style_set_bg_color(&style_base_light, lv_color_hex(0xffffff));
        lv_style_set_text_color(&style_base_light, lv_color_hex(0x000000));
        lv_style_set_border_color(&style_base_light, lv_color_hex(0x000000));
        lv_style_set_bg_color(&style_base_grey, lv_color_hex(0xa9a9a9));
        lv_style_set_text_color(&style_base_grey, lv_color_hex(0x000000));
        lv_style_set_border_color(&style_base_grey, lv_color_hex(0x808080));
        lv_style_set_bg_color(&style_base_dark, lv_color_hex(0x000000));
        lv_style_set_text_color(&style_base_dark, lv_color_hex(0xffffff));
        lv_style_set_border_color(&style_base_dark, lv_color_hex(0xffffff));
        lv_style_set_text_color(&style_text_light, lv_color_hex(0x000000));
        lv_style_set_text_color(&style_text_grey, lv_color_hex(0x727272));
        lv_style_set_text_color(&style_text_dark, lv_color_hex(0xffffff));
        lv_style_set_image_recolor(&style_image_light, lv_color_hex(0x000000));
        lv_style_set_image_recolor_opa(&style_image_light, 255);
        lv_style_set_image_recolor(&style_image_grey, lv_color_hex(0x727272));
        lv_style_set_image_recolor_opa(&style_image_grey, 255);
        lv_style_set_image_recolor(&style_image_dark, lv_color_hex(0xffffff));
        lv_style_set_image_recolor_opa(&style_image_dark, 255);
        lv_style_set_pad_right(&style_landscape_right_pad, 100);
        lv_style_set_pad_bottom(&style_portrait_bottom_pad, 100);
        lv_style_set_pad_top(&style_top_pad, 100);
        lv_style_set_bg_opa(&style_obj_pressed, 150);
        lv_style_set_bg_color(&style_icon_pressed, lv_color_hex(0xffffff));
        lv_style_set_bg_opa(&style_icon_pressed, 0);
        lv_style_set_image_recolor(&style_icon_pressed, lv_color_hex(0xa0a0a0));
        lv_style_set_image_recolor_opa(&style_icon_pressed, 200);

        style_inited = true;
    }

    /*----------------
     * Subjects
     *----------------*/
    sb_placeholder_int = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_int(sb_placeholder_int, 0);
    sb_system_theme = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_min_value_int(sb_system_theme, 0);
    lv_subject_set_max_value_int(sb_system_theme, 1);
    lv_subject_set_int(sb_system_theme, 1);
    sb_system_orientation = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_min_value_int(sb_system_orientation, 0);
    lv_subject_set_max_value_int(sb_system_orientation, 1);
    lv_subject_set_int(sb_system_orientation, 0);
    sb_system_auto_rotate = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_min_value_int(sb_system_auto_rotate, 0);
    lv_subject_set_max_value_int(sb_system_auto_rotate, 1);
    lv_subject_set_int(sb_system_auto_rotate, 0);
    sb_system_brightness = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_min_value_int(sb_system_brightness, 1);
    lv_subject_set_max_value_int(sb_system_brightness, 100);
    lv_subject_set_int(sb_system_brightness, 70);
    static char sb_system_time_buf[UI_SUBJECT_STRING_LENGTH];
    static char sb_system_time_prev_buf[UI_SUBJECT_STRING_LENGTH];
    sb_system_time = lv_subject_create(LV_SUBJECT_TYPE_STRING);
    lv_subject_set_string_buffer_static(sb_system_time, sb_system_time_buf, sb_system_time_prev_buf, UI_SUBJECT_STRING_LENGTH);
    lv_subject_set_string(sb_system_time, "14:36");
    static char sb_system_date_buf[UI_SUBJECT_STRING_LENGTH];
    static char sb_system_date_prev_buf[UI_SUBJECT_STRING_LENGTH];
    sb_system_date = lv_subject_create(LV_SUBJECT_TYPE_STRING);
    lv_subject_set_string_buffer_static(sb_system_date, sb_system_date_buf, sb_system_date_prev_buf, UI_SUBJECT_STRING_LENGTH);
    lv_subject_set_string(sb_system_date, "Sunday, November 29");
    sb_system_theme_color = lv_subject_create(LV_SUBJECT_TYPE_COLOR);
    lv_subject_set_color(sb_system_theme_color, lv_color_hex(0x0050ef));
    sb_home_tile_opa = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_min_value_int(sb_home_tile_opa, 0);
    lv_subject_set_max_value_int(sb_home_tile_opa, 255);
    lv_subject_set_int(sb_home_tile_opa, 255);
    sb_home_tile_expand = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_min_value_int(sb_home_tile_expand, 0);
    lv_subject_set_max_value_int(sb_home_tile_expand, 1);
    lv_subject_set_int(sb_home_tile_expand, 0);
    sb_system_pad_right = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_min_value_int(sb_system_pad_right, 0);
    lv_subject_set_max_value_int(sb_system_pad_right, 1);
    lv_subject_set_int(sb_system_pad_right, 0);
    sb_system_pad_bottom = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_min_value_int(sb_system_pad_bottom, 0);
    lv_subject_set_max_value_int(sb_system_pad_bottom, 1);
    lv_subject_set_int(sb_system_pad_bottom, 1);
    sb_navbar_opa = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_min_value_int(sb_navbar_opa, 20);
    lv_subject_set_max_value_int(sb_navbar_opa, 255);
    lv_subject_set_int(sb_navbar_opa, 255);
    sb_navbar_theme_color = lv_subject_create(LV_SUBJECT_TYPE_COLOR);
    lv_subject_set_color(sb_navbar_theme_color, lv_color_hex(0x000000));
    sb_navbar_follow_theme = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_int(sb_navbar_follow_theme, 0);
    sb_navbar_visible = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_min_value_int(sb_navbar_visible, 0);
    lv_subject_set_max_value_int(sb_navbar_visible, 1);
    lv_subject_set_int(sb_navbar_visible, 0);
    sb_navbar_hideable = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_min_value_int(sb_navbar_hideable, 0);
    lv_subject_set_max_value_int(sb_navbar_hideable, 1);
    lv_subject_set_int(sb_navbar_hideable, 1);
    sb_status_view_visible = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_min_value_int(sb_status_view_visible, 0);
    lv_subject_set_max_value_int(sb_status_view_visible, 1);
    lv_subject_set_int(sb_status_view_visible, 0);
    sb_lockscreen_visible = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_min_value_int(sb_lockscreen_visible, 0);
    lv_subject_set_max_value_int(sb_lockscreen_visible, 1);
    lv_subject_set_int(sb_lockscreen_visible, 1);
    sb_homescreen_wallpaper = lv_subject_create(LV_SUBJECT_TYPE_POINTER);
    lv_subject_set_pointer(sb_homescreen_wallpaper, (void *)img_lvgl_portrait);
    sb_lockscreen_wallpaper = lv_subject_create(LV_SUBJECT_TYPE_POINTER);
    lv_subject_set_pointer(sb_lockscreen_wallpaper, (void *)img_lvgl_portrait);
    sb_battery_percent = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_min_value_int(sb_battery_percent, 0);
    lv_subject_set_max_value_int(sb_battery_percent, 100);
    lv_subject_set_int(sb_battery_percent, 0);
    sb_battery_voltage_mv = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_int(sb_battery_voltage_mv, 0);
    sb_battery_current_ma = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_int(sb_battery_current_ma, 0);
    sb_battery_power_mw = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_int(sb_battery_power_mw, 0);
    sb_battery_charge_state = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_int(sb_battery_charge_state, 0);
    sb_battery_presence = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_int(sb_battery_presence, 0);
    sb_battery_charge_enabled = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_int(sb_battery_charge_enabled, 0);
    sb_screen_lock = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_int(sb_screen_lock, 0);
    sb_preview_usb_host_power = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_min_value_int(sb_preview_usb_host_power, 0);
    lv_subject_set_max_value_int(sb_preview_usb_host_power, 1);
    lv_subject_set_int(sb_preview_usb_host_power, 1);
    sb_system_wifi_enabled = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_min_value_int(sb_system_wifi_enabled, 0);
    lv_subject_set_max_value_int(sb_system_wifi_enabled, 1);
    lv_subject_set_int(sb_system_wifi_enabled, 0);
    sb_system_espnow_enabled = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_min_value_int(sb_system_espnow_enabled, 0);
    lv_subject_set_max_value_int(sb_system_espnow_enabled, 1);
    lv_subject_set_int(sb_system_espnow_enabled, 0);
    sb_wifi_connected = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_min_value_int(sb_wifi_connected, 0);
    lv_subject_set_max_value_int(sb_wifi_connected, 1);
    lv_subject_set_int(sb_wifi_connected, 0);
    static char sb_wifi_connected_name_buf[UI_SUBJECT_STRING_LENGTH];
    static char sb_wifi_connected_name_prev_buf[UI_SUBJECT_STRING_LENGTH];
    sb_wifi_connected_name = lv_subject_create(LV_SUBJECT_TYPE_STRING);
    lv_subject_set_string_buffer_static(sb_wifi_connected_name, sb_wifi_connected_name_buf, sb_wifi_connected_name_prev_buf, UI_SUBJECT_STRING_LENGTH);
    lv_subject_set_string(sb_wifi_connected_name, "GitHub-2.4G");
    sb_preview_external_antenna = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_min_value_int(sb_preview_external_antenna, 0);
    lv_subject_set_max_value_int(sb_preview_external_antenna, 1);
    lv_subject_set_int(sb_preview_external_antenna, 0);
    sb_preview_show_system_apps = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_min_value_int(sb_preview_show_system_apps, 0);
    lv_subject_set_max_value_int(sb_preview_show_system_apps, 1);
    lv_subject_set_int(sb_preview_show_system_apps, 1);
    sb_preview_automatic_time = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_min_value_int(sb_preview_automatic_time, 0);
    lv_subject_set_max_value_int(sb_preview_automatic_time, 1);
    lv_subject_set_int(sb_preview_automatic_time, 0);
    sb_preview_use_24_hour_time = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_min_value_int(sb_preview_use_24_hour_time, 0);
    lv_subject_set_max_value_int(sb_preview_use_24_hour_time, 1);
    lv_subject_set_int(sb_preview_use_24_hour_time, 1);
    sb_preview_automatic_sync = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_min_value_int(sb_preview_automatic_sync, 0);
    lv_subject_set_max_value_int(sb_preview_automatic_sync, 1);
    lv_subject_set_int(sb_preview_automatic_sync, 0);
    sb_preview_automatic_update_checks = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_min_value_int(sb_preview_automatic_update_checks, 0);
    lv_subject_set_max_value_int(sb_preview_automatic_update_checks, 1);
    lv_subject_set_int(sb_preview_automatic_update_checks, 0);
    sb_sounds_lock = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_min_value_int(sb_sounds_lock, 0);
    lv_subject_set_max_value_int(sb_sounds_lock, 1);
    lv_subject_set_int(sb_sounds_lock, 0);
    sb_sounds_keyboard = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_min_value_int(sb_sounds_keyboard, 0);
    lv_subject_set_max_value_int(sb_sounds_keyboard, 1);
    lv_subject_set_int(sb_sounds_keyboard, 0);
    sb_wake_double_tap = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_min_value_int(sb_wake_double_tap, 0);
    lv_subject_set_max_value_int(sb_wake_double_tap, 1);
    lv_subject_set_int(sb_wake_double_tap, 0);
    sb_screen_timeout = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_min_value_int(sb_screen_timeout, 0);
    lv_subject_set_max_value_int(sb_screen_timeout, 3);
    lv_subject_set_int(sb_screen_timeout, 0);
    sb_screen_charger_on = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_min_value_int(sb_screen_charger_on, 0);
    lv_subject_set_max_value_int(sb_screen_charger_on, 1);
    lv_subject_set_int(sb_screen_charger_on, 0);
    sb_system_volume = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_min_value_int(sb_system_volume, 0);
    lv_subject_set_max_value_int(sb_system_volume, 1);
    lv_subject_set_int(sb_system_volume, 0);
    sb_system_time_offset = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_int(sb_system_time_offset, 0);
    sb_system_airplane = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_min_value_int(sb_system_airplane, 0);
    lv_subject_set_max_value_int(sb_system_airplane, 1);
    lv_subject_set_int(sb_system_airplane, 0);
    sb_system_bluetooth = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_min_value_int(sb_system_bluetooth, 0);
    lv_subject_set_max_value_int(sb_system_bluetooth, 1);
    lv_subject_set_int(sb_system_bluetooth, 1);
    sb_media_volume = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_min_value_int(sb_media_volume, 0);
    lv_subject_set_max_value_int(sb_media_volume, 100);
    lv_subject_set_int(sb_media_volume, 50);
    static char sb_media_artist_buf[UI_SUBJECT_STRING_LENGTH];
    static char sb_media_artist_prev_buf[UI_SUBJECT_STRING_LENGTH];
    sb_media_artist = lv_subject_create(LV_SUBJECT_TYPE_STRING);
    lv_subject_set_string_buffer_static(sb_media_artist, sb_media_artist_buf, sb_media_artist_prev_buf, UI_SUBJECT_STRING_LENGTH);
    lv_subject_set_string(sb_media_artist, "Taylor Swift");
    static char sb_media_track_buf[UI_SUBJECT_STRING_LENGTH];
    static char sb_media_track_prev_buf[UI_SUBJECT_STRING_LENGTH];
    sb_media_track = lv_subject_create(LV_SUBJECT_TYPE_STRING);
    lv_subject_set_string_buffer_static(sb_media_track, sb_media_track_buf, sb_media_track_prev_buf, UI_SUBJECT_STRING_LENGTH);
    lv_subject_set_string(sb_media_track, "marjorie");
    static char sb_media_app_buf[UI_SUBJECT_STRING_LENGTH];
    static char sb_media_app_prev_buf[UI_SUBJECT_STRING_LENGTH];
    sb_media_app = lv_subject_create(LV_SUBJECT_TYPE_STRING);
    lv_subject_set_string_buffer_static(sb_media_app, sb_media_app_buf, sb_media_app_prev_buf, UI_SUBJECT_STRING_LENGTH);
    lv_subject_set_string(sb_media_app, "Music");
    sb_media_state = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_min_value_int(sb_media_state, 0);
    lv_subject_set_max_value_int(sb_media_state, 2);
    lv_subject_set_int(sb_media_state, 1);
    sb_split_selection = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_int(sb_split_selection, 0);
    sb_notification_count = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_int(sb_notification_count, 0);
    sb_notification_sounds = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_min_value_int(sb_notification_sounds, 0);
    lv_subject_set_max_value_int(sb_notification_sounds, 1);
    lv_subject_set_int(sb_notification_sounds, 0);
    sb_notification_peek = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_min_value_int(sb_notification_peek, 0);
    lv_subject_set_max_value_int(sb_notification_peek, 1);
    lv_subject_set_int(sb_notification_peek, 0);

    /*----------------
     * Translations
     *----------------*/

    #ifndef LV_EDITOR_PREVIEW
        lv_translation_add_static(translation_languages, translation_tags, translation_texts);
        lv_translation_set_language(translation_languages[0]);
    #endif

#if defined(LV_USE_XML) && LV_USE_XML
    /* Register widgets */
    wd_keyboard_register();

    /* Check all fonts / default if needed. This prevents fonts that are used in one target but
       defined in another from causing assertion failures during rendering of the Preview. */
    check_font(&font_inter_24, "font_inter_24");
    check_font(&font_inter_36, "font_inter_36");
    check_font(&font_inter_42, "font_inter_42");
    check_font(&font_inter_96, "font_inter_96");
    check_font(&font_inter_120, "font_inter_120");

    /* Register fonts */
    lv_xml_register_font(NULL, "font_inter_24", font_inter_24);
    lv_xml_register_font(NULL, "font_inter_36", font_inter_36);
    lv_xml_register_font(NULL, "font_inter_42", font_inter_42);
    lv_xml_register_font(NULL, "font_inter_96", font_inter_96);
    lv_xml_register_font(NULL, "font_inter_120", font_inter_120);

    /* Register subjects */
    lv_xml_register_subject(NULL, "sb_placeholder_int", sb_placeholder_int);
    lv_xml_register_subject(NULL, "sb_system_theme", sb_system_theme);
    lv_xml_register_subject(NULL, "sb_system_orientation", sb_system_orientation);
    lv_xml_register_subject(NULL, "sb_system_auto_rotate", sb_system_auto_rotate);
    lv_xml_register_subject(NULL, "sb_system_brightness", sb_system_brightness);
    lv_xml_register_subject(NULL, "sb_system_time", sb_system_time);
    lv_xml_register_subject(NULL, "sb_system_date", sb_system_date);
    lv_xml_register_subject(NULL, "sb_system_theme_color", sb_system_theme_color);
    lv_xml_register_subject(NULL, "sb_home_tile_opa", sb_home_tile_opa);
    lv_xml_register_subject(NULL, "sb_home_tile_expand", sb_home_tile_expand);
    lv_xml_register_subject(NULL, "sb_system_pad_right", sb_system_pad_right);
    lv_xml_register_subject(NULL, "sb_system_pad_bottom", sb_system_pad_bottom);
    lv_xml_register_subject(NULL, "sb_navbar_opa", sb_navbar_opa);
    lv_xml_register_subject(NULL, "sb_navbar_theme_color", sb_navbar_theme_color);
    lv_xml_register_subject(NULL, "sb_navbar_follow_theme", sb_navbar_follow_theme);
    lv_xml_register_subject(NULL, "sb_navbar_visible", sb_navbar_visible);
    lv_xml_register_subject(NULL, "sb_navbar_hideable", sb_navbar_hideable);
    lv_xml_register_subject(NULL, "sb_status_view_visible", sb_status_view_visible);
    lv_xml_register_subject(NULL, "sb_lockscreen_visible", sb_lockscreen_visible);
    lv_xml_register_subject(NULL, "sb_homescreen_wallpaper", sb_homescreen_wallpaper);
    lv_xml_register_subject(NULL, "sb_lockscreen_wallpaper", sb_lockscreen_wallpaper);
    lv_xml_register_subject(NULL, "sb_battery_percent", sb_battery_percent);
    lv_xml_register_subject(NULL, "sb_battery_voltage_mv", sb_battery_voltage_mv);
    lv_xml_register_subject(NULL, "sb_battery_current_ma", sb_battery_current_ma);
    lv_xml_register_subject(NULL, "sb_battery_power_mw", sb_battery_power_mw);
    lv_xml_register_subject(NULL, "sb_battery_charge_state", sb_battery_charge_state);
    lv_xml_register_subject(NULL, "sb_battery_presence", sb_battery_presence);
    lv_xml_register_subject(NULL, "sb_battery_charge_enabled", sb_battery_charge_enabled);
    lv_xml_register_subject(NULL, "sb_screen_lock", sb_screen_lock);
    lv_xml_register_subject(NULL, "sb_preview_usb_host_power", sb_preview_usb_host_power);
    lv_xml_register_subject(NULL, "sb_system_wifi_enabled", sb_system_wifi_enabled);
    lv_xml_register_subject(NULL, "sb_system_espnow_enabled", sb_system_espnow_enabled);
    lv_xml_register_subject(NULL, "sb_wifi_connected", sb_wifi_connected);
    lv_xml_register_subject(NULL, "sb_wifi_connected_name", sb_wifi_connected_name);
    lv_xml_register_subject(NULL, "sb_preview_external_antenna", sb_preview_external_antenna);
    lv_xml_register_subject(NULL, "sb_preview_show_system_apps", sb_preview_show_system_apps);
    lv_xml_register_subject(NULL, "sb_preview_automatic_time", sb_preview_automatic_time);
    lv_xml_register_subject(NULL, "sb_preview_use_24_hour_time", sb_preview_use_24_hour_time);
    lv_xml_register_subject(NULL, "sb_preview_automatic_sync", sb_preview_automatic_sync);
    lv_xml_register_subject(NULL, "sb_preview_automatic_update_checks", sb_preview_automatic_update_checks);
    lv_xml_register_subject(NULL, "sb_sounds_lock", sb_sounds_lock);
    lv_xml_register_subject(NULL, "sb_sounds_keyboard", sb_sounds_keyboard);
    lv_xml_register_subject(NULL, "sb_wake_double_tap", sb_wake_double_tap);
    lv_xml_register_subject(NULL, "sb_screen_timeout", sb_screen_timeout);
    lv_xml_register_subject(NULL, "sb_screen_charger_on", sb_screen_charger_on);
    lv_xml_register_subject(NULL, "sb_system_volume", sb_system_volume);
    lv_xml_register_subject(NULL, "sb_system_time_offset", sb_system_time_offset);
    lv_xml_register_subject(NULL, "sb_system_airplane", sb_system_airplane);
    lv_xml_register_subject(NULL, "sb_system_bluetooth", sb_system_bluetooth);
    lv_xml_register_subject(NULL, "sb_media_volume", sb_media_volume);
    lv_xml_register_subject(NULL, "sb_media_artist", sb_media_artist);
    lv_xml_register_subject(NULL, "sb_media_track", sb_media_track);
    lv_xml_register_subject(NULL, "sb_media_app", sb_media_app);
    lv_xml_register_subject(NULL, "sb_media_state", sb_media_state);
    lv_xml_register_subject(NULL, "sb_split_selection", sb_split_selection);
    lv_xml_register_subject(NULL, "sb_notification_count", sb_notification_count);
    lv_xml_register_subject(NULL, "sb_notification_sounds", sb_notification_sounds);
    lv_xml_register_subject(NULL, "sb_notification_peek", sb_notification_peek);

    /* Register callbacks */
    lv_xml_register_event_cb(NULL, "theme_color_event_cb", theme_color_event_cb);
    lv_xml_register_event_cb(NULL, "wp_button_events_cb", wp_button_events_cb);
    lv_xml_register_event_cb(NULL, "wp_textarea_event_cb", wp_textarea_event_cb);
    lv_xml_register_event_cb(NULL, "app_launch_event_cb", app_launch_event_cb);
    lv_xml_register_event_cb(NULL, "settings_view_event_cb", settings_view_event_cb);
    lv_xml_register_event_cb(NULL, "action_settings_event_cb", action_settings_event_cb);
    lv_xml_register_event_cb(NULL, "on_home_screen_cb", on_home_screen_cb);

    /* Register easing callbacks */

    /* Register images */
    lv_xml_register_image(NULL, "icon_camera", icon_camera);
    lv_xml_register_image(NULL, "icon_alarm", icon_alarm);
    lv_xml_register_image(NULL, "icon_battery", icon_battery);
    lv_xml_register_image(NULL, "icon_dark_mode", icon_dark_mode);
    lv_xml_register_image(NULL, "icon_window", icon_window);
    lv_xml_register_image(NULL, "icon_back", icon_back);
    lv_xml_register_image(NULL, "icon_screen_off", icon_screen_off);
    lv_xml_register_image(NULL, "icon_airplane", icon_airplane);
    lv_xml_register_image(NULL, "icon_rotation", icon_rotation);
    lv_xml_register_image(NULL, "icon_wifi", icon_wifi);
    lv_xml_register_image(NULL, "icon_settings", icon_settings);
    lv_xml_register_image(NULL, "icon_brightness", icon_brightness);
    lv_xml_register_image(NULL, "icon_app_settings", icon_app_settings);
    lv_xml_register_image(NULL, "icon_app_alarms", icon_app_alarms);
    lv_xml_register_image(NULL, "icon_app_calculator", icon_app_calculator);
    lv_xml_register_image(NULL, "icon_app_calendar", icon_app_calendar);
    lv_xml_register_image(NULL, "icon_app_clock", icon_app_clock);
    lv_xml_register_image(NULL, "icon_app_contacts", icon_app_contacts);
    lv_xml_register_image(NULL, "icon_app_files", icon_app_files);
    lv_xml_register_image(NULL, "icon_app_message", icon_app_message);
    lv_xml_register_image(NULL, "icon_app_music", icon_app_music);
    lv_xml_register_image(NULL, "icon_app_phone", icon_app_phone);
    lv_xml_register_image(NULL, "icon_app_photos", icon_app_photos);
    lv_xml_register_image(NULL, "icon_app_radio", icon_app_radio);
    lv_xml_register_image(NULL, "icon_app_recorder", icon_app_recorder);
    lv_xml_register_image(NULL, "icon_app_stopwatch", icon_app_stopwatch);
    lv_xml_register_image(NULL, "icon_app_store", icon_app_store);
    lv_xml_register_image(NULL, "icon_app_timer", icon_app_timer);
    lv_xml_register_image(NULL, "icon_app_weather", icon_app_weather);
    lv_xml_register_image(NULL, "icon_app_sound", icon_app_sound);
    lv_xml_register_image(NULL, "icon_app_level", icon_app_level);
    lv_xml_register_image(NULL, "icon_settings_time", icon_settings_time);
    lv_xml_register_image(NULL, "icon_settings_apps", icon_settings_apps);
    lv_xml_register_image(NULL, "icon_settings_accounts", icon_settings_accounts);
    lv_xml_register_image(NULL, "icon_settings_updates", icon_settings_updates);
    lv_xml_register_image(NULL, "icon_settings_about", icon_settings_about);
    lv_xml_register_image(NULL, "icon_settings_connectivity", icon_settings_connectivity);
    lv_xml_register_image(NULL, "icon_settings_devices", icon_settings_devices);
    lv_xml_register_image(NULL, "icon_settings_system", icon_settings_system);
    lv_xml_register_image(NULL, "icon_settings_personalization", icon_settings_personalization);
    lv_xml_register_image(NULL, "img_backpack_landscape", img_backpack_landscape);
    lv_xml_register_image(NULL, "img_backpack_portrait", img_backpack_portrait);
    lv_xml_register_image(NULL, "img_backpack_preview", img_backpack_preview);
    lv_xml_register_image(NULL, "img_islands_landscape", img_islands_landscape);
    lv_xml_register_image(NULL, "img_islands_portrait", img_islands_portrait);
    lv_xml_register_image(NULL, "img_islands_preview", img_islands_preview);
    lv_xml_register_image(NULL, "img_night_camp_landscape", img_night_camp_landscape);
    lv_xml_register_image(NULL, "img_night_camp_portrait", img_night_camp_portrait);
    lv_xml_register_image(NULL, "img_night_camp_preview", img_night_camp_preview);
    lv_xml_register_image(NULL, "img_windows_10_dark_landscape", img_windows_10_dark_landscape);
    lv_xml_register_image(NULL, "img_windows_10_dark_portrait", img_windows_10_dark_portrait);
    lv_xml_register_image(NULL, "img_windows_10_dark_preview", img_windows_10_dark_preview);
    lv_xml_register_image(NULL, "icon_lvgl", icon_lvgl);
    lv_xml_register_image(NULL, "icon_bluetooth", icon_bluetooth);
    lv_xml_register_image(NULL, "img_lvgl_preview", img_lvgl_preview);
    lv_xml_register_image(NULL, "icon_arrow_left", icon_arrow_left);
    lv_xml_register_image(NULL, "icon_arrow_right", icon_arrow_right);
    lv_xml_register_image(NULL, "icon_minus_sign", icon_minus_sign);
    lv_xml_register_image(NULL, "icon_plus_sign", icon_plus_sign);
    lv_xml_register_image(NULL, "img_lvgl_landscape", img_lvgl_landscape);
    lv_xml_register_image(NULL, "img_lvgl_portrait", img_lvgl_portrait);
    lv_xml_register_image(NULL, "img_lvgl_logo_white", img_lvgl_logo_white);
    lv_xml_register_image(NULL, "icon_lock", icon_lock);
    lv_xml_register_image(NULL, "icon_backspace", icon_backspace);
    lv_xml_register_image(NULL, "icon_charge", icon_charge);
    lv_xml_register_image(NULL, "img_m5stack_128", img_m5stack_128);
    lv_xml_register_image(NULL, "icon_music_next", icon_music_next);
    lv_xml_register_image(NULL, "icon_music_pause", icon_music_pause);
    lv_xml_register_image(NULL, "icon_music_play", icon_music_play);
    lv_xml_register_image(NULL, "icon_music_previous", icon_music_previous);
    lv_xml_register_image(NULL, "icon_piano", icon_piano);
    lv_xml_register_image(NULL, "icon_brainstorm", icon_brainstorm);
    lv_xml_register_image(NULL, "icon_microchip", icon_microchip);
    lv_xml_register_image(NULL, "icon_send", icon_send);
    lv_xml_register_image(NULL, "img_m5stack_64", img_m5stack_64);
    lv_xml_register_image(NULL, "icon_notification", icon_notification);
    lv_xml_register_image(NULL, "img_notification", img_notification);
    lv_xml_register_image(NULL, "icon_espnow", icon_espnow);
#endif

#if !defined(LV_USE_XML) || LV_USE_XML == 0
    /*--------------------
     *  Permanent screens
     *-------------------*/
    /* If XML is enabled it's assumed that the permanent screens are created
     * manually from XML using lv_xml_create() */
#endif
}

void lumia_set_target(uint32_t target)
{
    lumia_target = target;
}

uint32_t lumia_get_target(void)
{
    return lumia_target;
}

bool lumia_check_target(uint32_t target)
{
    return (lumia_target & target) ? true : false;
}

/* Callbacks */
#if defined(LV_EDITOR_PREVIEW)
void __attribute__((weak)) theme_color_event_cb(lv_event_t * e)
{
    LV_UNUSED(e);
    LV_LOG("theme_color_event_cb was called\n");
}
void __attribute__((weak)) wp_button_events_cb(lv_event_t * e)
{
    LV_UNUSED(e);
    LV_LOG("wp_button_events_cb was called\n");
}
void __attribute__((weak)) wp_textarea_event_cb(lv_event_t * e)
{
    LV_UNUSED(e);
    LV_LOG("wp_textarea_event_cb was called\n");
}
void __attribute__((weak)) app_launch_event_cb(lv_event_t * e)
{
    LV_UNUSED(e);
    LV_LOG("app_launch_event_cb was called\n");
}
void __attribute__((weak)) settings_view_event_cb(lv_event_t * e)
{
    LV_UNUSED(e);
    LV_LOG("settings_view_event_cb was called\n");
}
void __attribute__((weak)) action_settings_event_cb(lv_event_t * e)
{
    LV_UNUSED(e);
    LV_LOG("action_settings_event_cb was called\n");
}
void __attribute__((weak)) on_home_screen_cb(lv_event_t * e)
{
    LV_UNUSED(e);
    LV_LOG("on_home_screen_cb was called\n");
}
#endif

/**********************
 *   STATIC FUNCTIONS
 **********************/

static void check_font(lv_font_t ** font, const char * name)
{
    if (!(*font)) {
        *font = (lv_font_t *)LV_FONT_DEFAULT;
        LV_LOG_WARN("font `%s` was not set. Using `LV_FONT_DEFAULT` instead", name);
    }
}