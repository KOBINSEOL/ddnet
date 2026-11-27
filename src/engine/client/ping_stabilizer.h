#ifndef ENGINE_CLIENT_PING_STABILIZER_H
#define ENGINE_CLIENT_PING_STABILIZER_H

#include <cstdint>
#include <deque>

// Ping stabilizer
//
// When the connection jitters (e.g. ping jumping between 100 and 200 ms),
// the client keeps re-adjusting its prediction time up and down, which makes
// the local tee and predicted players snap back and forth.
//
// This class holds the prediction offset at the highest value seen within a
// sliding time window (a "peak hold"), so a connection that jumps between
// 100 and 200 ms is treated as a steady 200 ms one. The extra latency added
// on top of the current sample is capped to avoid holding real lag spikes.
class CPingStabilizer
{
	struct SSample
	{
		int64_t m_Time;
		int64_t m_Offset;
	};

	// monotonic deque: offsets strictly decreasing from front to back,
	// so the front is always the maximum within the window
	std::deque<SSample> m_vSamples;
	int64_t m_LastExtra = 0;

public:
	void Reset();

	// Now, Target: values in time_get() units.
	// Returns the stabilized prediction target and adjusts TimeLeft (ms)
	// so the smoothing logic sees the input as arriving early by the held amount.
	int64_t Apply(int64_t Now, int64_t Target, int &TimeLeft, int WindowMs, int MaxExtraMs);

	// extra latency currently being added, in ms
	int ExtraMs() const;
};

#endif
