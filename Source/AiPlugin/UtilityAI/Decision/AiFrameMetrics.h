#pragma once

#include <AiPlugin/UtilityAI/Decision/AiDebugSnapshot.h>
#include <Foundation/Profiling/FrameMetrics.h>

/// Opt in once per session. Submit from one selected source on the frame thread.
struct plAiFrameMetrics
{
  static plUInt64 RegisterTracks()
  {
    using Unit = plFrameMetrics::Unit;
    using View = plFrameMetrics::View;
    static const char* const rows[] = {"A", "B", "C", "D", "E", "F", "G", "H"};
    static const plFrameMetrics::Column columns[] = {
      {"In bounds", Unit::Count, View::PointsXY},
      {"X [-64,64) m", Unit::Ratio, View::Chart},
      {"Y [-32,32) m", Unit::Ratio, View::Chart},
      {"Z [-64,64) m", Unit::Ratio, View::Chart}};
    return plFrameMetrics::Register("plasma.ai.tracks", 2, "First eight agents - normalized XYZ", "Track", rows, columns, false);
  }

  static plUInt64 RegisterAlert()
  {
    static const char* const rows[] = {"Selected world"};
    static const plFrameMetrics::Column columns[] = {
      {"Peak alert tier", plFrameMetrics::Unit::Count, plFrameMetrics::View::Grid}};
    return plFrameMetrics::Register("plasma.ai.alert", 1, "Maximum alert - XY 4 m cells", "Scope", rows, columns, false);
  }

  static plUInt64 RegisterDensity()
  {
    static const char* const rows[] = {"Selected world"};
    static const plFrameMetrics::Column columns[] = {
      {"Peak agents", plFrameMetrics::Unit::Count, plFrameMetrics::View::Grid}};
    return plFrameMetrics::Register("plasma.ai.density", 1, "XY occupancy - 4 m cells", "Scope", rows, columns, false);
  }

  // Fixed origin keeps cells comparable across updates. Never export identities.
  struct Density
  {
    float m_Cells[32 * 16] = {};

    void Add(const plVec3& position, plUInt8 uiAlert = 0, Density* pAlert = nullptr)
    {
      if (position.x >= -64 && position.x < 64 && position.y >= -32 && position.y < 32)
      {
        const auto x = static_cast<plUInt32>(plMath::Floor(position.x / 4.0f) + 16);
        const auto y = static_cast<plUInt32>(plMath::Floor(position.y / 4.0f) + 8);
        const auto cell = (15 - y) * 32 + x;
        m_Cells[cell] += 1.0f;
        if (pAlert)
        {
          pAlert->m_Cells[cell] = plMath::Max(pAlert->m_Cells[cell], static_cast<float>(uiAlert));
        }
      }
    }
  };

  static plUInt64 Register()
  {
    using Unit = plFrameMetrics::Unit;
    using View = plFrameMetrics::View;
    static const char* const rows[] = {"Selected world"};
    static const plFrameMetrics::Column columns[] = {
      {"Decisions", Unit::Count, View::Reference},
      {"Limit", Unit::Count, View::Chart},
      {"Woken", Unit::Count, View::Chart},
      {"Update", Unit::Milliseconds, View::Chart}};

    return plFrameMetrics::Register("plasma.ai.decisions", 1, "Decision budget", "Scope", rows, columns, false);
  }

  static bool Submit(plUInt64 uiHandle, const plAiBrainFrameStats& stats)
  {
    const float values[] = {
      static_cast<float>(stats.m_uiDecisions), static_cast<float>(stats.m_uiDecisionBudget),
      static_cast<float>(stats.m_uiWokenDecisions), static_cast<float>(stats.m_UpdateTime.GetMilliseconds())};

    return plFrameMetrics::Snapshot(uiHandle, values);
  }
};
