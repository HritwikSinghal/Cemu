#include "Cafe/OS/RPL/COSModule.h"

namespace TCL
{
	enum class TCLTimestampId
	{
		TIMESTAMP_LAST_BUFFER_RETIRED = 1,
	};

	enum class TCLSubmissionFlag : uint32
	{
		SURFACE_SYNC = 0x400000, // submit surface sync packet before cmd
		NO_MARKER_INTERRUPT = 0x200000,
		USE_RETIRED_MARKER = 0x20000000, // Controls whether the timer is updated before or after (retired) the cmd. Also controls which timestamp is returned for the submission. Before and after using separate counters
	};

	int TCLTimestamp(TCLTimestampId id, uint64be* timestampOut);
	int TCLWaitTimestamp(TCLTimestampId id, uint64 waitTs, uint64 timeout);
	int TCLSubmitToRing(uint32be* cmd, uint32 cmdLen, betype<TCLSubmissionFlag>* controlFlags, uint64be* timestampValueOut);

	// called from Latte code
	bool TCLGPUReadRBWord(uint32& cmdWord);
	void TCLGPUNotifyNewRetirementTimestamp();
	// blocks the calling (Latte GPU emulation) thread for at most timeoutUs microseconds, or until a
	// producer publishes new ring buffer data or calls TCLNotifyGPUWorkAvailable(), whichever happens
	// first. Never blocks indefinitely.
	void TCLWaitForRBData(uint32 timeoutUs);
	// wakes the Latte GPU thread from TCLWaitForRBData() for work that does not travel through the ring
	// (LatteAsyncCommands). Call after the work is published. Cheap when the thread is not waiting.
	void TCLNotifyGPUWorkAvailable();

	COSModule* GetModule();
}
ENABLE_BITMASK_OPERATORS(TCL::TCLSubmissionFlag);
