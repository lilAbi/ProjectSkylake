#include "debug_tool_controller.h"

void DebugToolController::activate(GameRuntime& runtime) {
    m_runtime = &runtime;
    this->set_process_mode(PROCESS_MODE_INHERIT);
    this->show();
    m_displayed_revision = runtime.get_revision();
    this->refresh(runtime);
}

void DebugToolController::deactivate() {
    if (m_runtime)
        this->on_deactivated();
    m_runtime = nullptr;
    this->hide();
    this->set_process_mode(PROCESS_MODE_DISABLED);
}

void DebugToolController::refresh_if_changed() {
    if (!m_runtime || m_runtime->get_revision() == m_displayed_revision)
        return;
    m_displayed_revision = m_runtime->get_revision();
    this->refresh(*m_runtime);
}

GameRuntime* DebugToolController::get_runtime() const {
    return m_runtime;
}

Revision DebugToolController::get_displayed_revision() const {
    return m_displayed_revision;
}