
#include <Levye/LevyeKit.hpp>

#include "EditorApplication.hpp"
#include "EditorState.hpp"

#include <new>

namespace {

using Forge::EditorApplication;
using Forge::EditorState;

EditorState &GetState(void *state) {
  return *static_cast<EditorState *>(state);
}

void BindServices(const Levye::HostServices *services) {
  if (services) {
    Levye::Services::Bind(services);
  } else {
    Levye::Services::Unbind();
  }
}

void InitializeState(void *state) { new (state) EditorState{}; }

void DestroyState(void *state) { GetState(state).~EditorState(); }

void OnLoad(void *state) { EditorApplication::OnLoad(GetState(state)); }

void OnBeforeReload(void *state) {
  EditorApplication::OnBeforeReload(GetState(state));
}

void OnAfterReload(void *state) {
  EditorApplication::OnAfterReload(GetState(state));
}

void OnUpdate(void *state, float deltaTime) {
  EditorApplication::OnUpdate(GetState(state), deltaTime);
}

void OnFixedUpdate(void *state, float fixedDeltaTime) {
  EditorApplication::OnFixedUpdate(GetState(state), fixedDeltaTime);
}

void OnDraw(void *state) { EditorApplication::OnDraw(GetState(state)); }

void OnShutdown(void *state) { EditorApplication::OnShutdown(GetState(state)); }

} // namespace

LEVYE_GAME_EXPORT
const Levye::GameAPI *GetGameAPI() {
  static const Levye::GameAPI api = {.version = Levye::GAME_API_VERSION,

                                     .BindServices = BindServices,

                                     .OnLoad = OnLoad,

                                     .OnBeforeReload = OnBeforeReload,
                                     .OnAfterReload = OnAfterReload,

                                     .OnUpdate = OnUpdate,
                                     .OnFixedUpdate = OnFixedUpdate,
                                     .OnDraw = OnDraw,
                                     .OnShutdown = OnShutdown,

                                     .InitializeState = InitializeState,
                                     .DestroyState = DestroyState,

                                     .stateSize = sizeof(EditorState)};

  return &api;
}
