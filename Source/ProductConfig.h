#pragma once

#include <JuceHeader.h>

class ProductConfig final
{
public:
    static const juce::String& productName();
    static const juce::String& companyName();
    static const juce::String& versionNumber();
    static const juce::String& juceRepository();
    static const juce::String& juceRef();
    static const juce::String& appleDevelopmentTeam();

    static const juce::String& bundleId();
    static const juce::String& pluginCode();
    static const juce::String& manufacturerCode();

    static const juce::String& auMainType();
    static const juce::StringArray& vst3Categories();
    static const juce::StringArray& aaxCategories();

private:
    ProductConfig() = delete;
};
