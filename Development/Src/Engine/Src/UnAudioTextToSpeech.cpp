#include "EnginePrivate.h"
#include "EngineAudioDeviceClassesProfile.h"
#include "EngineSoundClasses.h"

#if WITH_TTS

namespace
{
using UE3::Audio::EFliteVoice;

EFliteVoice GetSpeechVoice(ETTSSpeaker Speaker)
{
	switch (Speaker)
	{
	case TTSSPEAKER_Harry:
		return EFliteVoice::Awb;
	case TTSSPEAKER_Frank:
	case TTSSPEAKER_Dennis:
		return EFliteVoice::Rms;
	case TTSSPEAKER_Kit:
	case TTSSPEAKER_Betty:
	case TTSSPEAKER_Ursula:
	case TTSSPEAKER_Rita:
	case TTSSPEAKER_Wendy:
		return EFliteVoice::Slt;
	default:
		return EFliteVoice::Kal16;
	}
}
}

void FTextToSpeech::Init()
{
	UE3::Audio::InitializeFlite();
#if UE3_GENERIC_EDITOR
	const FString Language = appGetLanguageExt();
	if (appStricmp(*Language, TEXT("INT")) != 0)
	{
		debugf(NAME_Init, TEXT("Flite uses English speech models for %s."), *Language);
	}
#else
	const TCHAR* const Language = UObject::GetLanguage();
	if (appStricmp(Language, TEXT("INT")) != 0)
	{
		debugf(NAME_Init, TEXT("Flite uses English speech models for %s."), Language);
	}
#endif
}

bool FTextToSpeech::CreatePCMData(USoundNodeWave* Wave)
{
	using namespace UE3::Audio;
	const FTCHARToUTF8 Text(*Wave->SpokenText);
	const FSpeechPCMTarget Target{
		Wave->RawPCMData, Wave->GetSampleDataSize(),
		Wave->NumChannels, Wave->SampleRate, Wave->Duration
	};
	if (CreatePCMData(Text, GetSpeechVoice(static_cast<ETTSSpeaker>(Wave->TTSSpeaker)), Target,
		[](std::size_t Size) { return appMalloc(Size); },
		[](void* Data) { appFree(Data); }))
	{
		Wave->bDynamicResource = TRUE;
		Wave->DecompressionType = DTYPE_Setup;
		return true;
	}
	Wave->DecompressionType = DTYPE_Invalid;
	return false;
}

/**
 * Create a new sound cue with a single programmatically generated wave
 */
USoundCue* UAudioDevice::CreateTTSSoundCue(const FString& SpokenText, ETTSSpeaker Speaker)
{
	if (SpokenText.IsEmpty())
		return NULL;

	USoundCue* Cue = ConstructObject<USoundCue>(USoundCue::StaticClass(), GetTransientPackage());
	USoundNodeWave* Wave = ConstructObject<USoundNodeWave>(USoundNodeWave::StaticClass(), Cue);
	Wave->bUseTTS = TRUE;
	Wave->TTSSpeaker = Speaker;
	Wave->SpokenText = SpokenText;
	if (!TextToSpeech->CreatePCMData(Wave))
		return NULL;

	Cue->GetSoundGroupName() = FName(TEXT("VoiceChat"));
	Cue->FirstNode = Wave;
	return Cue;
}

#endif // WITH_TTS
