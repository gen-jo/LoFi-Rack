#include "ProductConfig.h"

namespace
{
juce::String sanitizeBundleSegment(const juce::String& input, const juce::String& fallback)
{
    auto lower = input.toLowerCase();
    juce::String output;
    bool lastWasSeparator = false;

    for (auto character : lower)
    {
        if (juce::CharacterFunctions::isLetterOrDigit(character))
        {
            output << juce::String::charToString(character);
            lastWasSeparator = false;
        }
        else if (!lastWasSeparator)
        {
            output << "-";
            lastWasSeparator = true;
        }
    }

    output = output.trimCharactersAtStart("-").trimCharactersAtEnd("-");
    return output.isEmpty() ? fallback : output;
}

juce::String inferFourCC(const juce::String& input, const juce::String& fallbackPrefix)
{
    juce::String cleaned;
    const auto upper = input.toUpperCase();

    for (auto character : upper)
    {
        if (juce::CharacterFunctions::isLetterOrDigit(character))
            cleaned << juce::String::charToString(character);
    }

    if (cleaned.isEmpty())
        cleaned = fallbackPrefix;

    if (!juce::CharacterFunctions::isLetter(cleaned[0]))
        cleaned = fallbackPrefix + cleaned;

    while (cleaned.length() < 4)
        cleaned << "X";

    return cleaned.substring(0, 4);
}

juce::String readString(const juce::var& root, const juce::Identifier& key, const juce::String& fallback)
{
    if (const auto* object = root.getDynamicObject())
    {
        const auto value = object->getProperty(key).toString();
        if (value.isNotEmpty())
            return value;
    }

    return fallback;
}

juce::StringArray readStringArray(const juce::var& root, const juce::Identifier& key)
{
    juce::StringArray values;

    if (const auto* object = root.getDynamicObject())
    {
        const auto property = object->getProperty(key);
        if (const auto* array = property.getArray())
        {
            for (const auto& item : *array)
                values.add(item.toString());
        }
    }

    return values;
}

struct ParsedProductConfig
{
    juce::String productName { "ProductName" };
    juce::String companyName { "CompanyName" };
    juce::String versionNumber { "0.1.0" };
    juce::String juceRepository { "juce-framework/JUCE" };
    juce::String juceRef { "8.0.12" };
    juce::String appleDevelopmentTeam;

    juce::String bundleId;
    juce::String pluginCode;
    juce::String manufacturerCode;

    juce::String auMainType { "kAudioUnitType_Effect" };
    juce::StringArray vst3Categories { "Fx" };
    juce::StringArray aaxCategories { "AAX_ePlugInCategory_Effect" };

    ParsedProductConfig()
    {
        const auto jsonText = juce::String::fromUTF8(BinaryData::product_config_json,
                                                      BinaryData::product_config_jsonSize);
        const auto parsed = juce::JSON::parse(jsonText);

        productName = readString(parsed, "productName", productName);
        companyName = readString(parsed, "companyName", companyName);
        versionNumber = readString(parsed, "versionNumber", versionNumber);
        juceRepository = readString(parsed, "juceRepository", juceRepository);
        juceRef = readString(parsed, "juceRef", juceRef);
        appleDevelopmentTeam = readString(parsed, "appleDevelopmentTeam", appleDevelopmentTeam);
        auMainType = readString(parsed, "auMainType", auMainType);

        auto parsedVst3Categories = readStringArray(parsed, "vst3Categories");
        if (!parsedVst3Categories.isEmpty())
            vst3Categories = parsedVst3Categories;

        auto parsedAaxCategories = readStringArray(parsed, "aaxCategories");
        if (!parsedAaxCategories.isEmpty())
            aaxCategories = parsedAaxCategories;

        bundleId = readString(parsed, "bundleId",
                              "com."
                                  + sanitizeBundleSegment(companyName, "companyname")
                                  + "."
                                  + sanitizeBundleSegment(productName, "productname"));

        pluginCode = readString(parsed, "pluginCode", inferFourCC(productName, "PROD"));
        manufacturerCode = readString(parsed, "manufacturerCode", inferFourCC(companyName, "COMP"));
    }
};

const ParsedProductConfig& config()
{
    static const ParsedProductConfig instance;
    return instance;
}
} // namespace

const juce::String& ProductConfig::productName()
{
    return config().productName;
}

const juce::String& ProductConfig::companyName()
{
    return config().companyName;
}

const juce::String& ProductConfig::versionNumber()
{
    return config().versionNumber;
}

const juce::String& ProductConfig::juceRepository()
{
    return config().juceRepository;
}

const juce::String& ProductConfig::juceRef()
{
    return config().juceRef;
}

const juce::String& ProductConfig::appleDevelopmentTeam()
{
    return config().appleDevelopmentTeam;
}

const juce::String& ProductConfig::bundleId()
{
    return config().bundleId;
}

const juce::String& ProductConfig::pluginCode()
{
    return config().pluginCode;
}

const juce::String& ProductConfig::manufacturerCode()
{
    return config().manufacturerCode;
}

const juce::String& ProductConfig::auMainType()
{
    return config().auMainType;
}

const juce::StringArray& ProductConfig::vst3Categories()
{
    return config().vst3Categories;
}

const juce::StringArray& ProductConfig::aaxCategories()
{
    return config().aaxCategories;
}
