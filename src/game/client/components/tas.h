#ifndef GAME_CLIENT_COMPONENTS_TAS_H
#define GAME_CLIENT_COMPONENTS_TAS_H

#include <game/client/component.h>

class CTas : public CComponent
{
public:
    CTas() = default;
    int Sizeof() const override { return sizeof(*this); }

    void OnReset() override;
    void OnShutdown() override;
};

#endif
