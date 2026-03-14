#include "views/ViewFactory.hpp"

#include "views/PlaceholderView.hpp"

namespace app::views {

std::unique_ptr<BaseView> ViewFactory::create(navigation::Route route) {
    using navigation::Route;

    switch (route) {
    case Route::Home:
        return std::make_unique<PlaceholderView>(
            "Inicio",
            "Panel principal",
            "Acceso rapido a herramientas tecnicas y resumen general del dispositivo de investigacion.");
    case Route::IotOverview:
        return std::make_unique<PlaceholderView>(
            "IoT - Resumen",
            "Categoria IoT",
            "Vista central para consolidar diagnostico, dispositivos detectados y estado operativo IoT.");
    case Route::IotSnifferPlaceholder:
        return std::make_unique<PlaceholderView>(
            "IoT - Sniffer",
            "Modulo futuro (placeholder)",
            "Espacio reservado para sniffer IoT academico/defensivo en entornos autorizados. Sin logica activa en esta etapa.");
    case Route::IotProtocolAnalyzer:
        return std::make_unique<PlaceholderView>(
            "IoT - Analizador de protocolos",
            "Placeholder funcional",
            "Aqui se integrara analisis estructurado de tramas y metadatos de protocolos IoT.");
    case Route::IotSavedCaptures:
        return std::make_unique<PlaceholderView>(
            "IoT - Capturas guardadas",
            "Placeholder funcional",
            "Repositorio visual de sesiones y evidencias tecnicas para investigacion academica.");
    case Route::IotSettings:
        return std::make_unique<PlaceholderView>(
            "IoT - Configuracion",
            "Placeholder funcional",
            "Parametros del modulo IoT: interfaz, perfil de uso, filtros iniciales y politicas de retencion.");
    case Route::NetworkHome:
        return std::make_unique<PlaceholderView>(
            "Red",
            "Modulo base",
            "Seccion preparada para herramientas de red orientadas a observabilidad y diagnostico.");
    case Route::SystemHome:
        return std::make_unique<PlaceholderView>(
            "Sistema",
            "Modulo base",
            "Panel para estado de hardware, servicios y salud operativa del dispositivo.");
    case Route::SettingsHome:
        return std::make_unique<PlaceholderView>(
            "Configuracion",
            "Modulo base",
            "Personalizacion de experiencia de usuario, parametros visuales y comportamiento general.");
    case Route::AboutHome:
        return std::make_unique<PlaceholderView>(
            "Acerca de",
            "Modulo base",
            "Informacion de version, autoria academica y alcance de uso del instrumento tecnico.");
    }

    return std::make_unique<PlaceholderView>(
        "Vista no encontrada", "Error de ruteo", "La ruta solicitada no existe en esta version.");
}

} // namespace app::views
