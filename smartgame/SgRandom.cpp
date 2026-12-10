//----------------------------------------------------------------------------
/** @file SgRandom.cpp
    See SgRandom.h. */
//----------------------------------------------------------------------------

#include "SgSystem.h"
#include "SgRandom.h"

#include <chrono>
#include <cstdlib>
#include "SgDebug.h"

//----------------------------------------------------------------------------

SgRandom::GlobalData::GlobalData()
{
    m_seed = 0;
}

//----------------------------------------------------------------------------

SgRandom::SgRandom()
{
    SetSeed();
    GetGlobalData().m_allGenerators.push_back(this);
}

SgRandom::~SgRandom()
{
    GetGlobalData().m_allGenerators.remove(this);
}

SgRandom::GlobalData& SgRandom::GetGlobalData()
{
    static GlobalData s_data;
    return s_data;
}

int SgRandom::Seed()
{
    return GetGlobalData().m_seed;
}

void SgRandom::SetSeed()
{
    std::mt19937::result_type seed = GetGlobalData().m_seed;
    if (seed == 0)
        return;
    m_generator.seed(seed);
}

void SgRandom::SetGlobalRandomSeed()
{
    auto elapsed = std::chrono::system_clock::now().time_since_epoch();
    GetGlobalData().m_seed = static_cast<std::uint32_t>(
        std::chrono::duration_cast<std::chrono::microseconds>(elapsed).count());
}

void SgRandom::SetSeed(int seed)
{
    if (seed < 0)
    {
        GetGlobalData().m_seed = 0;
        return;
    }
    if (seed == 0)
        SetGlobalRandomSeed();
    else
        GetGlobalData().m_seed = seed;

    SgDebug() << "SgRandom::SetSeed: " << GetGlobalData().m_seed << '\n';
    for (auto* generator : GetGlobalData().m_allGenerators)
        generator->SetSeed();
    srand(GetGlobalData().m_seed);
}

//----------------------------------------------------------------------------
