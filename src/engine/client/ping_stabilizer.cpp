#include "ping_stabilizer.h"

#include <base/time.h>

#include <algorithm>

void CPingStabilizer::Reset()
{
	m_vSamples.clear();
	m_LastExtra = 0;
}

int64_t CPingStabilizer::Apply(int64_t Now, int64_t Target, int &TimeLeft, int WindowMs, int MaxExtraMs)
{
	const int64_t Offset = Target - Now;
	const int64_t Window = (int64_t)WindowMs * time_freq() / 1000;
	const int64_t MaxExtra = (int64_t)MaxExtraMs * time_freq() / 1000;

	// drop samples that fell out of the window
	while(!m_vSamples.empty() && Now - m_vSamples.front().m_Time > Window)
		m_vSamples.pop_front();

	// keep the deque monotonic (largest offset at the front)
	while(!m_vSamples.empty() && m_vSamples.back().m_Offset <= Offset)
		m_vSamples.pop_back();
	m_vSamples.push_back({Now, Offset});

	const int64_t Peak = m_vSamples.front().m_Offset;
	const int64_t Extra = std::clamp<int64_t>(Peak - Offset, 0, MaxExtra);
	m_LastExtra = Extra;

	TimeLeft += (int)(Extra * 1000 / time_freq());
	return Target + Extra;
}

int CPingStabilizer::ExtraMs() const
{
	return (int)(m_LastExtra * 1000 / time_freq());
}
