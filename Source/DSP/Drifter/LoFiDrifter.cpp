/*******************************************************************************************************************
Copyright (c) 2023 Cycling '74

The code that Max generates automatically and that end users are capable of
exporting and using, and any associated documentation files (the “Software”)
is a work of authorship for which Cycling '74 is the author and owner for
copyright purposes.

This Software is dual-licensed either under the terms of the Cycling '74
License for Max-Generated Code for Export, or alternatively under the terms
of the General Public License (GPL) Version 3. You may use the Software
according to either of these licenses as it is most appropriate for your
project on a case-by-case basis (proprietary or not).

A) Cycling '74 License for Max-Generated Code for Export

A license is hereby granted, free of charge, to any person obtaining a copy
of the Software (“Licensee”) to use, copy, modify, merge, publish, and
distribute copies of the Software, and to permit persons to whom the Software
is furnished to do so, subject to the following conditions:

The Software is licensed to Licensee for all uses that do not include the sale,
sublicensing, or commercial distribution of software that incorporates this
source code. This means that the Licensee is free to use this software for
educational, research, and prototyping purposes, to create musical or other
creative works with software that incorporates this source code, or any other
use that does not constitute selling software that makes use of this source
code. Commercial distribution also includes the packaging of free software with
other paid software, hardware, or software-provided commercial services.

For entities with UNDER $200k in annual revenue or funding, a license is hereby
granted, free of charge, for the sale, sublicensing, or commercial distribution
of software that incorporates this source code, for as long as the entity's
annual revenue remains below $200k annual revenue or funding.

For entities with OVER $200k in annual revenue or funding interested in the
sale, sublicensing, or commercial distribution of software that incorporates
this source code, please send inquiries to licensing@cycling74.com.

The above copyright notice and this license shall be included in all copies or
substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NON-INFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.

Please see
https://support.cycling74.com/hc/en-us/articles/10730637742483-RNBO-Export-Licensing-FAQ
for additional information

B) General Public License Version 3 (GPLv3)
Details of the GPLv3 license can be found at: https://www.gnu.org/licenses/gpl-3.0.html
*******************************************************************************************************************/

#include "RNBO_Common.h"
#include "RNBO_AudioSignal.h"

namespace RNBO {


#define trunc(x) ((Int)(x))

#if defined(__GNUC__) || defined(__clang__)
    #define RNBO_RESTRICT __restrict__
#elif defined(_MSC_VER)
    #define RNBO_RESTRICT __restrict
#endif

#define FIXEDSIZEARRAYINIT(...) { }

class LoFiDrifter : public PatcherInterfaceImpl {
public:

class RNBOSubpatcher_655 : public PatcherInterfaceImpl {
    
    friend class LoFiDrifter;
    
    public:
    
    class RNBOSubpatcher_640 : public PatcherInterfaceImpl {
            
            friend class RNBOSubpatcher_655;
            friend class LoFiDrifter;
            
            public:
            
            RNBOSubpatcher_640()
            {
            }
            
            ~RNBOSubpatcher_640()
            {
            }
            
            virtual RNBOSubpatcher_655* getPatcher() const {
                return static_cast<RNBOSubpatcher_655 *>(_parentPatcher);
            }
            
            LoFiDrifter* getTopLevelPatcher() {
                return this->getPatcher()->getTopLevelPatcher();
            }
            
            void cancelClockEvents()
            {
            }
            
            inline number safediv(number num, number denom) {
                return (denom == 0.0 ? 0.0 : num / denom);
            }
            
            number safepow(number base, number exponent) {
                return fixnan(rnbo_pow(base, exponent));
            }
            
            number scale(
                number x,
                number lowin,
                number hiin,
                number lowout,
                number highout,
                number pow
            ) {
                auto inscale = this->safediv(1., hiin - lowin);
                number outdiff = highout - lowout;
                number value = (x - lowin) * inscale;
            
                if (pow != 1) {
                    if (value > 0)
                        value = this->safepow(value, pow);
                    else
                        value = -this->safepow(-value, pow);
                }
            
                value = value * outdiff + lowout;
                return value;
            }
            
            Index getNumMidiInputPorts() const {
                return 0;
            }
            
            void processMidiEvent(MillisecondTime , int , ConstByteArray , Index ) {}
            
            Index getNumMidiOutputPorts() const {
                return 0;
            }
            
            void process(
                const SampleValue * const* inputs,
                Index numInputs,
                SampleValue * const* outputs,
                Index numOutputs,
                Index n
            ) {
                RNBO_UNUSED(numOutputs);
                RNBO_UNUSED(outputs);
                RNBO_UNUSED(numInputs);
                RNBO_UNUSED(inputs);
                this->vs = n;
                this->updateTime(this->getEngine()->getCurrentTime());
                this->stackprotect_perform(n);
                this->audioProcessSampleCount += this->vs;
            }
            
            void prepareToProcess(number sampleRate, Index maxBlockSize, bool force) {
                if (this->maxvs < maxBlockSize || !this->didAllocateSignals) {
                    this->zeroBuffer = resizeSignal(this->zeroBuffer, this->maxvs, maxBlockSize);
                    this->dummyBuffer = resizeSignal(this->dummyBuffer, this->maxvs, maxBlockSize);
                    this->didAllocateSignals = true;
                }
            
                const bool sampleRateChanged = sampleRate != this->sr;
                const bool maxvsChanged = maxBlockSize != this->maxvs;
                const bool forceDSPSetup = sampleRateChanged || maxvsChanged || force;
            
                if (sampleRateChanged || maxvsChanged) {
                    this->vs = maxBlockSize;
                    this->maxvs = maxBlockSize;
                    this->sr = sampleRate;
                    this->invsr = 1 / sampleRate;
                }
            
                RNBO_UNUSED(forceDSPSetup);
            
                if (sampleRateChanged)
                    this->onSampleRateChanged(sampleRate);
            }
            
            void setProbingTarget(MessageTag id) {
                switch (id) {
                default:
                    {
                    this->setProbingIndex(-1);
                    break;
                    }
                }
            }
            
            void setProbingIndex(ProbingIndex ) {}
            
            Index getProbingChannels(MessageTag outletId) const {
                RNBO_UNUSED(outletId);
                return 0;
            }
            
            Index getIsMuted()  {
                return this->isMuted;
            }
            
            void setIsMuted(Index v)  {
                this->isMuted = v;
            }
            
            void onSampleRateChanged(double ) {}
            
            Index getPatcherSerial() const {
                return 0;
            }
            
            void getState(PatcherStateInterface& ) {}
            
            void setState() {}
            
            void getPreset(PatcherStateInterface& ) {}
            
            void setParameterValue(ParameterIndex , ParameterValue , MillisecondTime ) {}
            
            void processParameterEvent(ParameterIndex index, ParameterValue value, MillisecondTime time) {
                this->setParameterValue(index, value, time);
            }
            
            void processParameterBangEvent(ParameterIndex index, MillisecondTime time) {
                this->setParameterValue(index, this->getParameterValue(index), time);
            }
            
            void processNormalizedParameterEvent(ParameterIndex index, ParameterValue value, MillisecondTime time) {
                this->setParameterValueNormalized(index, value, time);
            }
            
            ParameterValue getParameterValue(ParameterIndex index)  {
                switch (index) {
                default:
                    {
                    return 0;
                    }
                }
            }
            
            ParameterIndex getNumSignalInParameters() const {
                return 0;
            }
            
            ParameterIndex getNumSignalOutParameters() const {
                return 0;
            }
            
            ParameterIndex getNumParameters() const {
                return 0;
            }
            
            ConstCharPointer getParameterName(ParameterIndex index) const {
                switch (index) {
                default:
                    {
                    return "bogus";
                    }
                }
            }
            
            ConstCharPointer getParameterId(ParameterIndex index) const {
                switch (index) {
                default:
                    {
                    return "bogus";
                    }
                }
            }
            
            void getParameterInfo(ParameterIndex , ParameterInfo * ) const {}
            
            void sendParameter(ParameterIndex index, bool ignoreValue) {
                this->getPatcher()->sendParameter(index + this->parameterOffset, ignoreValue);
            }
            
            void setParameterOffset(ParameterIndex offset) {
                this->parameterOffset = offset;
            }
            
            ParameterValue applyStepsToNormalizedParameterValue(ParameterValue normalizedValue, int steps) const {
                if (steps == 1) {
                    if (normalizedValue > 0) {
                        normalizedValue = 1.;
                    }
                } else {
                    ParameterValue oneStep = (number)1. / (steps - 1);
                    ParameterValue numberOfSteps = rnbo_fround(normalizedValue / oneStep * 1 / (number)1) * (number)1;
                    normalizedValue = numberOfSteps * oneStep;
                }
            
                return normalizedValue;
            }
            
            ParameterValue convertToNormalizedParameterValue(ParameterIndex index, ParameterValue value) const {
                switch (index) {
                default:
                    {
                    return value;
                    }
                }
            }
            
            ParameterValue convertFromNormalizedParameterValue(ParameterIndex index, ParameterValue value) const {
                value = (value < 0 ? 0 : (value > 1 ? 1 : value));
            
                switch (index) {
                default:
                    {
                    return value;
                    }
                }
            }
            
            ParameterValue constrainParameterValue(ParameterIndex index, ParameterValue value) const {
                switch (index) {
                default:
                    {
                    return value;
                    }
                }
            }
            
            void scheduleParamInit(ParameterIndex index, Index order) {
                this->getPatcher()->scheduleParamInit(index + this->parameterOffset, order);
            }
            
            void processClockEvent(MillisecondTime , ClockId , bool , ParameterValue ) {}
            
            void processOutletAtCurrentTime(EngineLink* , OutletIndex , ParameterValue ) {}
            
            void processOutletEvent(
                EngineLink* sender,
                OutletIndex index,
                ParameterValue value,
                MillisecondTime time
            ) {
                this->updateTime(time);
                this->processOutletAtCurrentTime(sender, index, value);
            }
            
            void processNumMessage(MessageTag tag, MessageTag objectId, MillisecondTime time, number payload) {
                this->updateTime(time);
            
                switch (tag) {
                case TAG("valin"):
                    {
                    if (TAG("drifter/p_obj-88/number_obj-12") == objectId)
                        this->numberobj_01_valin_set(payload);
            
                    if (TAG("drifter/p_obj-88/number_obj-10") == objectId)
                        this->numberobj_02_valin_set(payload);
            
                    if (TAG("drifter/p_obj-88/number_obj-9") == objectId)
                        this->numberobj_03_valin_set(payload);
            
                    if (TAG("drifter/p_obj-88/number_obj-11") == objectId)
                        this->numberobj_04_valin_set(payload);
            
                    if (TAG("drifter/p_obj-88/number_obj-13") == objectId)
                        this->numberobj_05_valin_set(payload);
            
                    break;
                    }
                case TAG("format"):
                    {
                    if (TAG("drifter/p_obj-88/number_obj-12") == objectId)
                        this->numberobj_01_format_set(payload);
            
                    if (TAG("drifter/p_obj-88/number_obj-10") == objectId)
                        this->numberobj_02_format_set(payload);
            
                    if (TAG("drifter/p_obj-88/number_obj-9") == objectId)
                        this->numberobj_03_format_set(payload);
            
                    if (TAG("drifter/p_obj-88/number_obj-11") == objectId)
                        this->numberobj_04_format_set(payload);
            
                    if (TAG("drifter/p_obj-88/number_obj-13") == objectId)
                        this->numberobj_05_format_set(payload);
            
                    break;
                    }
                }
            }
            
            void processListMessage(MessageTag , MessageTag , MillisecondTime , const list& ) {}
            
            void processBangMessage(MessageTag , MessageTag , MillisecondTime ) {}
            
            MessageTagInfo resolveTag(MessageTag tag) const {
                switch (tag) {
                case TAG("valout"):
                    {
                    return "valout";
                    }
                case TAG("drifter/p_obj-88/number_obj-12"):
                    {
                    return "drifter/p_obj-88/number_obj-12";
                    }
                case TAG("setup"):
                    {
                    return "setup";
                    }
                case TAG("drifter/p_obj-88/number_obj-10"):
                    {
                    return "drifter/p_obj-88/number_obj-10";
                    }
                case TAG("drifter/p_obj-88/number_obj-9"):
                    {
                    return "drifter/p_obj-88/number_obj-9";
                    }
                case TAG("drifter/p_obj-88/number_obj-11"):
                    {
                    return "drifter/p_obj-88/number_obj-11";
                    }
                case TAG("drifter/p_obj-88/number_obj-13"):
                    {
                    return "drifter/p_obj-88/number_obj-13";
                    }
                case TAG("valin"):
                    {
                    return "valin";
                    }
                case TAG("format"):
                    {
                    return "format";
                    }
                }
            
                return nullptr;
            }
            
            DataRef* getDataRef(DataRefIndex index)  {
                switch (index) {
                default:
                    {
                    return nullptr;
                    }
                }
            }
            
            DataRefIndex getNumDataRefs() const {
                return 0;
            }
            
            void fillDataRef(DataRefIndex , DataRef& ) {}
            
            void processDataViewUpdate(DataRefIndex , MillisecondTime ) {}
            
            void initialize() {
                this->assign_defaults();
                this->setState();
            }
            
            protected:
            
            void numberobj_01_valin_set(number v) {
                this->numberobj_01_value_set(v);
            }
            
            void numberobj_01_format_set(number v) {
                this->numberobj_01_currentFormat = trunc((v > 6 ? 6 : (v < 0 ? 0 : v)));
            }
            
            void eventinlet_01_out1_bang_bang() {
                this->numberobj_03_value_bang();
            }
            
            void eventinlet_01_out1_list_set(const list& v) {
                {
                    number converted = (v->length > 0 ? v[0] : 0);
                    this->numberobj_03_value_set(converted);
                }
            }
            
            void numberobj_02_valin_set(number v) {
                this->numberobj_02_value_set(v);
            }
            
            void numberobj_02_format_set(number v) {
                this->numberobj_02_currentFormat = trunc((v > 6 ? 6 : (v < 0 ? 0 : v)));
            }
            
            void numberobj_03_valin_set(number v) {
                this->numberobj_03_value_set(v);
            }
            
            void numberobj_03_format_set(number v) {
                this->numberobj_03_currentFormat = trunc((v > 6 ? 6 : (v < 0 ? 0 : v)));
            }
            
            void numberobj_04_valin_set(number v) {
                this->numberobj_04_value_set(v);
            }
            
            void numberobj_04_format_set(number v) {
                this->numberobj_04_currentFormat = trunc((v > 6 ? 6 : (v < 0 ? 0 : v)));
            }
            
            void numberobj_05_valin_set(number v) {
                this->numberobj_05_value_set(v);
            }
            
            void numberobj_05_format_set(number v) {
                this->numberobj_05_currentFormat = trunc((v > 6 ? 6 : (v < 0 ? 0 : v)));
            }
            
            void eventinlet_02_out1_bang_bang() {
                this->scale_02_outlow_bang();
                this->scale_01_outhigh_bang();
            }
            
            void eventinlet_02_out1_number_set(number v) {
                this->scale_02_outlow_set(v);
                this->scale_01_outhigh_set(v);
            }
            
            number msToSamps(MillisecondTime ms, number sampleRate) {
                return ms * sampleRate * 0.001;
            }
            
            MillisecondTime sampsToMs(SampleIndex samps) {
                return samps * (this->invsr * 1000);
            }
            
            Index getMaxBlockSize() const {
                return this->maxvs;
            }
            
            number getSampleRate() const {
                return this->sr;
            }
            
            bool hasFixedVectorSize() const {
                return false;
            }
            
            Index getNumInputChannels() const {
                return 0;
            }
            
            Index getNumOutputChannels() const {
                return 0;
            }
            
            void initializeObjects() {
                this->numberobj_01_init();
                this->numberobj_02_init();
                this->numberobj_03_init();
                this->numberobj_04_init();
                this->numberobj_05_init();
            }
            
            void sendOutlet(OutletIndex index, ParameterValue value) {
                this->getEngine()->sendOutlet(this, index, value);
            }
            
            void startup() {}
            
            void allocateDataRefs() {}
            
            void eventoutlet_01_in1_number_set(number v) {
                this->getPatcher()->updateTime(this->_currentTime);
                this->getPatcher()->p_06_out1_number_set(v);
            }
            
            void numberobj_01_output_set(number v) {
                this->eventoutlet_01_in1_number_set(v);
            }
            
            void numberobj_01_value_set(number v) {
                this->numberobj_01_value_setter(v);
                v = this->numberobj_01_value;
                number localvalue = v;
            
                if (this->numberobj_01_currentFormat != 6) {
                    localvalue = trunc(localvalue);
                }
            
                this->getEngine()->sendNumMessage(
                    TAG("valout"),
                    TAG("drifter/p_obj-88/number_obj-12"),
                    localvalue,
                    this->_currentTime
                );
            
                this->numberobj_01_output_set(localvalue);
            }
            
            void scale_01_out_set(const list& v) {
                this->scale_01_out = jsCreateListCopy(v);
            
                {
                    number converted = (v->length > 0 ? v[0] : 0);
                    this->numberobj_01_value_set(converted);
                }
            }
            
            void scale_01_input_set(const list& v) {
                this->scale_01_input = jsCreateListCopy(v);
                list tmp = {};
            
                for (Index i = 0; i < v->length; i++) {
                    tmp->push(this->scale(
                        v[(Index)i],
                        this->scale_01_inlow,
                        this->scale_01_inhigh,
                        this->scale_01_outlow,
                        this->scale_01_outhigh,
                        this->scale_01_power
                    ));
                }
            
                this->scale_01_out_set(tmp);
            }
            
            void numberobj_02_output_set(number v) {
                {
                    list converted = {v};
                    this->scale_01_input_set(converted);
                }
            }
            
            void numberobj_02_value_set(number v) {
                this->numberobj_02_value_setter(v);
                v = this->numberobj_02_value;
                number localvalue = v;
            
                if (this->numberobj_02_currentFormat != 6) {
                    localvalue = trunc(localvalue);
                }
            
                this->getEngine()->sendNumMessage(
                    TAG("valout"),
                    TAG("drifter/p_obj-88/number_obj-10"),
                    localvalue,
                    this->_currentTime
                );
            
                this->numberobj_02_output_set(localvalue);
            }
            
            void split_01_out1_set(number v) {
                this->numberobj_02_value_set(v);
            }
            
            void numberobj_05_output_set(number v) {
                this->eventoutlet_01_in1_number_set(v);
            }
            
            void numberobj_05_value_set(number v) {
                this->numberobj_05_value_setter(v);
                v = this->numberobj_05_value;
                number localvalue = v;
            
                if (this->numberobj_05_currentFormat != 6) {
                    localvalue = trunc(localvalue);
                }
            
                this->getEngine()->sendNumMessage(
                    TAG("valout"),
                    TAG("drifter/p_obj-88/number_obj-13"),
                    localvalue,
                    this->_currentTime
                );
            
                this->numberobj_05_output_set(localvalue);
            }
            
            void scale_02_out_set(const list& v) {
                this->scale_02_out = jsCreateListCopy(v);
            
                {
                    number converted = (v->length > 0 ? v[0] : 0);
                    this->numberobj_05_value_set(converted);
                }
            }
            
            void scale_02_input_set(const list& v) {
                this->scale_02_input = jsCreateListCopy(v);
                list tmp = {};
            
                for (Index i = 0; i < v->length; i++) {
                    tmp->push(this->scale(
                        v[(Index)i],
                        this->scale_02_inlow,
                        this->scale_02_inhigh,
                        this->scale_02_outlow,
                        this->scale_02_outhigh,
                        this->scale_02_power
                    ));
                }
            
                this->scale_02_out_set(tmp);
            }
            
            void numberobj_04_output_set(number v) {
                {
                    list converted = {v};
                    this->scale_02_input_set(converted);
                }
            }
            
            void numberobj_04_value_set(number v) {
                this->numberobj_04_value_setter(v);
                v = this->numberobj_04_value;
                number localvalue = v;
            
                if (this->numberobj_04_currentFormat != 6) {
                    localvalue = trunc(localvalue);
                }
            
                this->getEngine()->sendNumMessage(
                    TAG("valout"),
                    TAG("drifter/p_obj-88/number_obj-11"),
                    localvalue,
                    this->_currentTime
                );
            
                this->numberobj_04_output_set(localvalue);
            }
            
            void split_01_out2_set(number v) {
                this->numberobj_04_value_set(v);
            }
            
            void split_01_input_set(number v) {
                this->split_01_input = v;
            
                if (v >= this->split_01_min && v <= this->split_01_max)
                    this->split_01_out1_set(v);
                else
                    this->split_01_out2_set(v);
            }
            
            void numberobj_03_output_set(number v) {
                this->split_01_input_set(v);
            }
            
            void numberobj_03_value_set(number v) {
                this->numberobj_03_value_setter(v);
                v = this->numberobj_03_value;
                number localvalue = v;
            
                if (this->numberobj_03_currentFormat != 6) {
                    localvalue = trunc(localvalue);
                }
            
                this->getEngine()->sendNumMessage(
                    TAG("valout"),
                    TAG("drifter/p_obj-88/number_obj-9"),
                    localvalue,
                    this->_currentTime
                );
            
                this->numberobj_03_output_set(localvalue);
            }
            
            void eventinlet_01_out1_number_set(number v) {
                this->numberobj_03_value_set(v);
            }
            
            void scale_02_outlow_set(number v) {
                this->scale_02_outlow = v;
            }
            
            void scale_01_outhigh_set(number v) {
                this->scale_01_outhigh = v;
            }
            
            void eventinlet_02_out1_list_set(const list& v) {
                {
                    number converted = (v->length > 0 ? v[0] : 0);
                    this->scale_02_outlow_set(converted);
                }
            
                {
                    number converted = (v->length > 0 ? v[0] : 0);
                    this->scale_01_outhigh_set(converted);
                }
            }
            
            void numberobj_03_value_bang() {
                number v = this->numberobj_03_value;
                number localvalue = v;
            
                if (this->numberobj_03_currentFormat != 6) {
                    localvalue = trunc(localvalue);
                }
            
                this->getEngine()->sendNumMessage(
                    TAG("valout"),
                    TAG("drifter/p_obj-88/number_obj-9"),
                    localvalue,
                    this->_currentTime
                );
            
                this->numberobj_03_output_set(localvalue);
            }
            
            void scale_02_outlow_bang() {}
            
            void scale_01_outhigh_bang() {}
            
            void stackprotect_perform(Index n) {
                RNBO_UNUSED(n);
                auto __stackprotect_count = this->stackprotect_count;
                __stackprotect_count = 0;
                this->stackprotect_count = __stackprotect_count;
            }
            
            void numberobj_01_value_setter(number v) {
                number localvalue = v;
            
                if (this->numberobj_01_currentFormat != 6) {
                    localvalue = trunc(localvalue);
                }
            
                this->numberobj_01_value = localvalue;
            }
            
            void numberobj_02_value_setter(number v) {
                number localvalue = v;
            
                if (this->numberobj_02_currentFormat != 6) {
                    localvalue = trunc(localvalue);
                }
            
                this->numberobj_02_value = localvalue;
            }
            
            void numberobj_03_value_setter(number v) {
                number localvalue = v;
            
                if (this->numberobj_03_currentFormat != 6) {
                    localvalue = trunc(localvalue);
                }
            
                this->numberobj_03_value = localvalue;
            }
            
            void numberobj_04_value_setter(number v) {
                number localvalue = v;
            
                if (this->numberobj_04_currentFormat != 6) {
                    localvalue = trunc(localvalue);
                }
            
                this->numberobj_04_value = localvalue;
            }
            
            void numberobj_05_value_setter(number v) {
                number localvalue = v;
            
                if (this->numberobj_05_currentFormat != 6) {
                    localvalue = trunc(localvalue);
                }
            
                this->numberobj_05_value = localvalue;
            }
            
            void numberobj_01_init() {
                this->numberobj_01_currentFormat = 6;
                this->getEngine()->sendNumMessage(TAG("setup"), TAG("drifter/p_obj-88/number_obj-12"), 1, this->_currentTime);
            }
            
            void numberobj_01_getPresetValue(PatcherStateInterface& preset) {
                preset["value"] = this->numberobj_01_value;
            }
            
            void numberobj_01_setPresetValue(PatcherStateInterface& preset) {
                if ((bool)(stateIsEmpty(preset)))
                    return;
            
                this->numberobj_01_value_set(preset["value"]);
            }
            
            void numberobj_02_init() {
                this->numberobj_02_currentFormat = 6;
                this->getEngine()->sendNumMessage(TAG("setup"), TAG("drifter/p_obj-88/number_obj-10"), 1, this->_currentTime);
            }
            
            void numberobj_02_getPresetValue(PatcherStateInterface& preset) {
                preset["value"] = this->numberobj_02_value;
            }
            
            void numberobj_02_setPresetValue(PatcherStateInterface& preset) {
                if ((bool)(stateIsEmpty(preset)))
                    return;
            
                this->numberobj_02_value_set(preset["value"]);
            }
            
            void numberobj_03_init() {
                this->numberobj_03_currentFormat = 6;
                this->getEngine()->sendNumMessage(TAG("setup"), TAG("drifter/p_obj-88/number_obj-9"), 1, this->_currentTime);
            }
            
            void numberobj_03_getPresetValue(PatcherStateInterface& preset) {
                preset["value"] = this->numberobj_03_value;
            }
            
            void numberobj_03_setPresetValue(PatcherStateInterface& preset) {
                if ((bool)(stateIsEmpty(preset)))
                    return;
            
                this->numberobj_03_value_set(preset["value"]);
            }
            
            void numberobj_04_init() {
                this->numberobj_04_currentFormat = 6;
                this->getEngine()->sendNumMessage(TAG("setup"), TAG("drifter/p_obj-88/number_obj-11"), 1, this->_currentTime);
            }
            
            void numberobj_04_getPresetValue(PatcherStateInterface& preset) {
                preset["value"] = this->numberobj_04_value;
            }
            
            void numberobj_04_setPresetValue(PatcherStateInterface& preset) {
                if ((bool)(stateIsEmpty(preset)))
                    return;
            
                this->numberobj_04_value_set(preset["value"]);
            }
            
            void numberobj_05_init() {
                this->numberobj_05_currentFormat = 6;
                this->getEngine()->sendNumMessage(TAG("setup"), TAG("drifter/p_obj-88/number_obj-13"), 1, this->_currentTime);
            }
            
            void numberobj_05_getPresetValue(PatcherStateInterface& preset) {
                preset["value"] = this->numberobj_05_value;
            }
            
            void numberobj_05_setPresetValue(PatcherStateInterface& preset) {
                if ((bool)(stateIsEmpty(preset)))
                    return;
            
                this->numberobj_05_value_set(preset["value"]);
            }
            
            bool stackprotect_check() {
                this->stackprotect_count++;
            
                if (this->stackprotect_count > 128) {
                    console->log("STACK OVERFLOW DETECTED - stopped processing branch !");
                    return true;
                }
            
                return false;
            }
            
            void updateTime(MillisecondTime time) {
                this->_currentTime = time;
                this->sampleOffsetIntoNextAudioBuffer = (SampleIndex)(rnbo_fround(this->msToSamps(time - this->getEngine()->getCurrentTime(), this->sr)));
            
                if (this->sampleOffsetIntoNextAudioBuffer >= (SampleIndex)(this->vs))
                    this->sampleOffsetIntoNextAudioBuffer = (SampleIndex)(this->vs) - 1;
            
                if (this->sampleOffsetIntoNextAudioBuffer < 0)
                    this->sampleOffsetIntoNextAudioBuffer = 0;
            }
            
            void assign_defaults()
            {
                numberobj_01_value = 0;
                numberobj_01_value_setter(numberobj_01_value);
                scale_01_inlow = 0;
                scale_01_inhigh = 50;
                scale_01_outlow = 0;
                scale_01_outhigh = 50;
                scale_01_power = 1;
                numberobj_02_value = 0;
                numberobj_02_value_setter(numberobj_02_value);
                numberobj_03_value = 0;
                numberobj_03_value_setter(numberobj_03_value);
                split_01_input = 0;
                split_01_min = 0;
                split_01_max = 50;
                numberobj_04_value = 0;
                numberobj_04_value_setter(numberobj_04_value);
                numberobj_05_value = 0;
                numberobj_05_value_setter(numberobj_05_value);
                scale_02_inlow = 50;
                scale_02_inhigh = 100;
                scale_02_outlow = 50;
                scale_02_outhigh = 100;
                scale_02_power = 1;
                _currentTime = 0;
                audioProcessSampleCount = 0;
                sampleOffsetIntoNextAudioBuffer = 0;
                zeroBuffer = nullptr;
                dummyBuffer = nullptr;
                didAllocateSignals = 0;
                vs = 0;
                maxvs = 0;
                sr = 44100;
                invsr = 0.00002267573696;
                numberobj_01_currentFormat = 6;
                numberobj_01_lastValue = 0;
                numberobj_02_currentFormat = 6;
                numberobj_02_lastValue = 0;
                numberobj_03_currentFormat = 6;
                numberobj_03_lastValue = 0;
                numberobj_04_currentFormat = 6;
                numberobj_04_lastValue = 0;
                numberobj_05_currentFormat = 6;
                numberobj_05_lastValue = 0;
                stackprotect_count = 0;
                _voiceIndex = 0;
                _noteNumber = 0;
                isMuted = 1;
                parameterOffset = 0;
            }
            
            // member variables
            
                number numberobj_01_value;
                list scale_01_input;
                number scale_01_inlow;
                number scale_01_inhigh;
                number scale_01_outlow;
                number scale_01_outhigh;
                number scale_01_power;
                list scale_01_out;
                number numberobj_02_value;
                number numberobj_03_value;
                number split_01_input;
                number split_01_min;
                number split_01_max;
                number numberobj_04_value;
                number numberobj_05_value;
                list scale_02_input;
                number scale_02_inlow;
                number scale_02_inhigh;
                number scale_02_outlow;
                number scale_02_outhigh;
                number scale_02_power;
                list scale_02_out;
                MillisecondTime _currentTime;
                UInt64 audioProcessSampleCount;
                SampleIndex sampleOffsetIntoNextAudioBuffer;
                signal zeroBuffer;
                signal dummyBuffer;
                bool didAllocateSignals;
                Index vs;
                Index maxvs;
                number sr;
                number invsr;
                Int numberobj_01_currentFormat;
                number numberobj_01_lastValue;
                Int numberobj_02_currentFormat;
                number numberobj_02_lastValue;
                Int numberobj_03_currentFormat;
                number numberobj_03_lastValue;
                Int numberobj_04_currentFormat;
                number numberobj_04_lastValue;
                Int numberobj_05_currentFormat;
                number numberobj_05_lastValue;
                number stackprotect_count;
                Index _voiceIndex;
                Int _noteNumber;
                Index isMuted;
                ParameterIndex parameterOffset;
            
    };
    
    class RNBOSubpatcher_641 : public PatcherInterfaceImpl {
            
            friend class RNBOSubpatcher_655;
            friend class LoFiDrifter;
            
            public:
            
            RNBOSubpatcher_641()
            {
            }
            
            ~RNBOSubpatcher_641()
            {
            }
            
            virtual RNBOSubpatcher_655* getPatcher() const {
                return static_cast<RNBOSubpatcher_655 *>(_parentPatcher);
            }
            
            LoFiDrifter* getTopLevelPatcher() {
                return this->getPatcher()->getTopLevelPatcher();
            }
            
            void cancelClockEvents()
            {
            }
            
            Index voice() {
                return this->_voiceIndex;
            }
            
            number random(number low, number high) {
                number range = high - low;
                return globalrandom() * range + low;
            }
            
            Index getNumMidiInputPorts() const {
                return 0;
            }
            
            void processMidiEvent(MillisecondTime , int , ConstByteArray , Index ) {}
            
            Index getNumMidiOutputPorts() const {
                return 0;
            }
            
            void process(
                const SampleValue * const* inputs,
                Index numInputs,
                SampleValue * const* outputs,
                Index numOutputs,
                Index n
            ) {
                RNBO_UNUSED(numInputs);
                RNBO_UNUSED(inputs);
                this->vs = n;
                this->updateTime(this->getEngine()->getCurrentTime());
                SampleValue * out1 = (numOutputs >= 1 && outputs[0] ? outputs[0] : this->dummyBuffer);
                SampleValue * out2 = (numOutputs >= 2 && outputs[1] ? outputs[1] : this->dummyBuffer);
                this->noise_tilde_01_perform(this->signals[0], n);
                this->pink_tilde_01_perform(this->signals[1], n);
                this->dspexpr_01_perform(this->signals[0], this->signals[1], out1, n);
                this->noise_tilde_02_perform(this->signals[1], n);
                this->pink_tilde_02_perform(this->signals[0], n);
                this->dspexpr_02_perform(this->signals[1], this->signals[0], out2, n);
                this->stackprotect_perform(n);
                this->audioProcessSampleCount += this->vs;
            }
            
            void prepareToProcess(number sampleRate, Index maxBlockSize, bool force) {
                if (this->maxvs < maxBlockSize || !this->didAllocateSignals) {
                    Index i;
            
                    for (i = 0; i < 2; i++) {
                        this->signals[i] = resizeSignal(this->signals[i], this->maxvs, maxBlockSize);
                    }
            
                    this->zeroBuffer = resizeSignal(this->zeroBuffer, this->maxvs, maxBlockSize);
                    this->dummyBuffer = resizeSignal(this->dummyBuffer, this->maxvs, maxBlockSize);
                    this->didAllocateSignals = true;
                }
            
                const bool sampleRateChanged = sampleRate != this->sr;
                const bool maxvsChanged = maxBlockSize != this->maxvs;
                const bool forceDSPSetup = sampleRateChanged || maxvsChanged || force;
            
                if (sampleRateChanged || maxvsChanged) {
                    this->vs = maxBlockSize;
                    this->maxvs = maxBlockSize;
                    this->sr = sampleRate;
                    this->invsr = 1 / sampleRate;
                }
            
                RNBO_UNUSED(forceDSPSetup);
            
                if (sampleRateChanged)
                    this->onSampleRateChanged(sampleRate);
            }
            
            void setProbingTarget(MessageTag id) {
                switch (id) {
                default:
                    {
                    this->setProbingIndex(-1);
                    break;
                    }
                }
            }
            
            void setProbingIndex(ProbingIndex ) {}
            
            Index getProbingChannels(MessageTag outletId) const {
                RNBO_UNUSED(outletId);
                return 0;
            }
            
            Index getIsMuted()  {
                return this->isMuted;
            }
            
            void setIsMuted(Index v)  {
                this->isMuted = v;
            }
            
            void onSampleRateChanged(double ) {}
            
            Index getPatcherSerial() const {
                return 0;
            }
            
            void getState(PatcherStateInterface& ) {}
            
            void setState() {}
            
            void getPreset(PatcherStateInterface& ) {}
            
            void setParameterValue(ParameterIndex , ParameterValue , MillisecondTime ) {}
            
            void processParameterEvent(ParameterIndex index, ParameterValue value, MillisecondTime time) {
                this->setParameterValue(index, value, time);
            }
            
            void processParameterBangEvent(ParameterIndex index, MillisecondTime time) {
                this->setParameterValue(index, this->getParameterValue(index), time);
            }
            
            void processNormalizedParameterEvent(ParameterIndex index, ParameterValue value, MillisecondTime time) {
                this->setParameterValueNormalized(index, value, time);
            }
            
            ParameterValue getParameterValue(ParameterIndex index)  {
                switch (index) {
                default:
                    {
                    return 0;
                    }
                }
            }
            
            ParameterIndex getNumSignalInParameters() const {
                return 0;
            }
            
            ParameterIndex getNumSignalOutParameters() const {
                return 0;
            }
            
            ParameterIndex getNumParameters() const {
                return 0;
            }
            
            ConstCharPointer getParameterName(ParameterIndex index) const {
                switch (index) {
                default:
                    {
                    return "bogus";
                    }
                }
            }
            
            ConstCharPointer getParameterId(ParameterIndex index) const {
                switch (index) {
                default:
                    {
                    return "bogus";
                    }
                }
            }
            
            void getParameterInfo(ParameterIndex , ParameterInfo * ) const {}
            
            void sendParameter(ParameterIndex index, bool ignoreValue) {
                this->getPatcher()->sendParameter(index + this->parameterOffset, ignoreValue);
            }
            
            void setParameterOffset(ParameterIndex offset) {
                this->parameterOffset = offset;
            }
            
            ParameterValue applyStepsToNormalizedParameterValue(ParameterValue normalizedValue, int steps) const {
                if (steps == 1) {
                    if (normalizedValue > 0) {
                        normalizedValue = 1.;
                    }
                } else {
                    ParameterValue oneStep = (number)1. / (steps - 1);
                    ParameterValue numberOfSteps = rnbo_fround(normalizedValue / oneStep * 1 / (number)1) * (number)1;
                    normalizedValue = numberOfSteps * oneStep;
                }
            
                return normalizedValue;
            }
            
            ParameterValue convertToNormalizedParameterValue(ParameterIndex index, ParameterValue value) const {
                switch (index) {
                default:
                    {
                    return value;
                    }
                }
            }
            
            ParameterValue convertFromNormalizedParameterValue(ParameterIndex index, ParameterValue value) const {
                value = (value < 0 ? 0 : (value > 1 ? 1 : value));
            
                switch (index) {
                default:
                    {
                    return value;
                    }
                }
            }
            
            ParameterValue constrainParameterValue(ParameterIndex index, ParameterValue value) const {
                switch (index) {
                default:
                    {
                    return value;
                    }
                }
            }
            
            void scheduleParamInit(ParameterIndex index, Index order) {
                this->getPatcher()->scheduleParamInit(index + this->parameterOffset, order);
            }
            
            void processClockEvent(MillisecondTime , ClockId , bool , ParameterValue ) {}
            
            void processOutletAtCurrentTime(EngineLink* , OutletIndex , ParameterValue ) {}
            
            void processOutletEvent(
                EngineLink* sender,
                OutletIndex index,
                ParameterValue value,
                MillisecondTime time
            ) {
                this->updateTime(time);
                this->processOutletAtCurrentTime(sender, index, value);
            }
            
            void processNumMessage(MessageTag , MessageTag , MillisecondTime , number ) {}
            
            void processListMessage(MessageTag , MessageTag , MillisecondTime , const list& ) {}
            
            void processBangMessage(MessageTag , MessageTag , MillisecondTime ) {}
            
            MessageTagInfo resolveTag(MessageTag tag) const {
                switch (tag) {
            
                }
            
                return nullptr;
            }
            
            DataRef* getDataRef(DataRefIndex index)  {
                switch (index) {
                case 1:
                    {
                    return addressOf(this->pink_tilde_01_rowsobj);
                    break;
                    }
                case 2:
                    {
                    return addressOf(this->pink_tilde_02_rowsobj);
                    break;
                    }
                default:
                    {
                    return nullptr;
                    }
                }
            }
            
            DataRefIndex getNumDataRefs() const {
                return 2;
            }
            
            void fillDataRef(DataRefIndex , DataRef& ) {}
            
            void zeroDataRef(DataRef& ref) {
                ref->setZero();
            }
            
            void processDataViewUpdate(DataRefIndex index, MillisecondTime time) {
                this->updateTime(time);
            
                if (index == 1) {
                    this->pink_tilde_01_rows = new IntBuffer(this->pink_tilde_01_rowsobj);
                }
            
                if (index == 2) {
                    this->pink_tilde_02_rows = new IntBuffer(this->pink_tilde_02_rowsobj);
                }
            }
            
            void initialize() {
                this->pink_tilde_01_rowsobj = initDataRef("pink_tilde_01_rowsobj", true, nullptr, "buffer~");
                this->pink_tilde_02_rowsobj = initDataRef("pink_tilde_02_rowsobj", true, nullptr, "buffer~");
                this->assign_defaults();
                this->setState();
                this->pink_tilde_01_rowsobj->setIndex(1);
                this->pink_tilde_01_rows = new IntBuffer(this->pink_tilde_01_rowsobj);
                this->pink_tilde_02_rowsobj->setIndex(2);
                this->pink_tilde_02_rows = new IntBuffer(this->pink_tilde_02_rowsobj);
            }
            
            protected:
            
            number msToSamps(MillisecondTime ms, number sampleRate) {
                return ms * sampleRate * 0.001;
            }
            
            MillisecondTime sampsToMs(SampleIndex samps) {
                return samps * (this->invsr * 1000);
            }
            
            Index getMaxBlockSize() const {
                return this->maxvs;
            }
            
            number getSampleRate() const {
                return this->sr;
            }
            
            bool hasFixedVectorSize() const {
                return false;
            }
            
            Index getNumInputChannels() const {
                return 0;
            }
            
            Index getNumOutputChannels() const {
                return 2;
            }
            
            void initializeObjects() {
                this->noise_tilde_01_init();
                this->pink_tilde_01_init();
                this->noise_tilde_02_init();
                this->pink_tilde_02_init();
            }
            
            void sendOutlet(OutletIndex index, ParameterValue value) {
                this->getEngine()->sendOutlet(this, index, value);
            }
            
            void startup() {}
            
            void allocateDataRefs() {
                this->pink_tilde_01_rows->requestSize(16);
                this->pink_tilde_02_rows->requestSize(16);
                this->pink_tilde_01_rows = this->pink_tilde_01_rows->allocateIfNeeded();
            
                if (this->pink_tilde_01_rowsobj->hasRequestedSize()) {
                    if (this->pink_tilde_01_rowsobj->wantsFill())
                        this->zeroDataRef(this->pink_tilde_01_rowsobj);
            
                    this->getEngine()->sendDataRefUpdated(1);
                }
            
                this->pink_tilde_02_rows = this->pink_tilde_02_rows->allocateIfNeeded();
            
                if (this->pink_tilde_02_rowsobj->hasRequestedSize()) {
                    if (this->pink_tilde_02_rowsobj->wantsFill())
                        this->zeroDataRef(this->pink_tilde_02_rowsobj);
            
                    this->getEngine()->sendDataRefUpdated(2);
                }
            }
            
            void noise_tilde_01_perform(SampleValue * out1, Index n) {
                auto __noise_tilde_01_state = this->noise_tilde_01_state;
                Index i;
            
                for (i = 0; i < n; i++) {
                    out1[(Index)i] = xoshiro_next(__noise_tilde_01_state);
                }
            }
            
            void pink_tilde_01_perform(SampleValue * out1, Index n) {
                auto __pink_tilde_01_numRows = this->pink_tilde_01_numRows;
                auto __pink_tilde_01_runningSum = this->pink_tilde_01_runningSum;
                auto __pink_tilde_01_indexMask = this->pink_tilde_01_indexMask;
                auto __pink_tilde_01_index = this->pink_tilde_01_index;
                number tmp = 0x007fffff;
                Index i;
            
                for (i = 0; i < n; i++) {
                    int newRandom;
                    int sum;
                    __pink_tilde_01_index = (BinOpInt)((BinOpInt)(__pink_tilde_01_index + 1) & __pink_tilde_01_indexMask);
            
                    if (__pink_tilde_01_index != 0) {
                        int numZeros = 0;
                        int n = (int)(__pink_tilde_01_index);
            
                        while (((BinOpInt)((BinOpInt)n & (BinOpInt)1)) == 0) {
                            n = (BinOpInt)((BinOpInt)n >> imod_nocast((UBinOpInt)1, 32));
                            numZeros++;
                        }
            
                        __pink_tilde_01_runningSum -= this->pink_tilde_01_rows[(Index)numZeros];
                        newRandom = (BinOpInt)((BinOpInt)this->pink_tilde_01_generateRandomNumber() & (BinOpInt)0x007fffff);
                        __pink_tilde_01_runningSum += newRandom;
                        this->pink_tilde_01_rows[(Index)numZeros] = newRandom;
                    }
            
                    newRandom = (BinOpInt)((BinOpInt)this->pink_tilde_01_generateRandomNumber() & (BinOpInt)0x007fffff);
                    sum = __pink_tilde_01_runningSum + newRandom;
                    out1[(Index)i] = sum / (tmp * __pink_tilde_01_numRows) * 2. - 1.;
                }
            
                this->pink_tilde_01_index = __pink_tilde_01_index;
                this->pink_tilde_01_runningSum = __pink_tilde_01_runningSum;
            }
            
            void dspexpr_01_perform(const Sample * in1, const Sample * in2, SampleValue * out1, Index n) {
                Index i;
            
                for (i = 0; i < n; i++) {
                    out1[(Index)i] = in1[(Index)i] * in2[(Index)i];//#map:_###_obj_###_:1
                }
            }
            
            void noise_tilde_02_perform(SampleValue * out1, Index n) {
                auto __noise_tilde_02_state = this->noise_tilde_02_state;
                Index i;
            
                for (i = 0; i < n; i++) {
                    out1[(Index)i] = xoshiro_next(__noise_tilde_02_state);
                }
            }
            
            void pink_tilde_02_perform(SampleValue * out1, Index n) {
                auto __pink_tilde_02_numRows = this->pink_tilde_02_numRows;
                auto __pink_tilde_02_runningSum = this->pink_tilde_02_runningSum;
                auto __pink_tilde_02_indexMask = this->pink_tilde_02_indexMask;
                auto __pink_tilde_02_index = this->pink_tilde_02_index;
                number tmp = 0x007fffff;
                Index i;
            
                for (i = 0; i < n; i++) {
                    int newRandom;
                    int sum;
                    __pink_tilde_02_index = (BinOpInt)((BinOpInt)(__pink_tilde_02_index + 1) & __pink_tilde_02_indexMask);
            
                    if (__pink_tilde_02_index != 0) {
                        int numZeros = 0;
                        int n = (int)(__pink_tilde_02_index);
            
                        while (((BinOpInt)((BinOpInt)n & (BinOpInt)1)) == 0) {
                            n = (BinOpInt)((BinOpInt)n >> imod_nocast((UBinOpInt)1, 32));
                            numZeros++;
                        }
            
                        __pink_tilde_02_runningSum -= this->pink_tilde_02_rows[(Index)numZeros];
                        newRandom = (BinOpInt)((BinOpInt)this->pink_tilde_02_generateRandomNumber() & (BinOpInt)0x007fffff);
                        __pink_tilde_02_runningSum += newRandom;
                        this->pink_tilde_02_rows[(Index)numZeros] = newRandom;
                    }
            
                    newRandom = (BinOpInt)((BinOpInt)this->pink_tilde_02_generateRandomNumber() & (BinOpInt)0x007fffff);
                    sum = __pink_tilde_02_runningSum + newRandom;
                    out1[(Index)i] = sum / (tmp * __pink_tilde_02_numRows) * 2. - 1.;
                }
            
                this->pink_tilde_02_index = __pink_tilde_02_index;
                this->pink_tilde_02_runningSum = __pink_tilde_02_runningSum;
            }
            
            void dspexpr_02_perform(const Sample * in1, const Sample * in2, SampleValue * out1, Index n) {
                Index i;
            
                for (i = 0; i < n; i++) {
                    out1[(Index)i] = in1[(Index)i] * in2[(Index)i];//#map:_###_obj_###_:1
                }
            }
            
            void stackprotect_perform(Index n) {
                RNBO_UNUSED(n);
                auto __stackprotect_count = this->stackprotect_count;
                __stackprotect_count = 0;
                this->stackprotect_count = __stackprotect_count;
            }
            
            void noise_tilde_01_init() {
                this->noise_tilde_01_reset();
            }
            
            void noise_tilde_01_reset() {
                xoshiro_reset(
                    systemticks() + this->voice() + this->random(0, 10000),
                    this->noise_tilde_01_state
                );
            }
            
            void pink_tilde_01_init() {
                this->pink_tilde_01_last = systemticks();
                this->pink_tilde_01_index = 0;
                this->pink_tilde_01_indexMask = ((BinOpInt)((BinOpInt)1 << imod_nocast((UBinOpInt)this->pink_tilde_01_numRows, 32))) - 1;
                number tmp = this->pink_tilde_01_randomShift - 1;
                this->pink_tilde_01_scalar = (number)1 / ((this->pink_tilde_01_numRows + 1) * ((BinOpInt)((BinOpInt)1 << imod_nocast((UBinOpInt)tmp, 32))));
                this->pink_tilde_01_runningSum = 0;
            }
            
            unsigned int pink_tilde_01_generateRandomNumber() {
                this->pink_tilde_01_last = (BinOpInt)((BinOpInt)(rnbo_imul(this->pink_tilde_01_last, 196314165) + 907633515) | (BinOpInt)0);
                int tmp = (int)(this->pink_tilde_01_last);
                return tmp;
            }
            
            void noise_tilde_02_init() {
                this->noise_tilde_02_reset();
            }
            
            void noise_tilde_02_reset() {
                xoshiro_reset(
                    systemticks() + this->voice() + this->random(0, 10000),
                    this->noise_tilde_02_state
                );
            }
            
            void pink_tilde_02_init() {
                this->pink_tilde_02_last = systemticks();
                this->pink_tilde_02_index = 0;
                this->pink_tilde_02_indexMask = ((BinOpInt)((BinOpInt)1 << imod_nocast((UBinOpInt)this->pink_tilde_02_numRows, 32))) - 1;
                number tmp = this->pink_tilde_02_randomShift - 1;
                this->pink_tilde_02_scalar = (number)1 / ((this->pink_tilde_02_numRows + 1) * ((BinOpInt)((BinOpInt)1 << imod_nocast((UBinOpInt)tmp, 32))));
                this->pink_tilde_02_runningSum = 0;
            }
            
            unsigned int pink_tilde_02_generateRandomNumber() {
                this->pink_tilde_02_last = (BinOpInt)((BinOpInt)(rnbo_imul(this->pink_tilde_02_last, 196314165) + 907633515) | (BinOpInt)0);
                int tmp = (int)(this->pink_tilde_02_last);
                return tmp;
            }
            
            bool stackprotect_check() {
                this->stackprotect_count++;
            
                if (this->stackprotect_count > 128) {
                    console->log("STACK OVERFLOW DETECTED - stopped processing branch !");
                    return true;
                }
            
                return false;
            }
            
            void updateTime(MillisecondTime time) {
                this->_currentTime = time;
                this->sampleOffsetIntoNextAudioBuffer = (SampleIndex)(rnbo_fround(this->msToSamps(time - this->getEngine()->getCurrentTime(), this->sr)));
            
                if (this->sampleOffsetIntoNextAudioBuffer >= (SampleIndex)(this->vs))
                    this->sampleOffsetIntoNextAudioBuffer = (SampleIndex)(this->vs) - 1;
            
                if (this->sampleOffsetIntoNextAudioBuffer < 0)
                    this->sampleOffsetIntoNextAudioBuffer = 0;
            }
            
            void assign_defaults()
            {
                dspexpr_01_in1 = 0;
                dspexpr_01_in2 = 0;
                dspexpr_02_in1 = 0;
                dspexpr_02_in2 = 0;
                _currentTime = 0;
                audioProcessSampleCount = 0;
                sampleOffsetIntoNextAudioBuffer = 0;
                zeroBuffer = nullptr;
                dummyBuffer = nullptr;
                signals[0] = nullptr;
                signals[1] = nullptr;
                didAllocateSignals = 0;
                vs = 0;
                maxvs = 0;
                sr = 44100;
                invsr = 0.00002267573696;
                pink_tilde_01_randomShift = 8;
                pink_tilde_01_numRows = 16;
                pink_tilde_02_randomShift = 8;
                pink_tilde_02_numRows = 16;
                stackprotect_count = 0;
                _voiceIndex = 0;
                _noteNumber = 0;
                isMuted = 1;
                parameterOffset = 0;
            }
            
            // member variables
            
                number dspexpr_01_in1;
                number dspexpr_01_in2;
                number dspexpr_02_in1;
                number dspexpr_02_in2;
                MillisecondTime _currentTime;
                UInt64 audioProcessSampleCount;
                SampleIndex sampleOffsetIntoNextAudioBuffer;
                signal zeroBuffer;
                signal dummyBuffer;
                SampleValue * signals[2];
                bool didAllocateSignals;
                Index vs;
                Index maxvs;
                number sr;
                number invsr;
                UInt noise_tilde_01_state[4] = { };
                unsigned int pink_tilde_01_last;
                int pink_tilde_01_randomShift;
                number pink_tilde_01_numRows;
                IntBufferRef pink_tilde_01_rows;
                int pink_tilde_01_runningSum;
                int pink_tilde_01_index;
                int pink_tilde_01_indexMask;
                number pink_tilde_01_scalar;
                UInt noise_tilde_02_state[4] = { };
                unsigned int pink_tilde_02_last;
                int pink_tilde_02_randomShift;
                number pink_tilde_02_numRows;
                IntBufferRef pink_tilde_02_rows;
                int pink_tilde_02_runningSum;
                int pink_tilde_02_index;
                int pink_tilde_02_indexMask;
                number pink_tilde_02_scalar;
                number stackprotect_count;
                DataRef pink_tilde_01_rowsobj;
                DataRef pink_tilde_02_rowsobj;
                Index _voiceIndex;
                Int _noteNumber;
                Index isMuted;
                ParameterIndex parameterOffset;
            
    };
    
    class RNBOSubpatcher_642 : public PatcherInterfaceImpl {
            
            friend class RNBOSubpatcher_655;
            friend class LoFiDrifter;
            
            public:
            
            RNBOSubpatcher_642()
            {
            }
            
            ~RNBOSubpatcher_642()
            {
            }
            
            virtual RNBOSubpatcher_655* getPatcher() const {
                return static_cast<RNBOSubpatcher_655 *>(_parentPatcher);
            }
            
            LoFiDrifter* getTopLevelPatcher() {
                return this->getPatcher()->getTopLevelPatcher();
            }
            
            void cancelClockEvents()
            {
            }
            
            Index voice() {
                return this->_voiceIndex;
            }
            
            number random(number low, number high) {
                number range = high - low;
                return globalrandom() * range + low;
            }
            
            Index getNumMidiInputPorts() const {
                return 0;
            }
            
            void processMidiEvent(MillisecondTime , int , ConstByteArray , Index ) {}
            
            Index getNumMidiOutputPorts() const {
                return 0;
            }
            
            void process(
                const SampleValue * const* inputs,
                Index numInputs,
                SampleValue * const* outputs,
                Index numOutputs,
                Index n
            ) {
                RNBO_UNUSED(numInputs);
                RNBO_UNUSED(inputs);
                this->vs = n;
                this->updateTime(this->getEngine()->getCurrentTime());
                SampleValue * out1 = (numOutputs >= 1 && outputs[0] ? outputs[0] : this->dummyBuffer);
                SampleValue * out2 = (numOutputs >= 2 && outputs[1] ? outputs[1] : this->dummyBuffer);
                this->noise_tilde_03_perform(this->signals[0], n);
                this->pink_tilde_03_perform(this->signals[1], n);
                this->dspexpr_03_perform(this->signals[0], this->signals[1], out1, n);
                this->noise_tilde_04_perform(this->signals[1], n);
                this->pink_tilde_04_perform(this->signals[0], n);
                this->dspexpr_04_perform(this->signals[1], this->signals[0], out2, n);
                this->stackprotect_perform(n);
                this->audioProcessSampleCount += this->vs;
            }
            
            void prepareToProcess(number sampleRate, Index maxBlockSize, bool force) {
                if (this->maxvs < maxBlockSize || !this->didAllocateSignals) {
                    Index i;
            
                    for (i = 0; i < 2; i++) {
                        this->signals[i] = resizeSignal(this->signals[i], this->maxvs, maxBlockSize);
                    }
            
                    this->zeroBuffer = resizeSignal(this->zeroBuffer, this->maxvs, maxBlockSize);
                    this->dummyBuffer = resizeSignal(this->dummyBuffer, this->maxvs, maxBlockSize);
                    this->didAllocateSignals = true;
                }
            
                const bool sampleRateChanged = sampleRate != this->sr;
                const bool maxvsChanged = maxBlockSize != this->maxvs;
                const bool forceDSPSetup = sampleRateChanged || maxvsChanged || force;
            
                if (sampleRateChanged || maxvsChanged) {
                    this->vs = maxBlockSize;
                    this->maxvs = maxBlockSize;
                    this->sr = sampleRate;
                    this->invsr = 1 / sampleRate;
                }
            
                RNBO_UNUSED(forceDSPSetup);
            
                if (sampleRateChanged)
                    this->onSampleRateChanged(sampleRate);
            }
            
            void setProbingTarget(MessageTag id) {
                switch (id) {
                default:
                    {
                    this->setProbingIndex(-1);
                    break;
                    }
                }
            }
            
            void setProbingIndex(ProbingIndex ) {}
            
            Index getProbingChannels(MessageTag outletId) const {
                RNBO_UNUSED(outletId);
                return 0;
            }
            
            Index getIsMuted()  {
                return this->isMuted;
            }
            
            void setIsMuted(Index v)  {
                this->isMuted = v;
            }
            
            void onSampleRateChanged(double ) {}
            
            Index getPatcherSerial() const {
                return 0;
            }
            
            void getState(PatcherStateInterface& ) {}
            
            void setState() {}
            
            void getPreset(PatcherStateInterface& ) {}
            
            void setParameterValue(ParameterIndex , ParameterValue , MillisecondTime ) {}
            
            void processParameterEvent(ParameterIndex index, ParameterValue value, MillisecondTime time) {
                this->setParameterValue(index, value, time);
            }
            
            void processParameterBangEvent(ParameterIndex index, MillisecondTime time) {
                this->setParameterValue(index, this->getParameterValue(index), time);
            }
            
            void processNormalizedParameterEvent(ParameterIndex index, ParameterValue value, MillisecondTime time) {
                this->setParameterValueNormalized(index, value, time);
            }
            
            ParameterValue getParameterValue(ParameterIndex index)  {
                switch (index) {
                default:
                    {
                    return 0;
                    }
                }
            }
            
            ParameterIndex getNumSignalInParameters() const {
                return 0;
            }
            
            ParameterIndex getNumSignalOutParameters() const {
                return 0;
            }
            
            ParameterIndex getNumParameters() const {
                return 0;
            }
            
            ConstCharPointer getParameterName(ParameterIndex index) const {
                switch (index) {
                default:
                    {
                    return "bogus";
                    }
                }
            }
            
            ConstCharPointer getParameterId(ParameterIndex index) const {
                switch (index) {
                default:
                    {
                    return "bogus";
                    }
                }
            }
            
            void getParameterInfo(ParameterIndex , ParameterInfo * ) const {}
            
            void sendParameter(ParameterIndex index, bool ignoreValue) {
                this->getPatcher()->sendParameter(index + this->parameterOffset, ignoreValue);
            }
            
            void setParameterOffset(ParameterIndex offset) {
                this->parameterOffset = offset;
            }
            
            ParameterValue applyStepsToNormalizedParameterValue(ParameterValue normalizedValue, int steps) const {
                if (steps == 1) {
                    if (normalizedValue > 0) {
                        normalizedValue = 1.;
                    }
                } else {
                    ParameterValue oneStep = (number)1. / (steps - 1);
                    ParameterValue numberOfSteps = rnbo_fround(normalizedValue / oneStep * 1 / (number)1) * (number)1;
                    normalizedValue = numberOfSteps * oneStep;
                }
            
                return normalizedValue;
            }
            
            ParameterValue convertToNormalizedParameterValue(ParameterIndex index, ParameterValue value) const {
                switch (index) {
                default:
                    {
                    return value;
                    }
                }
            }
            
            ParameterValue convertFromNormalizedParameterValue(ParameterIndex index, ParameterValue value) const {
                value = (value < 0 ? 0 : (value > 1 ? 1 : value));
            
                switch (index) {
                default:
                    {
                    return value;
                    }
                }
            }
            
            ParameterValue constrainParameterValue(ParameterIndex index, ParameterValue value) const {
                switch (index) {
                default:
                    {
                    return value;
                    }
                }
            }
            
            void scheduleParamInit(ParameterIndex index, Index order) {
                this->getPatcher()->scheduleParamInit(index + this->parameterOffset, order);
            }
            
            void processClockEvent(MillisecondTime , ClockId , bool , ParameterValue ) {}
            
            void processOutletAtCurrentTime(EngineLink* , OutletIndex , ParameterValue ) {}
            
            void processOutletEvent(
                EngineLink* sender,
                OutletIndex index,
                ParameterValue value,
                MillisecondTime time
            ) {
                this->updateTime(time);
                this->processOutletAtCurrentTime(sender, index, value);
            }
            
            void processNumMessage(MessageTag , MessageTag , MillisecondTime , number ) {}
            
            void processListMessage(MessageTag , MessageTag , MillisecondTime , const list& ) {}
            
            void processBangMessage(MessageTag , MessageTag , MillisecondTime ) {}
            
            MessageTagInfo resolveTag(MessageTag tag) const {
                switch (tag) {
            
                }
            
                return nullptr;
            }
            
            DataRef* getDataRef(DataRefIndex index)  {
                switch (index) {
                case 1:
                    {
                    return addressOf(this->pink_tilde_03_rowsobj);
                    break;
                    }
                case 2:
                    {
                    return addressOf(this->pink_tilde_04_rowsobj);
                    break;
                    }
                default:
                    {
                    return nullptr;
                    }
                }
            }
            
            DataRefIndex getNumDataRefs() const {
                return 2;
            }
            
            void fillDataRef(DataRefIndex , DataRef& ) {}
            
            void zeroDataRef(DataRef& ref) {
                ref->setZero();
            }
            
            void processDataViewUpdate(DataRefIndex index, MillisecondTime time) {
                this->updateTime(time);
            
                if (index == 1) {
                    this->pink_tilde_03_rows = new IntBuffer(this->pink_tilde_03_rowsobj);
                }
            
                if (index == 2) {
                    this->pink_tilde_04_rows = new IntBuffer(this->pink_tilde_04_rowsobj);
                }
            }
            
            void initialize() {
                this->pink_tilde_03_rowsobj = initDataRef("pink_tilde_03_rowsobj", true, nullptr, "buffer~");
                this->pink_tilde_04_rowsobj = initDataRef("pink_tilde_04_rowsobj", true, nullptr, "buffer~");
                this->assign_defaults();
                this->setState();
                this->pink_tilde_03_rowsobj->setIndex(1);
                this->pink_tilde_03_rows = new IntBuffer(this->pink_tilde_03_rowsobj);
                this->pink_tilde_04_rowsobj->setIndex(2);
                this->pink_tilde_04_rows = new IntBuffer(this->pink_tilde_04_rowsobj);
            }
            
            protected:
            
            number msToSamps(MillisecondTime ms, number sampleRate) {
                return ms * sampleRate * 0.001;
            }
            
            MillisecondTime sampsToMs(SampleIndex samps) {
                return samps * (this->invsr * 1000);
            }
            
            Index getMaxBlockSize() const {
                return this->maxvs;
            }
            
            number getSampleRate() const {
                return this->sr;
            }
            
            bool hasFixedVectorSize() const {
                return false;
            }
            
            Index getNumInputChannels() const {
                return 0;
            }
            
            Index getNumOutputChannels() const {
                return 2;
            }
            
            void initializeObjects() {
                this->noise_tilde_03_init();
                this->pink_tilde_03_init();
                this->noise_tilde_04_init();
                this->pink_tilde_04_init();
            }
            
            void sendOutlet(OutletIndex index, ParameterValue value) {
                this->getEngine()->sendOutlet(this, index, value);
            }
            
            void startup() {}
            
            void allocateDataRefs() {
                this->pink_tilde_03_rows->requestSize(16);
                this->pink_tilde_04_rows->requestSize(16);
                this->pink_tilde_03_rows = this->pink_tilde_03_rows->allocateIfNeeded();
            
                if (this->pink_tilde_03_rowsobj->hasRequestedSize()) {
                    if (this->pink_tilde_03_rowsobj->wantsFill())
                        this->zeroDataRef(this->pink_tilde_03_rowsobj);
            
                    this->getEngine()->sendDataRefUpdated(1);
                }
            
                this->pink_tilde_04_rows = this->pink_tilde_04_rows->allocateIfNeeded();
            
                if (this->pink_tilde_04_rowsobj->hasRequestedSize()) {
                    if (this->pink_tilde_04_rowsobj->wantsFill())
                        this->zeroDataRef(this->pink_tilde_04_rowsobj);
            
                    this->getEngine()->sendDataRefUpdated(2);
                }
            }
            
            void noise_tilde_03_perform(SampleValue * out1, Index n) {
                auto __noise_tilde_03_state = this->noise_tilde_03_state;
                Index i;
            
                for (i = 0; i < n; i++) {
                    out1[(Index)i] = xoshiro_next(__noise_tilde_03_state);
                }
            }
            
            void pink_tilde_03_perform(SampleValue * out1, Index n) {
                auto __pink_tilde_03_numRows = this->pink_tilde_03_numRows;
                auto __pink_tilde_03_runningSum = this->pink_tilde_03_runningSum;
                auto __pink_tilde_03_indexMask = this->pink_tilde_03_indexMask;
                auto __pink_tilde_03_index = this->pink_tilde_03_index;
                number tmp = 0x007fffff;
                Index i;
            
                for (i = 0; i < n; i++) {
                    int newRandom;
                    int sum;
                    __pink_tilde_03_index = (BinOpInt)((BinOpInt)(__pink_tilde_03_index + 1) & __pink_tilde_03_indexMask);
            
                    if (__pink_tilde_03_index != 0) {
                        int numZeros = 0;
                        int n = (int)(__pink_tilde_03_index);
            
                        while (((BinOpInt)((BinOpInt)n & (BinOpInt)1)) == 0) {
                            n = (BinOpInt)((BinOpInt)n >> imod_nocast((UBinOpInt)1, 32));
                            numZeros++;
                        }
            
                        __pink_tilde_03_runningSum -= this->pink_tilde_03_rows[(Index)numZeros];
                        newRandom = (BinOpInt)((BinOpInt)this->pink_tilde_03_generateRandomNumber() & (BinOpInt)0x007fffff);
                        __pink_tilde_03_runningSum += newRandom;
                        this->pink_tilde_03_rows[(Index)numZeros] = newRandom;
                    }
            
                    newRandom = (BinOpInt)((BinOpInt)this->pink_tilde_03_generateRandomNumber() & (BinOpInt)0x007fffff);
                    sum = __pink_tilde_03_runningSum + newRandom;
                    out1[(Index)i] = sum / (tmp * __pink_tilde_03_numRows) * 2. - 1.;
                }
            
                this->pink_tilde_03_index = __pink_tilde_03_index;
                this->pink_tilde_03_runningSum = __pink_tilde_03_runningSum;
            }
            
            void dspexpr_03_perform(const Sample * in1, const Sample * in2, SampleValue * out1, Index n) {
                Index i;
            
                for (i = 0; i < n; i++) {
                    out1[(Index)i] = in1[(Index)i] * in2[(Index)i];//#map:_###_obj_###_:1
                }
            }
            
            void noise_tilde_04_perform(SampleValue * out1, Index n) {
                auto __noise_tilde_04_state = this->noise_tilde_04_state;
                Index i;
            
                for (i = 0; i < n; i++) {
                    out1[(Index)i] = xoshiro_next(__noise_tilde_04_state);
                }
            }
            
            void pink_tilde_04_perform(SampleValue * out1, Index n) {
                auto __pink_tilde_04_numRows = this->pink_tilde_04_numRows;
                auto __pink_tilde_04_runningSum = this->pink_tilde_04_runningSum;
                auto __pink_tilde_04_indexMask = this->pink_tilde_04_indexMask;
                auto __pink_tilde_04_index = this->pink_tilde_04_index;
                number tmp = 0x007fffff;
                Index i;
            
                for (i = 0; i < n; i++) {
                    int newRandom;
                    int sum;
                    __pink_tilde_04_index = (BinOpInt)((BinOpInt)(__pink_tilde_04_index + 1) & __pink_tilde_04_indexMask);
            
                    if (__pink_tilde_04_index != 0) {
                        int numZeros = 0;
                        int n = (int)(__pink_tilde_04_index);
            
                        while (((BinOpInt)((BinOpInt)n & (BinOpInt)1)) == 0) {
                            n = (BinOpInt)((BinOpInt)n >> imod_nocast((UBinOpInt)1, 32));
                            numZeros++;
                        }
            
                        __pink_tilde_04_runningSum -= this->pink_tilde_04_rows[(Index)numZeros];
                        newRandom = (BinOpInt)((BinOpInt)this->pink_tilde_04_generateRandomNumber() & (BinOpInt)0x007fffff);
                        __pink_tilde_04_runningSum += newRandom;
                        this->pink_tilde_04_rows[(Index)numZeros] = newRandom;
                    }
            
                    newRandom = (BinOpInt)((BinOpInt)this->pink_tilde_04_generateRandomNumber() & (BinOpInt)0x007fffff);
                    sum = __pink_tilde_04_runningSum + newRandom;
                    out1[(Index)i] = sum / (tmp * __pink_tilde_04_numRows) * 2. - 1.;
                }
            
                this->pink_tilde_04_index = __pink_tilde_04_index;
                this->pink_tilde_04_runningSum = __pink_tilde_04_runningSum;
            }
            
            void dspexpr_04_perform(const Sample * in1, const Sample * in2, SampleValue * out1, Index n) {
                Index i;
            
                for (i = 0; i < n; i++) {
                    out1[(Index)i] = in1[(Index)i] * in2[(Index)i];//#map:_###_obj_###_:1
                }
            }
            
            void stackprotect_perform(Index n) {
                RNBO_UNUSED(n);
                auto __stackprotect_count = this->stackprotect_count;
                __stackprotect_count = 0;
                this->stackprotect_count = __stackprotect_count;
            }
            
            void noise_tilde_03_init() {
                this->noise_tilde_03_reset();
            }
            
            void noise_tilde_03_reset() {
                xoshiro_reset(
                    systemticks() + this->voice() + this->random(0, 10000),
                    this->noise_tilde_03_state
                );
            }
            
            void pink_tilde_03_init() {
                this->pink_tilde_03_last = systemticks();
                this->pink_tilde_03_index = 0;
                this->pink_tilde_03_indexMask = ((BinOpInt)((BinOpInt)1 << imod_nocast((UBinOpInt)this->pink_tilde_03_numRows, 32))) - 1;
                number tmp = this->pink_tilde_03_randomShift - 1;
                this->pink_tilde_03_scalar = (number)1 / ((this->pink_tilde_03_numRows + 1) * ((BinOpInt)((BinOpInt)1 << imod_nocast((UBinOpInt)tmp, 32))));
                this->pink_tilde_03_runningSum = 0;
            }
            
            unsigned int pink_tilde_03_generateRandomNumber() {
                this->pink_tilde_03_last = (BinOpInt)((BinOpInt)(rnbo_imul(this->pink_tilde_03_last, 196314165) + 907633515) | (BinOpInt)0);
                int tmp = (int)(this->pink_tilde_03_last);
                return tmp;
            }
            
            void noise_tilde_04_init() {
                this->noise_tilde_04_reset();
            }
            
            void noise_tilde_04_reset() {
                xoshiro_reset(
                    systemticks() + this->voice() + this->random(0, 10000),
                    this->noise_tilde_04_state
                );
            }
            
            void pink_tilde_04_init() {
                this->pink_tilde_04_last = systemticks();
                this->pink_tilde_04_index = 0;
                this->pink_tilde_04_indexMask = ((BinOpInt)((BinOpInt)1 << imod_nocast((UBinOpInt)this->pink_tilde_04_numRows, 32))) - 1;
                number tmp = this->pink_tilde_04_randomShift - 1;
                this->pink_tilde_04_scalar = (number)1 / ((this->pink_tilde_04_numRows + 1) * ((BinOpInt)((BinOpInt)1 << imod_nocast((UBinOpInt)tmp, 32))));
                this->pink_tilde_04_runningSum = 0;
            }
            
            unsigned int pink_tilde_04_generateRandomNumber() {
                this->pink_tilde_04_last = (BinOpInt)((BinOpInt)(rnbo_imul(this->pink_tilde_04_last, 196314165) + 907633515) | (BinOpInt)0);
                int tmp = (int)(this->pink_tilde_04_last);
                return tmp;
            }
            
            bool stackprotect_check() {
                this->stackprotect_count++;
            
                if (this->stackprotect_count > 128) {
                    console->log("STACK OVERFLOW DETECTED - stopped processing branch !");
                    return true;
                }
            
                return false;
            }
            
            void updateTime(MillisecondTime time) {
                this->_currentTime = time;
                this->sampleOffsetIntoNextAudioBuffer = (SampleIndex)(rnbo_fround(this->msToSamps(time - this->getEngine()->getCurrentTime(), this->sr)));
            
                if (this->sampleOffsetIntoNextAudioBuffer >= (SampleIndex)(this->vs))
                    this->sampleOffsetIntoNextAudioBuffer = (SampleIndex)(this->vs) - 1;
            
                if (this->sampleOffsetIntoNextAudioBuffer < 0)
                    this->sampleOffsetIntoNextAudioBuffer = 0;
            }
            
            void assign_defaults()
            {
                dspexpr_03_in1 = 0;
                dspexpr_03_in2 = 0;
                dspexpr_04_in1 = 0;
                dspexpr_04_in2 = 0;
                _currentTime = 0;
                audioProcessSampleCount = 0;
                sampleOffsetIntoNextAudioBuffer = 0;
                zeroBuffer = nullptr;
                dummyBuffer = nullptr;
                signals[0] = nullptr;
                signals[1] = nullptr;
                didAllocateSignals = 0;
                vs = 0;
                maxvs = 0;
                sr = 44100;
                invsr = 0.00002267573696;
                pink_tilde_03_randomShift = 8;
                pink_tilde_03_numRows = 16;
                pink_tilde_04_randomShift = 8;
                pink_tilde_04_numRows = 16;
                stackprotect_count = 0;
                _voiceIndex = 0;
                _noteNumber = 0;
                isMuted = 1;
                parameterOffset = 0;
            }
            
            // member variables
            
                number dspexpr_03_in1;
                number dspexpr_03_in2;
                number dspexpr_04_in1;
                number dspexpr_04_in2;
                MillisecondTime _currentTime;
                UInt64 audioProcessSampleCount;
                SampleIndex sampleOffsetIntoNextAudioBuffer;
                signal zeroBuffer;
                signal dummyBuffer;
                SampleValue * signals[2];
                bool didAllocateSignals;
                Index vs;
                Index maxvs;
                number sr;
                number invsr;
                UInt noise_tilde_03_state[4] = { };
                unsigned int pink_tilde_03_last;
                int pink_tilde_03_randomShift;
                number pink_tilde_03_numRows;
                IntBufferRef pink_tilde_03_rows;
                int pink_tilde_03_runningSum;
                int pink_tilde_03_index;
                int pink_tilde_03_indexMask;
                number pink_tilde_03_scalar;
                UInt noise_tilde_04_state[4] = { };
                unsigned int pink_tilde_04_last;
                int pink_tilde_04_randomShift;
                number pink_tilde_04_numRows;
                IntBufferRef pink_tilde_04_rows;
                int pink_tilde_04_runningSum;
                int pink_tilde_04_index;
                int pink_tilde_04_indexMask;
                number pink_tilde_04_scalar;
                number stackprotect_count;
                DataRef pink_tilde_03_rowsobj;
                DataRef pink_tilde_04_rowsobj;
                Index _voiceIndex;
                Int _noteNumber;
                Index isMuted;
                ParameterIndex parameterOffset;
            
    };
    
    class RNBOSubpatcher_643 : public PatcherInterfaceImpl {
            
            friend class RNBOSubpatcher_655;
            friend class LoFiDrifter;
            
            public:
            
            RNBOSubpatcher_643()
            {
            }
            
            ~RNBOSubpatcher_643()
            {
            }
            
            virtual RNBOSubpatcher_655* getPatcher() const {
                return static_cast<RNBOSubpatcher_655 *>(_parentPatcher);
            }
            
            LoFiDrifter* getTopLevelPatcher() {
                return this->getPatcher()->getTopLevelPatcher();
            }
            
            void cancelClockEvents()
            {
                getEngine()->flushClockEvents(this, -281953904, false);
            }
            
            SampleIndex currentsampletime() {
                return this->audioProcessSampleCount + this->sampleOffsetIntoNextAudioBuffer;
            }
            
            number mstosamps(MillisecondTime ms) {
                return ms * this->sr * 0.001;
            }
            
            inline number safediv(number num, number denom) {
                return (denom == 0.0 ? 0.0 : num / denom);
            }
            
            number safepow(number base, number exponent) {
                return fixnan(rnbo_pow(base, exponent));
            }
            
            number scale(
                number x,
                number lowin,
                number hiin,
                number lowout,
                number highout,
                number pow
            ) {
                auto inscale = this->safediv(1., hiin - lowin);
                number outdiff = highout - lowout;
                number value = (x - lowin) * inscale;
            
                if (pow != 1) {
                    if (value > 0)
                        value = this->safepow(value, pow);
                    else
                        value = -this->safepow(-value, pow);
                }
            
                value = value * outdiff + lowout;
                return value;
            }
            
            Index getNumMidiInputPorts() const {
                return 0;
            }
            
            void processMidiEvent(MillisecondTime , int , ConstByteArray , Index ) {}
            
            Index getNumMidiOutputPorts() const {
                return 0;
            }
            
            void process(
                const SampleValue * const* inputs,
                Index numInputs,
                SampleValue * const* outputs,
                Index numOutputs,
                Index n
            ) {
                this->vs = n;
                this->updateTime(this->getEngine()->getCurrentTime());
                SampleValue * out1 = (numOutputs >= 1 && outputs[0] ? outputs[0] : this->dummyBuffer);
                SampleValue * out2 = (numOutputs >= 2 && outputs[1] ? outputs[1] : this->dummyBuffer);
                const SampleValue * in1 = (numInputs >= 1 && inputs[0] ? inputs[0] : this->zeroBuffer);
                const SampleValue * in2 = (numInputs >= 2 && inputs[1] ? inputs[1] : this->zeroBuffer);
                this->linetilde_01_perform(this->signals[0], n);
                this->dspexpr_05_perform(in1, this->signals[0], out1, n);
                this->dspexpr_06_perform(in2, this->signals[0], out2, n);
                this->stackprotect_perform(n);
                this->audioProcessSampleCount += this->vs;
            }
            
            void prepareToProcess(number sampleRate, Index maxBlockSize, bool force) {
                if (this->maxvs < maxBlockSize || !this->didAllocateSignals) {
                    Index i;
            
                    for (i = 0; i < 1; i++) {
                        this->signals[i] = resizeSignal(this->signals[i], this->maxvs, maxBlockSize);
                    }
            
                    this->zeroBuffer = resizeSignal(this->zeroBuffer, this->maxvs, maxBlockSize);
                    this->dummyBuffer = resizeSignal(this->dummyBuffer, this->maxvs, maxBlockSize);
                    this->didAllocateSignals = true;
                }
            
                const bool sampleRateChanged = sampleRate != this->sr;
                const bool maxvsChanged = maxBlockSize != this->maxvs;
                const bool forceDSPSetup = sampleRateChanged || maxvsChanged || force;
            
                if (sampleRateChanged || maxvsChanged) {
                    this->vs = maxBlockSize;
                    this->maxvs = maxBlockSize;
                    this->sr = sampleRate;
                    this->invsr = 1 / sampleRate;
                }
            
                RNBO_UNUSED(forceDSPSetup);
            
                if (sampleRateChanged)
                    this->onSampleRateChanged(sampleRate);
            }
            
            void setProbingTarget(MessageTag id) {
                switch (id) {
                default:
                    {
                    this->setProbingIndex(-1);
                    break;
                    }
                }
            }
            
            void setProbingIndex(ProbingIndex ) {}
            
            Index getProbingChannels(MessageTag outletId) const {
                RNBO_UNUSED(outletId);
                return 0;
            }
            
            Index getIsMuted()  {
                return this->isMuted;
            }
            
            void setIsMuted(Index v)  {
                this->isMuted = v;
            }
            
            void onSampleRateChanged(double ) {}
            
            Index getPatcherSerial() const {
                return 0;
            }
            
            void getState(PatcherStateInterface& ) {}
            
            void setState() {}
            
            void getPreset(PatcherStateInterface& ) {}
            
            void setParameterValue(ParameterIndex , ParameterValue , MillisecondTime ) {}
            
            void processParameterEvent(ParameterIndex index, ParameterValue value, MillisecondTime time) {
                this->setParameterValue(index, value, time);
            }
            
            void processParameterBangEvent(ParameterIndex index, MillisecondTime time) {
                this->setParameterValue(index, this->getParameterValue(index), time);
            }
            
            void processNormalizedParameterEvent(ParameterIndex index, ParameterValue value, MillisecondTime time) {
                this->setParameterValueNormalized(index, value, time);
            }
            
            ParameterValue getParameterValue(ParameterIndex index)  {
                switch (index) {
                default:
                    {
                    return 0;
                    }
                }
            }
            
            ParameterIndex getNumSignalInParameters() const {
                return 0;
            }
            
            ParameterIndex getNumSignalOutParameters() const {
                return 0;
            }
            
            ParameterIndex getNumParameters() const {
                return 0;
            }
            
            ConstCharPointer getParameterName(ParameterIndex index) const {
                switch (index) {
                default:
                    {
                    return "bogus";
                    }
                }
            }
            
            ConstCharPointer getParameterId(ParameterIndex index) const {
                switch (index) {
                default:
                    {
                    return "bogus";
                    }
                }
            }
            
            void getParameterInfo(ParameterIndex , ParameterInfo * ) const {}
            
            void sendParameter(ParameterIndex index, bool ignoreValue) {
                this->getPatcher()->sendParameter(index + this->parameterOffset, ignoreValue);
            }
            
            void setParameterOffset(ParameterIndex offset) {
                this->parameterOffset = offset;
            }
            
            ParameterValue applyStepsToNormalizedParameterValue(ParameterValue normalizedValue, int steps) const {
                if (steps == 1) {
                    if (normalizedValue > 0) {
                        normalizedValue = 1.;
                    }
                } else {
                    ParameterValue oneStep = (number)1. / (steps - 1);
                    ParameterValue numberOfSteps = rnbo_fround(normalizedValue / oneStep * 1 / (number)1) * (number)1;
                    normalizedValue = numberOfSteps * oneStep;
                }
            
                return normalizedValue;
            }
            
            ParameterValue convertToNormalizedParameterValue(ParameterIndex index, ParameterValue value) const {
                switch (index) {
                default:
                    {
                    return value;
                    }
                }
            }
            
            ParameterValue convertFromNormalizedParameterValue(ParameterIndex index, ParameterValue value) const {
                value = (value < 0 ? 0 : (value > 1 ? 1 : value));
            
                switch (index) {
                default:
                    {
                    return value;
                    }
                }
            }
            
            ParameterValue constrainParameterValue(ParameterIndex index, ParameterValue value) const {
                switch (index) {
                default:
                    {
                    return value;
                    }
                }
            }
            
            void scheduleParamInit(ParameterIndex index, Index order) {
                this->getPatcher()->scheduleParamInit(index + this->parameterOffset, order);
            }
            
            void processClockEvent(MillisecondTime time, ClockId index, bool hasValue, ParameterValue value) {
                RNBO_UNUSED(value);
                RNBO_UNUSED(hasValue);
                this->updateTime(time);
            
                switch (index) {
                case -281953904:
                    {
                    this->linetilde_01_target_bang();
                    break;
                    }
                }
            }
            
            void processOutletAtCurrentTime(EngineLink* , OutletIndex , ParameterValue ) {}
            
            void processOutletEvent(
                EngineLink* sender,
                OutletIndex index,
                ParameterValue value,
                MillisecondTime time
            ) {
                this->updateTime(time);
                this->processOutletAtCurrentTime(sender, index, value);
            }
            
            void processNumMessage(MessageTag , MessageTag , MillisecondTime , number ) {}
            
            void processListMessage(MessageTag , MessageTag , MillisecondTime , const list& ) {}
            
            void processBangMessage(MessageTag , MessageTag , MillisecondTime ) {}
            
            MessageTagInfo resolveTag(MessageTag tag) const {
                switch (tag) {
            
                }
            
                return nullptr;
            }
            
            DataRef* getDataRef(DataRefIndex index)  {
                switch (index) {
                default:
                    {
                    return nullptr;
                    }
                }
            }
            
            DataRefIndex getNumDataRefs() const {
                return 0;
            }
            
            void fillDataRef(DataRefIndex , DataRef& ) {}
            
            void processDataViewUpdate(DataRefIndex , MillisecondTime ) {}
            
            void initialize() {
                this->assign_defaults();
                this->setState();
            }
            
            protected:
            
            void eventinlet_03_out1_bang_bang() {
                this->scale_03_input_bang();
            }
            
            void eventinlet_03_out1_list_set(const list& v) {
                this->scale_03_input_set(v);
            }
            
            void linetilde_01_target_bang() {}
            
            number msToSamps(MillisecondTime ms, number sampleRate) {
                return ms * sampleRate * 0.001;
            }
            
            MillisecondTime sampsToMs(SampleIndex samps) {
                return samps * (this->invsr * 1000);
            }
            
            Index getMaxBlockSize() const {
                return this->maxvs;
            }
            
            number getSampleRate() const {
                return this->sr;
            }
            
            bool hasFixedVectorSize() const {
                return false;
            }
            
            Index getNumInputChannels() const {
                return 2;
            }
            
            Index getNumOutputChannels() const {
                return 2;
            }
            
            void initializeObjects() {}
            
            void sendOutlet(OutletIndex index, ParameterValue value) {
                this->getEngine()->sendOutlet(this, index, value);
            }
            
            void startup() {}
            
            void allocateDataRefs() {}
            
            void linetilde_01_time_set(number v) {
                this->linetilde_01_time = v;
            }
            
            void linetilde_01_segments_set(const list& v) {
                this->linetilde_01_segments = jsCreateListCopy(v);
            
                if ((bool)(v->length)) {
                    if (v->length == 1 && this->linetilde_01_time == 0) {
                        this->linetilde_01_activeRamps->length = 0;
                        this->linetilde_01_currentValue = v[0];
                    } else {
                        auto currentTime = this->currentsampletime();
                        number lastRampValue = this->linetilde_01_currentValue;
                        number rampEnd = currentTime - this->sampleOffsetIntoNextAudioBuffer;
            
                        for (Index i = 0; i < this->linetilde_01_activeRamps->length; i += 3) {
                            rampEnd = this->linetilde_01_activeRamps[(Index)(i + 2)];
            
                            if (rampEnd > currentTime) {
                                this->linetilde_01_activeRamps[(Index)(i + 2)] = currentTime;
                                number diff = rampEnd - currentTime;
                                number valueDiff = diff * this->linetilde_01_activeRamps[(Index)(i + 1)];
                                lastRampValue = this->linetilde_01_activeRamps[(Index)i] - valueDiff;
                                this->linetilde_01_activeRamps[(Index)i] = lastRampValue;
                                this->linetilde_01_activeRamps->length = i + 3;
                                rampEnd = currentTime;
                            } else {
                                lastRampValue = this->linetilde_01_activeRamps[(Index)i];
                            }
                        }
            
                        if (rampEnd < currentTime) {
                            this->linetilde_01_activeRamps->push(lastRampValue);
                            this->linetilde_01_activeRamps->push(0);
                            this->linetilde_01_activeRamps->push(currentTime);
                        }
            
                        number lastRampEnd = currentTime;
            
                        for (Index i = 0; i < v->length; i += 2) {
                            number destinationValue = v[(Index)i];
                            number inc = 0;
                            number rampTimeInSamples;
            
                            if (v->length > i + 1) {
                                rampTimeInSamples = this->mstosamps(v[(Index)(i + 1)]);
            
                                if ((bool)(this->linetilde_01_keepramp)) {
                                    this->linetilde_01_time_set(v[(Index)(i + 1)]);
                                }
                            } else {
                                rampTimeInSamples = this->mstosamps(this->linetilde_01_time);
                            }
            
                            if (rampTimeInSamples <= 0) {
                                rampTimeInSamples = 1;
                            }
            
                            inc = (destinationValue - lastRampValue) / rampTimeInSamples;
                            lastRampEnd += rampTimeInSamples;
                            this->linetilde_01_activeRamps->push(destinationValue);
                            this->linetilde_01_activeRamps->push(inc);
                            this->linetilde_01_activeRamps->push(lastRampEnd);
                            lastRampValue = destinationValue;
                        }
                    }
                }
            }
            
            void scale_03_out_set(const list& v) {
                this->scale_03_out = jsCreateListCopy(v);
                this->linetilde_01_segments_set(v);
            }
            
            void scale_03_input_set(const list& v) {
                this->scale_03_input = jsCreateListCopy(v);
                list tmp = {};
            
                for (Index i = 0; i < v->length; i++) {
                    tmp->push(this->scale(
                        v[(Index)i],
                        this->scale_03_inlow,
                        this->scale_03_inhigh,
                        this->scale_03_outlow,
                        this->scale_03_outhigh,
                        this->scale_03_power
                    ));
                }
            
                this->scale_03_out_set(tmp);
            }
            
            void eventinlet_03_out1_number_set(number v) {
                {
                    list converted = {v};
                    this->scale_03_input_set(converted);
                }
            }
            
            void scale_03_input_bang() {
                list v = this->scale_03_input;
                list tmp = {};
            
                for (Index i = 0; i < v->length; i++) {
                    tmp->push(this->scale(
                        v[(Index)i],
                        this->scale_03_inlow,
                        this->scale_03_inhigh,
                        this->scale_03_outlow,
                        this->scale_03_outhigh,
                        this->scale_03_power
                    ));
                }
            
                this->scale_03_out_set(tmp);
            }
            
            void linetilde_01_perform(SampleValue * out, Index n) {
                auto __linetilde_01_time = this->linetilde_01_time;
                auto __linetilde_01_keepramp = this->linetilde_01_keepramp;
                auto __linetilde_01_currentValue = this->linetilde_01_currentValue;
                Index i = 0;
            
                if ((bool)(this->linetilde_01_activeRamps->length)) {
                    while ((bool)(this->linetilde_01_activeRamps->length) && i < n) {
                        number destinationValue = this->linetilde_01_activeRamps[0];
                        number inc = this->linetilde_01_activeRamps[1];
                        number rampTimeInSamples = this->linetilde_01_activeRamps[2] - this->audioProcessSampleCount - i;
                        number val = __linetilde_01_currentValue;
            
                        while (rampTimeInSamples > 0 && i < n) {
                            out[(Index)i] = val;
                            val += inc;
                            i++;
                            rampTimeInSamples--;
                        }
            
                        if (rampTimeInSamples <= 0) {
                            val = destinationValue;
                            this->linetilde_01_activeRamps->splice(0, 3);
            
                            if ((bool)(!(bool)(this->linetilde_01_activeRamps->length))) {
                                this->getEngine()->scheduleClockEventWithValue(
                                    this,
                                    -281953904,
                                    this->sampsToMs((SampleIndex)(this->vs)) + this->_currentTime,
                                    0
                                );;
            
                                if ((bool)(!(bool)(__linetilde_01_keepramp))) {
                                    __linetilde_01_time = 0;
                                }
                            }
                        }
            
                        __linetilde_01_currentValue = val;
                    }
                }
            
                while (i < n) {
                    out[(Index)i] = __linetilde_01_currentValue;
                    i++;
                }
            
                this->linetilde_01_currentValue = __linetilde_01_currentValue;
                this->linetilde_01_time = __linetilde_01_time;
            }
            
            void dspexpr_05_perform(const Sample * in1, const Sample * in2, SampleValue * out1, Index n) {
                Index i;
            
                for (i = 0; i < n; i++) {
                    out1[(Index)i] = in1[(Index)i] * in2[(Index)i];//#map:_###_obj_###_:1
                }
            }
            
            void dspexpr_06_perform(const Sample * in1, const Sample * in2, SampleValue * out1, Index n) {
                Index i;
            
                for (i = 0; i < n; i++) {
                    out1[(Index)i] = in1[(Index)i] * in2[(Index)i];//#map:_###_obj_###_:1
                }
            }
            
            void stackprotect_perform(Index n) {
                RNBO_UNUSED(n);
                auto __stackprotect_count = this->stackprotect_count;
                __stackprotect_count = 0;
                this->stackprotect_count = __stackprotect_count;
            }
            
            bool stackprotect_check() {
                this->stackprotect_count++;
            
                if (this->stackprotect_count > 128) {
                    console->log("STACK OVERFLOW DETECTED - stopped processing branch !");
                    return true;
                }
            
                return false;
            }
            
            void updateTime(MillisecondTime time) {
                this->_currentTime = time;
                this->sampleOffsetIntoNextAudioBuffer = (SampleIndex)(rnbo_fround(this->msToSamps(time - this->getEngine()->getCurrentTime(), this->sr)));
            
                if (this->sampleOffsetIntoNextAudioBuffer >= (SampleIndex)(this->vs))
                    this->sampleOffsetIntoNextAudioBuffer = (SampleIndex)(this->vs) - 1;
            
                if (this->sampleOffsetIntoNextAudioBuffer < 0)
                    this->sampleOffsetIntoNextAudioBuffer = 0;
            }
            
            void assign_defaults()
            {
                dspexpr_05_in1 = 0;
                dspexpr_05_in2 = 0;
                dspexpr_06_in1 = 0;
                dspexpr_06_in2 = 0;
                linetilde_01_time = 0;
                linetilde_01_keepramp = 0;
                scale_03_inlow = 0;
                scale_03_inhigh = 1;
                scale_03_outlow = 1;
                scale_03_outhigh = 1.6;
                scale_03_power = 1;
                _currentTime = 0;
                audioProcessSampleCount = 0;
                sampleOffsetIntoNextAudioBuffer = 0;
                zeroBuffer = nullptr;
                dummyBuffer = nullptr;
                signals[0] = nullptr;
                didAllocateSignals = 0;
                vs = 0;
                maxvs = 0;
                sr = 44100;
                invsr = 0.00002267573696;
                linetilde_01_currentValue = 10;
                stackprotect_count = 0;
                _voiceIndex = 0;
                _noteNumber = 0;
                isMuted = 1;
                parameterOffset = 0;
            }
            
            // member variables
            
                number dspexpr_05_in1;
                number dspexpr_05_in2;
                number dspexpr_06_in1;
                number dspexpr_06_in2;
                list linetilde_01_segments;
                number linetilde_01_time;
                number linetilde_01_keepramp;
                list scale_03_input;
                number scale_03_inlow;
                number scale_03_inhigh;
                number scale_03_outlow;
                number scale_03_outhigh;
                number scale_03_power;
                list scale_03_out;
                MillisecondTime _currentTime;
                UInt64 audioProcessSampleCount;
                SampleIndex sampleOffsetIntoNextAudioBuffer;
                signal zeroBuffer;
                signal dummyBuffer;
                SampleValue * signals[1];
                bool didAllocateSignals;
                Index vs;
                Index maxvs;
                number sr;
                number invsr;
                list linetilde_01_activeRamps;
                number linetilde_01_currentValue;
                number stackprotect_count;
                Index _voiceIndex;
                Int _noteNumber;
                Index isMuted;
                ParameterIndex parameterOffset;
            
    };
    
    class RNBOSubpatcher_644 : public PatcherInterfaceImpl {
            
            friend class RNBOSubpatcher_655;
            friend class LoFiDrifter;
            
            public:
            
            RNBOSubpatcher_644()
            {
            }
            
            ~RNBOSubpatcher_644()
            {
            }
            
            virtual RNBOSubpatcher_655* getPatcher() const {
                return static_cast<RNBOSubpatcher_655 *>(_parentPatcher);
            }
            
            LoFiDrifter* getTopLevelPatcher() {
                return this->getPatcher()->getTopLevelPatcher();
            }
            
            void cancelClockEvents()
            {
                getEngine()->flushClockEvents(this, -281953904, false);
            }
            
            SampleIndex currentsampletime() {
                return this->audioProcessSampleCount + this->sampleOffsetIntoNextAudioBuffer;
            }
            
            number mstosamps(MillisecondTime ms) {
                return ms * this->sr * 0.001;
            }
            
            inline number safediv(number num, number denom) {
                return (denom == 0.0 ? 0.0 : num / denom);
            }
            
            number safepow(number base, number exponent) {
                return fixnan(rnbo_pow(base, exponent));
            }
            
            number scale(
                number x,
                number lowin,
                number hiin,
                number lowout,
                number highout,
                number pow
            ) {
                auto inscale = this->safediv(1., hiin - lowin);
                number outdiff = highout - lowout;
                number value = (x - lowin) * inscale;
            
                if (pow != 1) {
                    if (value > 0)
                        value = this->safepow(value, pow);
                    else
                        value = -this->safepow(-value, pow);
                }
            
                value = value * outdiff + lowout;
                return value;
            }
            
            Index getNumMidiInputPorts() const {
                return 0;
            }
            
            void processMidiEvent(MillisecondTime , int , ConstByteArray , Index ) {}
            
            Index getNumMidiOutputPorts() const {
                return 0;
            }
            
            void process(
                const SampleValue * const* inputs,
                Index numInputs,
                SampleValue * const* outputs,
                Index numOutputs,
                Index n
            ) {
                this->vs = n;
                this->updateTime(this->getEngine()->getCurrentTime());
                SampleValue * out1 = (numOutputs >= 1 && outputs[0] ? outputs[0] : this->dummyBuffer);
                SampleValue * out2 = (numOutputs >= 2 && outputs[1] ? outputs[1] : this->dummyBuffer);
                const SampleValue * in1 = (numInputs >= 1 && inputs[0] ? inputs[0] : this->zeroBuffer);
                const SampleValue * in2 = (numInputs >= 2 && inputs[1] ? inputs[1] : this->zeroBuffer);
                this->linetilde_02_perform(this->signals[0], n);
                this->dspexpr_07_perform(in1, this->signals[0], out1, n);
                this->dspexpr_08_perform(in2, this->signals[0], out2, n);
                this->stackprotect_perform(n);
                this->audioProcessSampleCount += this->vs;
            }
            
            void prepareToProcess(number sampleRate, Index maxBlockSize, bool force) {
                if (this->maxvs < maxBlockSize || !this->didAllocateSignals) {
                    Index i;
            
                    for (i = 0; i < 1; i++) {
                        this->signals[i] = resizeSignal(this->signals[i], this->maxvs, maxBlockSize);
                    }
            
                    this->zeroBuffer = resizeSignal(this->zeroBuffer, this->maxvs, maxBlockSize);
                    this->dummyBuffer = resizeSignal(this->dummyBuffer, this->maxvs, maxBlockSize);
                    this->didAllocateSignals = true;
                }
            
                const bool sampleRateChanged = sampleRate != this->sr;
                const bool maxvsChanged = maxBlockSize != this->maxvs;
                const bool forceDSPSetup = sampleRateChanged || maxvsChanged || force;
            
                if (sampleRateChanged || maxvsChanged) {
                    this->vs = maxBlockSize;
                    this->maxvs = maxBlockSize;
                    this->sr = sampleRate;
                    this->invsr = 1 / sampleRate;
                }
            
                RNBO_UNUSED(forceDSPSetup);
            
                if (sampleRateChanged)
                    this->onSampleRateChanged(sampleRate);
            }
            
            void setProbingTarget(MessageTag id) {
                switch (id) {
                default:
                    {
                    this->setProbingIndex(-1);
                    break;
                    }
                }
            }
            
            void setProbingIndex(ProbingIndex ) {}
            
            Index getProbingChannels(MessageTag outletId) const {
                RNBO_UNUSED(outletId);
                return 0;
            }
            
            Index getIsMuted()  {
                return this->isMuted;
            }
            
            void setIsMuted(Index v)  {
                this->isMuted = v;
            }
            
            void onSampleRateChanged(double ) {}
            
            Index getPatcherSerial() const {
                return 0;
            }
            
            void getState(PatcherStateInterface& ) {}
            
            void setState() {}
            
            void getPreset(PatcherStateInterface& ) {}
            
            void setParameterValue(ParameterIndex , ParameterValue , MillisecondTime ) {}
            
            void processParameterEvent(ParameterIndex index, ParameterValue value, MillisecondTime time) {
                this->setParameterValue(index, value, time);
            }
            
            void processParameterBangEvent(ParameterIndex index, MillisecondTime time) {
                this->setParameterValue(index, this->getParameterValue(index), time);
            }
            
            void processNormalizedParameterEvent(ParameterIndex index, ParameterValue value, MillisecondTime time) {
                this->setParameterValueNormalized(index, value, time);
            }
            
            ParameterValue getParameterValue(ParameterIndex index)  {
                switch (index) {
                default:
                    {
                    return 0;
                    }
                }
            }
            
            ParameterIndex getNumSignalInParameters() const {
                return 0;
            }
            
            ParameterIndex getNumSignalOutParameters() const {
                return 0;
            }
            
            ParameterIndex getNumParameters() const {
                return 0;
            }
            
            ConstCharPointer getParameterName(ParameterIndex index) const {
                switch (index) {
                default:
                    {
                    return "bogus";
                    }
                }
            }
            
            ConstCharPointer getParameterId(ParameterIndex index) const {
                switch (index) {
                default:
                    {
                    return "bogus";
                    }
                }
            }
            
            void getParameterInfo(ParameterIndex , ParameterInfo * ) const {}
            
            void sendParameter(ParameterIndex index, bool ignoreValue) {
                this->getPatcher()->sendParameter(index + this->parameterOffset, ignoreValue);
            }
            
            void setParameterOffset(ParameterIndex offset) {
                this->parameterOffset = offset;
            }
            
            ParameterValue applyStepsToNormalizedParameterValue(ParameterValue normalizedValue, int steps) const {
                if (steps == 1) {
                    if (normalizedValue > 0) {
                        normalizedValue = 1.;
                    }
                } else {
                    ParameterValue oneStep = (number)1. / (steps - 1);
                    ParameterValue numberOfSteps = rnbo_fround(normalizedValue / oneStep * 1 / (number)1) * (number)1;
                    normalizedValue = numberOfSteps * oneStep;
                }
            
                return normalizedValue;
            }
            
            ParameterValue convertToNormalizedParameterValue(ParameterIndex index, ParameterValue value) const {
                switch (index) {
                default:
                    {
                    return value;
                    }
                }
            }
            
            ParameterValue convertFromNormalizedParameterValue(ParameterIndex index, ParameterValue value) const {
                value = (value < 0 ? 0 : (value > 1 ? 1 : value));
            
                switch (index) {
                default:
                    {
                    return value;
                    }
                }
            }
            
            ParameterValue constrainParameterValue(ParameterIndex index, ParameterValue value) const {
                switch (index) {
                default:
                    {
                    return value;
                    }
                }
            }
            
            void scheduleParamInit(ParameterIndex index, Index order) {
                this->getPatcher()->scheduleParamInit(index + this->parameterOffset, order);
            }
            
            void processClockEvent(MillisecondTime time, ClockId index, bool hasValue, ParameterValue value) {
                RNBO_UNUSED(value);
                RNBO_UNUSED(hasValue);
                this->updateTime(time);
            
                switch (index) {
                case -281953904:
                    {
                    this->linetilde_02_target_bang();
                    break;
                    }
                }
            }
            
            void processOutletAtCurrentTime(EngineLink* , OutletIndex , ParameterValue ) {}
            
            void processOutletEvent(
                EngineLink* sender,
                OutletIndex index,
                ParameterValue value,
                MillisecondTime time
            ) {
                this->updateTime(time);
                this->processOutletAtCurrentTime(sender, index, value);
            }
            
            void processNumMessage(MessageTag , MessageTag , MillisecondTime , number ) {}
            
            void processListMessage(MessageTag , MessageTag , MillisecondTime , const list& ) {}
            
            void processBangMessage(MessageTag , MessageTag , MillisecondTime ) {}
            
            MessageTagInfo resolveTag(MessageTag tag) const {
                switch (tag) {
            
                }
            
                return nullptr;
            }
            
            DataRef* getDataRef(DataRefIndex index)  {
                switch (index) {
                default:
                    {
                    return nullptr;
                    }
                }
            }
            
            DataRefIndex getNumDataRefs() const {
                return 0;
            }
            
            void fillDataRef(DataRefIndex , DataRef& ) {}
            
            void processDataViewUpdate(DataRefIndex , MillisecondTime ) {}
            
            void initialize() {
                this->assign_defaults();
                this->setState();
            }
            
            protected:
            
            void eventinlet_04_out1_bang_bang() {
                this->scale_04_input_bang();
            }
            
            void eventinlet_04_out1_list_set(const list& v) {
                this->scale_04_input_set(v);
            }
            
            void linetilde_02_target_bang() {}
            
            number msToSamps(MillisecondTime ms, number sampleRate) {
                return ms * sampleRate * 0.001;
            }
            
            MillisecondTime sampsToMs(SampleIndex samps) {
                return samps * (this->invsr * 1000);
            }
            
            Index getMaxBlockSize() const {
                return this->maxvs;
            }
            
            number getSampleRate() const {
                return this->sr;
            }
            
            bool hasFixedVectorSize() const {
                return false;
            }
            
            Index getNumInputChannels() const {
                return 2;
            }
            
            Index getNumOutputChannels() const {
                return 2;
            }
            
            void initializeObjects() {}
            
            void sendOutlet(OutletIndex index, ParameterValue value) {
                this->getEngine()->sendOutlet(this, index, value);
            }
            
            void startup() {}
            
            void allocateDataRefs() {}
            
            void linetilde_02_time_set(number v) {
                this->linetilde_02_time = v;
            }
            
            void linetilde_02_segments_set(const list& v) {
                this->linetilde_02_segments = jsCreateListCopy(v);
            
                if ((bool)(v->length)) {
                    if (v->length == 1 && this->linetilde_02_time == 0) {
                        this->linetilde_02_activeRamps->length = 0;
                        this->linetilde_02_currentValue = v[0];
                    } else {
                        auto currentTime = this->currentsampletime();
                        number lastRampValue = this->linetilde_02_currentValue;
                        number rampEnd = currentTime - this->sampleOffsetIntoNextAudioBuffer;
            
                        for (Index i = 0; i < this->linetilde_02_activeRamps->length; i += 3) {
                            rampEnd = this->linetilde_02_activeRamps[(Index)(i + 2)];
            
                            if (rampEnd > currentTime) {
                                this->linetilde_02_activeRamps[(Index)(i + 2)] = currentTime;
                                number diff = rampEnd - currentTime;
                                number valueDiff = diff * this->linetilde_02_activeRamps[(Index)(i + 1)];
                                lastRampValue = this->linetilde_02_activeRamps[(Index)i] - valueDiff;
                                this->linetilde_02_activeRamps[(Index)i] = lastRampValue;
                                this->linetilde_02_activeRamps->length = i + 3;
                                rampEnd = currentTime;
                            } else {
                                lastRampValue = this->linetilde_02_activeRamps[(Index)i];
                            }
                        }
            
                        if (rampEnd < currentTime) {
                            this->linetilde_02_activeRamps->push(lastRampValue);
                            this->linetilde_02_activeRamps->push(0);
                            this->linetilde_02_activeRamps->push(currentTime);
                        }
            
                        number lastRampEnd = currentTime;
            
                        for (Index i = 0; i < v->length; i += 2) {
                            number destinationValue = v[(Index)i];
                            number inc = 0;
                            number rampTimeInSamples;
            
                            if (v->length > i + 1) {
                                rampTimeInSamples = this->mstosamps(v[(Index)(i + 1)]);
            
                                if ((bool)(this->linetilde_02_keepramp)) {
                                    this->linetilde_02_time_set(v[(Index)(i + 1)]);
                                }
                            } else {
                                rampTimeInSamples = this->mstosamps(this->linetilde_02_time);
                            }
            
                            if (rampTimeInSamples <= 0) {
                                rampTimeInSamples = 1;
                            }
            
                            inc = (destinationValue - lastRampValue) / rampTimeInSamples;
                            lastRampEnd += rampTimeInSamples;
                            this->linetilde_02_activeRamps->push(destinationValue);
                            this->linetilde_02_activeRamps->push(inc);
                            this->linetilde_02_activeRamps->push(lastRampEnd);
                            lastRampValue = destinationValue;
                        }
                    }
                }
            }
            
            void scale_04_out_set(const list& v) {
                this->scale_04_out = jsCreateListCopy(v);
                this->linetilde_02_segments_set(v);
            }
            
            void scale_04_input_set(const list& v) {
                this->scale_04_input = jsCreateListCopy(v);
                list tmp = {};
            
                for (Index i = 0; i < v->length; i++) {
                    tmp->push(this->scale(
                        v[(Index)i],
                        this->scale_04_inlow,
                        this->scale_04_inhigh,
                        this->scale_04_outlow,
                        this->scale_04_outhigh,
                        this->scale_04_power
                    ));
                }
            
                this->scale_04_out_set(tmp);
            }
            
            void eventinlet_04_out1_number_set(number v) {
                {
                    list converted = {v};
                    this->scale_04_input_set(converted);
                }
            }
            
            void scale_04_input_bang() {
                list v = this->scale_04_input;
                list tmp = {};
            
                for (Index i = 0; i < v->length; i++) {
                    tmp->push(this->scale(
                        v[(Index)i],
                        this->scale_04_inlow,
                        this->scale_04_inhigh,
                        this->scale_04_outlow,
                        this->scale_04_outhigh,
                        this->scale_04_power
                    ));
                }
            
                this->scale_04_out_set(tmp);
            }
            
            void linetilde_02_perform(SampleValue * out, Index n) {
                auto __linetilde_02_time = this->linetilde_02_time;
                auto __linetilde_02_keepramp = this->linetilde_02_keepramp;
                auto __linetilde_02_currentValue = this->linetilde_02_currentValue;
                Index i = 0;
            
                if ((bool)(this->linetilde_02_activeRamps->length)) {
                    while ((bool)(this->linetilde_02_activeRamps->length) && i < n) {
                        number destinationValue = this->linetilde_02_activeRamps[0];
                        number inc = this->linetilde_02_activeRamps[1];
                        number rampTimeInSamples = this->linetilde_02_activeRamps[2] - this->audioProcessSampleCount - i;
                        number val = __linetilde_02_currentValue;
            
                        while (rampTimeInSamples > 0 && i < n) {
                            out[(Index)i] = val;
                            val += inc;
                            i++;
                            rampTimeInSamples--;
                        }
            
                        if (rampTimeInSamples <= 0) {
                            val = destinationValue;
                            this->linetilde_02_activeRamps->splice(0, 3);
            
                            if ((bool)(!(bool)(this->linetilde_02_activeRamps->length))) {
                                this->getEngine()->scheduleClockEventWithValue(
                                    this,
                                    -281953904,
                                    this->sampsToMs((SampleIndex)(this->vs)) + this->_currentTime,
                                    0
                                );;
            
                                if ((bool)(!(bool)(__linetilde_02_keepramp))) {
                                    __linetilde_02_time = 0;
                                }
                            }
                        }
            
                        __linetilde_02_currentValue = val;
                    }
                }
            
                while (i < n) {
                    out[(Index)i] = __linetilde_02_currentValue;
                    i++;
                }
            
                this->linetilde_02_currentValue = __linetilde_02_currentValue;
                this->linetilde_02_time = __linetilde_02_time;
            }
            
            void dspexpr_07_perform(const Sample * in1, const Sample * in2, SampleValue * out1, Index n) {
                Index i;
            
                for (i = 0; i < n; i++) {
                    out1[(Index)i] = in1[(Index)i] * in2[(Index)i];//#map:_###_obj_###_:1
                }
            }
            
            void dspexpr_08_perform(const Sample * in1, const Sample * in2, SampleValue * out1, Index n) {
                Index i;
            
                for (i = 0; i < n; i++) {
                    out1[(Index)i] = in1[(Index)i] * in2[(Index)i];//#map:_###_obj_###_:1
                }
            }
            
            void stackprotect_perform(Index n) {
                RNBO_UNUSED(n);
                auto __stackprotect_count = this->stackprotect_count;
                __stackprotect_count = 0;
                this->stackprotect_count = __stackprotect_count;
            }
            
            bool stackprotect_check() {
                this->stackprotect_count++;
            
                if (this->stackprotect_count > 128) {
                    console->log("STACK OVERFLOW DETECTED - stopped processing branch !");
                    return true;
                }
            
                return false;
            }
            
            void updateTime(MillisecondTime time) {
                this->_currentTime = time;
                this->sampleOffsetIntoNextAudioBuffer = (SampleIndex)(rnbo_fround(this->msToSamps(time - this->getEngine()->getCurrentTime(), this->sr)));
            
                if (this->sampleOffsetIntoNextAudioBuffer >= (SampleIndex)(this->vs))
                    this->sampleOffsetIntoNextAudioBuffer = (SampleIndex)(this->vs) - 1;
            
                if (this->sampleOffsetIntoNextAudioBuffer < 0)
                    this->sampleOffsetIntoNextAudioBuffer = 0;
            }
            
            void assign_defaults()
            {
                dspexpr_07_in1 = 0;
                dspexpr_07_in2 = 0;
                dspexpr_08_in1 = 0;
                dspexpr_08_in2 = 0;
                linetilde_02_time = 0;
                linetilde_02_keepramp = 0;
                scale_04_inlow = 0;
                scale_04_inhigh = 1;
                scale_04_outlow = 1;
                scale_04_outhigh = 1.6;
                scale_04_power = 1;
                _currentTime = 0;
                audioProcessSampleCount = 0;
                sampleOffsetIntoNextAudioBuffer = 0;
                zeroBuffer = nullptr;
                dummyBuffer = nullptr;
                signals[0] = nullptr;
                didAllocateSignals = 0;
                vs = 0;
                maxvs = 0;
                sr = 44100;
                invsr = 0.00002267573696;
                linetilde_02_currentValue = 10;
                stackprotect_count = 0;
                _voiceIndex = 0;
                _noteNumber = 0;
                isMuted = 1;
                parameterOffset = 0;
            }
            
            // member variables
            
                number dspexpr_07_in1;
                number dspexpr_07_in2;
                number dspexpr_08_in1;
                number dspexpr_08_in2;
                list linetilde_02_segments;
                number linetilde_02_time;
                number linetilde_02_keepramp;
                list scale_04_input;
                number scale_04_inlow;
                number scale_04_inhigh;
                number scale_04_outlow;
                number scale_04_outhigh;
                number scale_04_power;
                list scale_04_out;
                MillisecondTime _currentTime;
                UInt64 audioProcessSampleCount;
                SampleIndex sampleOffsetIntoNextAudioBuffer;
                signal zeroBuffer;
                signal dummyBuffer;
                SampleValue * signals[1];
                bool didAllocateSignals;
                Index vs;
                Index maxvs;
                number sr;
                number invsr;
                list linetilde_02_activeRamps;
                number linetilde_02_currentValue;
                number stackprotect_count;
                Index _voiceIndex;
                Int _noteNumber;
                Index isMuted;
                ParameterIndex parameterOffset;
            
    };
    
    class RNBOSubpatcher_645 : public PatcherInterfaceImpl {
            
            friend class RNBOSubpatcher_655;
            friend class LoFiDrifter;
            
            public:
            
            RNBOSubpatcher_645()
            {
            }
            
            ~RNBOSubpatcher_645()
            {
            }
            
            virtual RNBOSubpatcher_655* getPatcher() const {
                return static_cast<RNBOSubpatcher_655 *>(_parentPatcher);
            }
            
            LoFiDrifter* getTopLevelPatcher() {
                return this->getPatcher()->getTopLevelPatcher();
            }
            
            void cancelClockEvents()
            {
                getEngine()->flushClockEvents(this, -281953904, false);
            }
            
            SampleIndex currentsampletime() {
                return this->audioProcessSampleCount + this->sampleOffsetIntoNextAudioBuffer;
            }
            
            number mstosamps(MillisecondTime ms) {
                return ms * this->sr * 0.001;
            }
            
            Index getNumMidiInputPorts() const {
                return 0;
            }
            
            void processMidiEvent(MillisecondTime , int , ConstByteArray , Index ) {}
            
            Index getNumMidiOutputPorts() const {
                return 0;
            }
            
            void process(
                const SampleValue * const* inputs,
                Index numInputs,
                SampleValue * const* outputs,
                Index numOutputs,
                Index n
            ) {
                this->vs = n;
                this->updateTime(this->getEngine()->getCurrentTime());
                SampleValue * out1 = (numOutputs >= 1 && outputs[0] ? outputs[0] : this->dummyBuffer);
                const SampleValue * in1 = (numInputs >= 1 && inputs[0] ? inputs[0] : this->zeroBuffer);
                this->ip_01_perform(this->signals[0], n);
                this->dspexpr_11_perform(in1, this->dspexpr_11_in2, this->dspexpr_11_in3, this->signals[1], n);
                this->linetilde_03_perform(this->signals[2], n);
                this->dspexpr_09_perform(this->signals[0], this->signals[1], this->signals[2], this->signals[3], n);
                this->dspexpr_10_perform(this->signals[3], this->dspexpr_10_in2, this->dspexpr_10_in3, out1, n);
                this->stackprotect_perform(n);
                this->audioProcessSampleCount += this->vs;
            }
            
            void prepareToProcess(number sampleRate, Index maxBlockSize, bool force) {
                if (this->maxvs < maxBlockSize || !this->didAllocateSignals) {
                    Index i;
            
                    for (i = 0; i < 4; i++) {
                        this->signals[i] = resizeSignal(this->signals[i], this->maxvs, maxBlockSize);
                    }
            
                    this->ip_01_sigbuf = resizeSignal(this->ip_01_sigbuf, this->maxvs, maxBlockSize);
                    this->zeroBuffer = resizeSignal(this->zeroBuffer, this->maxvs, maxBlockSize);
                    this->dummyBuffer = resizeSignal(this->dummyBuffer, this->maxvs, maxBlockSize);
                    this->didAllocateSignals = true;
                }
            
                const bool sampleRateChanged = sampleRate != this->sr;
                const bool maxvsChanged = maxBlockSize != this->maxvs;
                const bool forceDSPSetup = sampleRateChanged || maxvsChanged || force;
            
                if (sampleRateChanged || maxvsChanged) {
                    this->vs = maxBlockSize;
                    this->maxvs = maxBlockSize;
                    this->sr = sampleRate;
                    this->invsr = 1 / sampleRate;
                }
            
                this->ip_01_dspsetup(forceDSPSetup);
            
                if (sampleRateChanged)
                    this->onSampleRateChanged(sampleRate);
            }
            
            void setProbingTarget(MessageTag id) {
                switch (id) {
                default:
                    {
                    this->setProbingIndex(-1);
                    break;
                    }
                }
            }
            
            void setProbingIndex(ProbingIndex ) {}
            
            Index getProbingChannels(MessageTag outletId) const {
                RNBO_UNUSED(outletId);
                return 0;
            }
            
            Index getIsMuted()  {
                return this->isMuted;
            }
            
            void setIsMuted(Index v)  {
                this->isMuted = v;
            }
            
            void onSampleRateChanged(double ) {}
            
            Index getPatcherSerial() const {
                return 0;
            }
            
            void getState(PatcherStateInterface& ) {}
            
            void setState() {}
            
            void getPreset(PatcherStateInterface& ) {}
            
            void setParameterValue(ParameterIndex , ParameterValue , MillisecondTime ) {}
            
            void processParameterEvent(ParameterIndex index, ParameterValue value, MillisecondTime time) {
                this->setParameterValue(index, value, time);
            }
            
            void processParameterBangEvent(ParameterIndex index, MillisecondTime time) {
                this->setParameterValue(index, this->getParameterValue(index), time);
            }
            
            void processNormalizedParameterEvent(ParameterIndex index, ParameterValue value, MillisecondTime time) {
                this->setParameterValueNormalized(index, value, time);
            }
            
            ParameterValue getParameterValue(ParameterIndex index)  {
                switch (index) {
                default:
                    {
                    return 0;
                    }
                }
            }
            
            ParameterIndex getNumSignalInParameters() const {
                return 0;
            }
            
            ParameterIndex getNumSignalOutParameters() const {
                return 0;
            }
            
            ParameterIndex getNumParameters() const {
                return 0;
            }
            
            ConstCharPointer getParameterName(ParameterIndex index) const {
                switch (index) {
                default:
                    {
                    return "bogus";
                    }
                }
            }
            
            ConstCharPointer getParameterId(ParameterIndex index) const {
                switch (index) {
                default:
                    {
                    return "bogus";
                    }
                }
            }
            
            void getParameterInfo(ParameterIndex , ParameterInfo * ) const {}
            
            void sendParameter(ParameterIndex index, bool ignoreValue) {
                this->getPatcher()->sendParameter(index + this->parameterOffset, ignoreValue);
            }
            
            void setParameterOffset(ParameterIndex offset) {
                this->parameterOffset = offset;
            }
            
            ParameterValue applyStepsToNormalizedParameterValue(ParameterValue normalizedValue, int steps) const {
                if (steps == 1) {
                    if (normalizedValue > 0) {
                        normalizedValue = 1.;
                    }
                } else {
                    ParameterValue oneStep = (number)1. / (steps - 1);
                    ParameterValue numberOfSteps = rnbo_fround(normalizedValue / oneStep * 1 / (number)1) * (number)1;
                    normalizedValue = numberOfSteps * oneStep;
                }
            
                return normalizedValue;
            }
            
            ParameterValue convertToNormalizedParameterValue(ParameterIndex index, ParameterValue value) const {
                switch (index) {
                default:
                    {
                    return value;
                    }
                }
            }
            
            ParameterValue convertFromNormalizedParameterValue(ParameterIndex index, ParameterValue value) const {
                value = (value < 0 ? 0 : (value > 1 ? 1 : value));
            
                switch (index) {
                default:
                    {
                    return value;
                    }
                }
            }
            
            ParameterValue constrainParameterValue(ParameterIndex index, ParameterValue value) const {
                switch (index) {
                default:
                    {
                    return value;
                    }
                }
            }
            
            void scheduleParamInit(ParameterIndex index, Index order) {
                this->getPatcher()->scheduleParamInit(index + this->parameterOffset, order);
            }
            
            void processClockEvent(MillisecondTime time, ClockId index, bool hasValue, ParameterValue value) {
                RNBO_UNUSED(value);
                RNBO_UNUSED(hasValue);
                this->updateTime(time);
            
                switch (index) {
                case -281953904:
                    {
                    this->linetilde_03_target_bang();
                    break;
                    }
                }
            }
            
            void processOutletAtCurrentTime(EngineLink* , OutletIndex , ParameterValue ) {}
            
            void processOutletEvent(
                EngineLink* sender,
                OutletIndex index,
                ParameterValue value,
                MillisecondTime time
            ) {
                this->updateTime(time);
                this->processOutletAtCurrentTime(sender, index, value);
            }
            
            void processNumMessage(MessageTag , MessageTag , MillisecondTime , number ) {}
            
            void processListMessage(MessageTag , MessageTag , MillisecondTime , const list& ) {}
            
            void processBangMessage(MessageTag , MessageTag , MillisecondTime ) {}
            
            MessageTagInfo resolveTag(MessageTag tag) const {
                switch (tag) {
            
                }
            
                return nullptr;
            }
            
            DataRef* getDataRef(DataRefIndex index)  {
                switch (index) {
                default:
                    {
                    return nullptr;
                    }
                }
            }
            
            DataRefIndex getNumDataRefs() const {
                return 0;
            }
            
            void fillDataRef(DataRefIndex , DataRef& ) {}
            
            void processDataViewUpdate(DataRefIndex , MillisecondTime ) {}
            
            void initialize() {
                this->assign_defaults();
                this->setState();
            }
            
            protected:
            
            void eventinlet_05_out1_bang_bang() {
                this->linetilde_03_segments_bang();
            }
            
            void eventinlet_05_out1_list_set(const list& v) {
                this->linetilde_03_segments_set(v);
            }
            
            void linetilde_03_target_bang() {}
            
            number msToSamps(MillisecondTime ms, number sampleRate) {
                return ms * sampleRate * 0.001;
            }
            
            MillisecondTime sampsToMs(SampleIndex samps) {
                return samps * (this->invsr * 1000);
            }
            
            Index getMaxBlockSize() const {
                return this->maxvs;
            }
            
            number getSampleRate() const {
                return this->sr;
            }
            
            bool hasFixedVectorSize() const {
                return false;
            }
            
            Index getNumInputChannels() const {
                return 1;
            }
            
            Index getNumOutputChannels() const {
                return 1;
            }
            
            void initializeObjects() {
                this->ip_01_init();
            }
            
            void sendOutlet(OutletIndex index, ParameterValue value) {
                this->getEngine()->sendOutlet(this, index, value);
            }
            
            void startup() {}
            
            void allocateDataRefs() {}
            
            void linetilde_03_time_set(number v) {
                this->linetilde_03_time = v;
            }
            
            void linetilde_03_segments_set(const list& v) {
                this->linetilde_03_segments = jsCreateListCopy(v);
            
                if ((bool)(v->length)) {
                    if (v->length == 1 && this->linetilde_03_time == 0) {
                        this->linetilde_03_activeRamps->length = 0;
                        this->linetilde_03_currentValue = v[0];
                    } else {
                        auto currentTime = this->currentsampletime();
                        number lastRampValue = this->linetilde_03_currentValue;
                        number rampEnd = currentTime - this->sampleOffsetIntoNextAudioBuffer;
            
                        for (Index i = 0; i < this->linetilde_03_activeRamps->length; i += 3) {
                            rampEnd = this->linetilde_03_activeRamps[(Index)(i + 2)];
            
                            if (rampEnd > currentTime) {
                                this->linetilde_03_activeRamps[(Index)(i + 2)] = currentTime;
                                number diff = rampEnd - currentTime;
                                number valueDiff = diff * this->linetilde_03_activeRamps[(Index)(i + 1)];
                                lastRampValue = this->linetilde_03_activeRamps[(Index)i] - valueDiff;
                                this->linetilde_03_activeRamps[(Index)i] = lastRampValue;
                                this->linetilde_03_activeRamps->length = i + 3;
                                rampEnd = currentTime;
                            } else {
                                lastRampValue = this->linetilde_03_activeRamps[(Index)i];
                            }
                        }
            
                        if (rampEnd < currentTime) {
                            this->linetilde_03_activeRamps->push(lastRampValue);
                            this->linetilde_03_activeRamps->push(0);
                            this->linetilde_03_activeRamps->push(currentTime);
                        }
            
                        number lastRampEnd = currentTime;
            
                        for (Index i = 0; i < v->length; i += 2) {
                            number destinationValue = v[(Index)i];
                            number inc = 0;
                            number rampTimeInSamples;
            
                            if (v->length > i + 1) {
                                rampTimeInSamples = this->mstosamps(v[(Index)(i + 1)]);
            
                                if ((bool)(this->linetilde_03_keepramp)) {
                                    this->linetilde_03_time_set(v[(Index)(i + 1)]);
                                }
                            } else {
                                rampTimeInSamples = this->mstosamps(this->linetilde_03_time);
                            }
            
                            if (rampTimeInSamples <= 0) {
                                rampTimeInSamples = 1;
                            }
            
                            inc = (destinationValue - lastRampValue) / rampTimeInSamples;
                            lastRampEnd += rampTimeInSamples;
                            this->linetilde_03_activeRamps->push(destinationValue);
                            this->linetilde_03_activeRamps->push(inc);
                            this->linetilde_03_activeRamps->push(lastRampEnd);
                            lastRampValue = destinationValue;
                        }
                    }
                }
            }
            
            void eventinlet_05_out1_number_set(number v) {
                {
                    list converted = {v};
                    this->linetilde_03_segments_set(converted);
                }
            }
            
            void linetilde_03_segments_bang() {
                list v = this->linetilde_03_segments;
            
                if ((bool)(v->length)) {
                    if (v->length == 1 && this->linetilde_03_time == 0) {
                        this->linetilde_03_activeRamps->length = 0;
                        this->linetilde_03_currentValue = v[0];
                    } else {
                        auto currentTime = this->currentsampletime();
                        number lastRampValue = this->linetilde_03_currentValue;
                        number rampEnd = currentTime - this->sampleOffsetIntoNextAudioBuffer;
            
                        for (Index i = 0; i < this->linetilde_03_activeRamps->length; i += 3) {
                            rampEnd = this->linetilde_03_activeRamps[(Index)(i + 2)];
            
                            if (rampEnd > currentTime) {
                                this->linetilde_03_activeRamps[(Index)(i + 2)] = currentTime;
                                number diff = rampEnd - currentTime;
                                number valueDiff = diff * this->linetilde_03_activeRamps[(Index)(i + 1)];
                                lastRampValue = this->linetilde_03_activeRamps[(Index)i] - valueDiff;
                                this->linetilde_03_activeRamps[(Index)i] = lastRampValue;
                                this->linetilde_03_activeRamps->length = i + 3;
                                rampEnd = currentTime;
                            } else {
                                lastRampValue = this->linetilde_03_activeRamps[(Index)i];
                            }
                        }
            
                        if (rampEnd < currentTime) {
                            this->linetilde_03_activeRamps->push(lastRampValue);
                            this->linetilde_03_activeRamps->push(0);
                            this->linetilde_03_activeRamps->push(currentTime);
                        }
            
                        number lastRampEnd = currentTime;
            
                        for (Index i = 0; i < v->length; i += 2) {
                            number destinationValue = v[(Index)i];
                            number inc = 0;
                            number rampTimeInSamples;
            
                            if (v->length > i + 1) {
                                rampTimeInSamples = this->mstosamps(v[(Index)(i + 1)]);
            
                                if ((bool)(this->linetilde_03_keepramp)) {
                                    this->linetilde_03_time_set(v[(Index)(i + 1)]);
                                }
                            } else {
                                rampTimeInSamples = this->mstosamps(this->linetilde_03_time);
                            }
            
                            if (rampTimeInSamples <= 0) {
                                rampTimeInSamples = 1;
                            }
            
                            inc = (destinationValue - lastRampValue) / rampTimeInSamples;
                            lastRampEnd += rampTimeInSamples;
                            this->linetilde_03_activeRamps->push(destinationValue);
                            this->linetilde_03_activeRamps->push(inc);
                            this->linetilde_03_activeRamps->push(lastRampEnd);
                            lastRampValue = destinationValue;
                        }
                    }
                }
            }
            
            void ip_01_perform(SampleValue * out, Index n) {
                auto __ip_01_lastValue = this->ip_01_lastValue;
                auto __ip_01_lastIndex = this->ip_01_lastIndex;
            
                for (Index i = 0; i < n; i++) {
                    out[(Index)i] = ((SampleIndex)(i) >= __ip_01_lastIndex ? __ip_01_lastValue : this->ip_01_sigbuf[(Index)i]);
                }
            
                __ip_01_lastIndex = 0;
                this->ip_01_lastIndex = __ip_01_lastIndex;
            }
            
            void dspexpr_11_perform(const Sample * in1, number in2, number in3, SampleValue * out1, Index n) {
                RNBO_UNUSED(in3);
                RNBO_UNUSED(in2);
                Index i;
            
                for (i = 0; i < n; i++) {
                    out1[(Index)i] = (in1[(Index)i] > 1.5 ? 1.5 : (in1[(Index)i] < 0 ? 0 : in1[(Index)i]));//#map:_###_obj_###_:1
                }
            }
            
            void linetilde_03_perform(SampleValue * out, Index n) {
                auto __linetilde_03_time = this->linetilde_03_time;
                auto __linetilde_03_keepramp = this->linetilde_03_keepramp;
                auto __linetilde_03_currentValue = this->linetilde_03_currentValue;
                Index i = 0;
            
                if ((bool)(this->linetilde_03_activeRamps->length)) {
                    while ((bool)(this->linetilde_03_activeRamps->length) && i < n) {
                        number destinationValue = this->linetilde_03_activeRamps[0];
                        number inc = this->linetilde_03_activeRamps[1];
                        number rampTimeInSamples = this->linetilde_03_activeRamps[2] - this->audioProcessSampleCount - i;
                        number val = __linetilde_03_currentValue;
            
                        while (rampTimeInSamples > 0 && i < n) {
                            out[(Index)i] = val;
                            val += inc;
                            i++;
                            rampTimeInSamples--;
                        }
            
                        if (rampTimeInSamples <= 0) {
                            val = destinationValue;
                            this->linetilde_03_activeRamps->splice(0, 3);
            
                            if ((bool)(!(bool)(this->linetilde_03_activeRamps->length))) {
                                this->getEngine()->scheduleClockEventWithValue(
                                    this,
                                    -281953904,
                                    this->sampsToMs((SampleIndex)(this->vs)) + this->_currentTime,
                                    0
                                );;
            
                                if ((bool)(!(bool)(__linetilde_03_keepramp))) {
                                    __linetilde_03_time = 0;
                                }
                            }
                        }
            
                        __linetilde_03_currentValue = val;
                    }
                }
            
                while (i < n) {
                    out[(Index)i] = __linetilde_03_currentValue;
                    i++;
                }
            
                this->linetilde_03_currentValue = __linetilde_03_currentValue;
                this->linetilde_03_time = __linetilde_03_time;
            }
            
            void dspexpr_09_perform(
                const Sample * in1,
                const Sample * in2,
                const Sample * in3,
                SampleValue * out1,
                Index n
            ) {
                Index i;
            
                for (i = 0; i < n; i++) {
                    out1[(Index)i] = in1[(Index)i] + in3[(Index)i] * (in2[(Index)i] - in1[(Index)i]);//#map:_###_obj_###_:1
                }
            }
            
            void dspexpr_10_perform(const Sample * in1, number in2, number in3, SampleValue * out1, Index n) {
                RNBO_UNUSED(in3);
                RNBO_UNUSED(in2);
                Index i;
            
                for (i = 0; i < n; i++) {
                    out1[(Index)i] = (in1[(Index)i] > 1.5 ? 1.5 : (in1[(Index)i] < 0 ? 0 : in1[(Index)i]));//#map:_###_obj_###_:1
                }
            }
            
            void stackprotect_perform(Index n) {
                RNBO_UNUSED(n);
                auto __stackprotect_count = this->stackprotect_count;
                __stackprotect_count = 0;
                this->stackprotect_count = __stackprotect_count;
            }
            
            void ip_01_init() {
                this->ip_01_lastValue = this->ip_01_value;
            }
            
            void ip_01_dspsetup(bool force) {
                if ((bool)(this->ip_01_setupDone) && (bool)(!(bool)(force)))
                    return;
            
                this->ip_01_lastIndex = 0;
                this->ip_01_setupDone = true;
            }
            
            bool stackprotect_check() {
                this->stackprotect_count++;
            
                if (this->stackprotect_count > 128) {
                    console->log("STACK OVERFLOW DETECTED - stopped processing branch !");
                    return true;
                }
            
                return false;
            }
            
            void updateTime(MillisecondTime time) {
                this->_currentTime = time;
                this->sampleOffsetIntoNextAudioBuffer = (SampleIndex)(rnbo_fround(this->msToSamps(time - this->getEngine()->getCurrentTime(), this->sr)));
            
                if (this->sampleOffsetIntoNextAudioBuffer >= (SampleIndex)(this->vs))
                    this->sampleOffsetIntoNextAudioBuffer = (SampleIndex)(this->vs) - 1;
            
                if (this->sampleOffsetIntoNextAudioBuffer < 0)
                    this->sampleOffsetIntoNextAudioBuffer = 0;
            }
            
            void assign_defaults()
            {
                ip_01_value = 1;
                ip_01_impulse = 0;
                dspexpr_09_in1 = 0;
                dspexpr_09_in2 = 0;
                dspexpr_09_in3 = 0;
                dspexpr_10_in1 = 0;
                dspexpr_10_in2 = 0;
                dspexpr_10_in3 = 1.5;
                dspexpr_11_in1 = 0;
                dspexpr_11_in2 = 0;
                dspexpr_11_in3 = 1.5;
                linetilde_03_time = 0;
                linetilde_03_keepramp = 0;
                _currentTime = 0;
                audioProcessSampleCount = 0;
                sampleOffsetIntoNextAudioBuffer = 0;
                zeroBuffer = nullptr;
                dummyBuffer = nullptr;
                signals[0] = nullptr;
                signals[1] = nullptr;
                signals[2] = nullptr;
                signals[3] = nullptr;
                didAllocateSignals = 0;
                vs = 0;
                maxvs = 0;
                sr = 44100;
                invsr = 0.00002267573696;
                ip_01_lastIndex = 0;
                ip_01_lastValue = 0;
                ip_01_resetCount = 0;
                ip_01_sigbuf = nullptr;
                ip_01_setupDone = false;
                linetilde_03_currentValue = 10;
                stackprotect_count = 0;
                _voiceIndex = 0;
                _noteNumber = 0;
                isMuted = 1;
                parameterOffset = 0;
            }
            
            // member variables
            
                number ip_01_value;
                number ip_01_impulse;
                number dspexpr_09_in1;
                number dspexpr_09_in2;
                number dspexpr_09_in3;
                number dspexpr_10_in1;
                number dspexpr_10_in2;
                number dspexpr_10_in3;
                number dspexpr_11_in1;
                number dspexpr_11_in2;
                number dspexpr_11_in3;
                list linetilde_03_segments;
                number linetilde_03_time;
                number linetilde_03_keepramp;
                MillisecondTime _currentTime;
                UInt64 audioProcessSampleCount;
                SampleIndex sampleOffsetIntoNextAudioBuffer;
                signal zeroBuffer;
                signal dummyBuffer;
                SampleValue * signals[4];
                bool didAllocateSignals;
                Index vs;
                Index maxvs;
                number sr;
                number invsr;
                SampleIndex ip_01_lastIndex;
                number ip_01_lastValue;
                SampleIndex ip_01_resetCount;
                signal ip_01_sigbuf;
                bool ip_01_setupDone;
                list linetilde_03_activeRamps;
                number linetilde_03_currentValue;
                number stackprotect_count;
                Index _voiceIndex;
                Int _noteNumber;
                Index isMuted;
                ParameterIndex parameterOffset;
            
    };
    
    class RNBOSubpatcher_646 : public PatcherInterfaceImpl {
            
            friend class RNBOSubpatcher_655;
            friend class LoFiDrifter;
            
            public:
            
            RNBOSubpatcher_646()
            {
            }
            
            ~RNBOSubpatcher_646()
            {
            }
            
            virtual RNBOSubpatcher_655* getPatcher() const {
                return static_cast<RNBOSubpatcher_655 *>(_parentPatcher);
            }
            
            LoFiDrifter* getTopLevelPatcher() {
                return this->getPatcher()->getTopLevelPatcher();
            }
            
            void cancelClockEvents()
            {
                getEngine()->flushClockEvents(this, -281953904, false);
            }
            
            SampleIndex currentsampletime() {
                return this->audioProcessSampleCount + this->sampleOffsetIntoNextAudioBuffer;
            }
            
            number mstosamps(MillisecondTime ms) {
                return ms * this->sr * 0.001;
            }
            
            Index getNumMidiInputPorts() const {
                return 0;
            }
            
            void processMidiEvent(MillisecondTime , int , ConstByteArray , Index ) {}
            
            Index getNumMidiOutputPorts() const {
                return 0;
            }
            
            void process(
                const SampleValue * const* inputs,
                Index numInputs,
                SampleValue * const* outputs,
                Index numOutputs,
                Index n
            ) {
                this->vs = n;
                this->updateTime(this->getEngine()->getCurrentTime());
                SampleValue * out1 = (numOutputs >= 1 && outputs[0] ? outputs[0] : this->dummyBuffer);
                const SampleValue * in1 = (numInputs >= 1 && inputs[0] ? inputs[0] : this->zeroBuffer);
                this->ip_02_perform(this->signals[0], n);
                this->dspexpr_14_perform(in1, this->dspexpr_14_in2, this->dspexpr_14_in3, this->signals[1], n);
                this->linetilde_04_perform(this->signals[2], n);
                this->dspexpr_12_perform(this->signals[0], this->signals[1], this->signals[2], this->signals[3], n);
                this->dspexpr_13_perform(this->signals[3], this->dspexpr_13_in2, this->dspexpr_13_in3, out1, n);
                this->stackprotect_perform(n);
                this->audioProcessSampleCount += this->vs;
            }
            
            void prepareToProcess(number sampleRate, Index maxBlockSize, bool force) {
                if (this->maxvs < maxBlockSize || !this->didAllocateSignals) {
                    Index i;
            
                    for (i = 0; i < 4; i++) {
                        this->signals[i] = resizeSignal(this->signals[i], this->maxvs, maxBlockSize);
                    }
            
                    this->ip_02_sigbuf = resizeSignal(this->ip_02_sigbuf, this->maxvs, maxBlockSize);
                    this->zeroBuffer = resizeSignal(this->zeroBuffer, this->maxvs, maxBlockSize);
                    this->dummyBuffer = resizeSignal(this->dummyBuffer, this->maxvs, maxBlockSize);
                    this->didAllocateSignals = true;
                }
            
                const bool sampleRateChanged = sampleRate != this->sr;
                const bool maxvsChanged = maxBlockSize != this->maxvs;
                const bool forceDSPSetup = sampleRateChanged || maxvsChanged || force;
            
                if (sampleRateChanged || maxvsChanged) {
                    this->vs = maxBlockSize;
                    this->maxvs = maxBlockSize;
                    this->sr = sampleRate;
                    this->invsr = 1 / sampleRate;
                }
            
                this->ip_02_dspsetup(forceDSPSetup);
            
                if (sampleRateChanged)
                    this->onSampleRateChanged(sampleRate);
            }
            
            void setProbingTarget(MessageTag id) {
                switch (id) {
                default:
                    {
                    this->setProbingIndex(-1);
                    break;
                    }
                }
            }
            
            void setProbingIndex(ProbingIndex ) {}
            
            Index getProbingChannels(MessageTag outletId) const {
                RNBO_UNUSED(outletId);
                return 0;
            }
            
            Index getIsMuted()  {
                return this->isMuted;
            }
            
            void setIsMuted(Index v)  {
                this->isMuted = v;
            }
            
            void onSampleRateChanged(double ) {}
            
            Index getPatcherSerial() const {
                return 0;
            }
            
            void getState(PatcherStateInterface& ) {}
            
            void setState() {}
            
            void getPreset(PatcherStateInterface& ) {}
            
            void setParameterValue(ParameterIndex , ParameterValue , MillisecondTime ) {}
            
            void processParameterEvent(ParameterIndex index, ParameterValue value, MillisecondTime time) {
                this->setParameterValue(index, value, time);
            }
            
            void processParameterBangEvent(ParameterIndex index, MillisecondTime time) {
                this->setParameterValue(index, this->getParameterValue(index), time);
            }
            
            void processNormalizedParameterEvent(ParameterIndex index, ParameterValue value, MillisecondTime time) {
                this->setParameterValueNormalized(index, value, time);
            }
            
            ParameterValue getParameterValue(ParameterIndex index)  {
                switch (index) {
                default:
                    {
                    return 0;
                    }
                }
            }
            
            ParameterIndex getNumSignalInParameters() const {
                return 0;
            }
            
            ParameterIndex getNumSignalOutParameters() const {
                return 0;
            }
            
            ParameterIndex getNumParameters() const {
                return 0;
            }
            
            ConstCharPointer getParameterName(ParameterIndex index) const {
                switch (index) {
                default:
                    {
                    return "bogus";
                    }
                }
            }
            
            ConstCharPointer getParameterId(ParameterIndex index) const {
                switch (index) {
                default:
                    {
                    return "bogus";
                    }
                }
            }
            
            void getParameterInfo(ParameterIndex , ParameterInfo * ) const {}
            
            void sendParameter(ParameterIndex index, bool ignoreValue) {
                this->getPatcher()->sendParameter(index + this->parameterOffset, ignoreValue);
            }
            
            void setParameterOffset(ParameterIndex offset) {
                this->parameterOffset = offset;
            }
            
            ParameterValue applyStepsToNormalizedParameterValue(ParameterValue normalizedValue, int steps) const {
                if (steps == 1) {
                    if (normalizedValue > 0) {
                        normalizedValue = 1.;
                    }
                } else {
                    ParameterValue oneStep = (number)1. / (steps - 1);
                    ParameterValue numberOfSteps = rnbo_fround(normalizedValue / oneStep * 1 / (number)1) * (number)1;
                    normalizedValue = numberOfSteps * oneStep;
                }
            
                return normalizedValue;
            }
            
            ParameterValue convertToNormalizedParameterValue(ParameterIndex index, ParameterValue value) const {
                switch (index) {
                default:
                    {
                    return value;
                    }
                }
            }
            
            ParameterValue convertFromNormalizedParameterValue(ParameterIndex index, ParameterValue value) const {
                value = (value < 0 ? 0 : (value > 1 ? 1 : value));
            
                switch (index) {
                default:
                    {
                    return value;
                    }
                }
            }
            
            ParameterValue constrainParameterValue(ParameterIndex index, ParameterValue value) const {
                switch (index) {
                default:
                    {
                    return value;
                    }
                }
            }
            
            void scheduleParamInit(ParameterIndex index, Index order) {
                this->getPatcher()->scheduleParamInit(index + this->parameterOffset, order);
            }
            
            void processClockEvent(MillisecondTime time, ClockId index, bool hasValue, ParameterValue value) {
                RNBO_UNUSED(value);
                RNBO_UNUSED(hasValue);
                this->updateTime(time);
            
                switch (index) {
                case -281953904:
                    {
                    this->linetilde_04_target_bang();
                    break;
                    }
                }
            }
            
            void processOutletAtCurrentTime(EngineLink* , OutletIndex , ParameterValue ) {}
            
            void processOutletEvent(
                EngineLink* sender,
                OutletIndex index,
                ParameterValue value,
                MillisecondTime time
            ) {
                this->updateTime(time);
                this->processOutletAtCurrentTime(sender, index, value);
            }
            
            void processNumMessage(MessageTag , MessageTag , MillisecondTime , number ) {}
            
            void processListMessage(MessageTag , MessageTag , MillisecondTime , const list& ) {}
            
            void processBangMessage(MessageTag , MessageTag , MillisecondTime ) {}
            
            MessageTagInfo resolveTag(MessageTag tag) const {
                switch (tag) {
            
                }
            
                return nullptr;
            }
            
            DataRef* getDataRef(DataRefIndex index)  {
                switch (index) {
                default:
                    {
                    return nullptr;
                    }
                }
            }
            
            DataRefIndex getNumDataRefs() const {
                return 0;
            }
            
            void fillDataRef(DataRefIndex , DataRef& ) {}
            
            void processDataViewUpdate(DataRefIndex , MillisecondTime ) {}
            
            void initialize() {
                this->assign_defaults();
                this->setState();
            }
            
            protected:
            
            void eventinlet_06_out1_bang_bang() {
                this->linetilde_04_segments_bang();
            }
            
            void eventinlet_06_out1_list_set(const list& v) {
                this->linetilde_04_segments_set(v);
            }
            
            void linetilde_04_target_bang() {}
            
            number msToSamps(MillisecondTime ms, number sampleRate) {
                return ms * sampleRate * 0.001;
            }
            
            MillisecondTime sampsToMs(SampleIndex samps) {
                return samps * (this->invsr * 1000);
            }
            
            Index getMaxBlockSize() const {
                return this->maxvs;
            }
            
            number getSampleRate() const {
                return this->sr;
            }
            
            bool hasFixedVectorSize() const {
                return false;
            }
            
            Index getNumInputChannels() const {
                return 1;
            }
            
            Index getNumOutputChannels() const {
                return 1;
            }
            
            void initializeObjects() {
                this->ip_02_init();
            }
            
            void sendOutlet(OutletIndex index, ParameterValue value) {
                this->getEngine()->sendOutlet(this, index, value);
            }
            
            void startup() {}
            
            void allocateDataRefs() {}
            
            void linetilde_04_time_set(number v) {
                this->linetilde_04_time = v;
            }
            
            void linetilde_04_segments_set(const list& v) {
                this->linetilde_04_segments = jsCreateListCopy(v);
            
                if ((bool)(v->length)) {
                    if (v->length == 1 && this->linetilde_04_time == 0) {
                        this->linetilde_04_activeRamps->length = 0;
                        this->linetilde_04_currentValue = v[0];
                    } else {
                        auto currentTime = this->currentsampletime();
                        number lastRampValue = this->linetilde_04_currentValue;
                        number rampEnd = currentTime - this->sampleOffsetIntoNextAudioBuffer;
            
                        for (Index i = 0; i < this->linetilde_04_activeRamps->length; i += 3) {
                            rampEnd = this->linetilde_04_activeRamps[(Index)(i + 2)];
            
                            if (rampEnd > currentTime) {
                                this->linetilde_04_activeRamps[(Index)(i + 2)] = currentTime;
                                number diff = rampEnd - currentTime;
                                number valueDiff = diff * this->linetilde_04_activeRamps[(Index)(i + 1)];
                                lastRampValue = this->linetilde_04_activeRamps[(Index)i] - valueDiff;
                                this->linetilde_04_activeRamps[(Index)i] = lastRampValue;
                                this->linetilde_04_activeRamps->length = i + 3;
                                rampEnd = currentTime;
                            } else {
                                lastRampValue = this->linetilde_04_activeRamps[(Index)i];
                            }
                        }
            
                        if (rampEnd < currentTime) {
                            this->linetilde_04_activeRamps->push(lastRampValue);
                            this->linetilde_04_activeRamps->push(0);
                            this->linetilde_04_activeRamps->push(currentTime);
                        }
            
                        number lastRampEnd = currentTime;
            
                        for (Index i = 0; i < v->length; i += 2) {
                            number destinationValue = v[(Index)i];
                            number inc = 0;
                            number rampTimeInSamples;
            
                            if (v->length > i + 1) {
                                rampTimeInSamples = this->mstosamps(v[(Index)(i + 1)]);
            
                                if ((bool)(this->linetilde_04_keepramp)) {
                                    this->linetilde_04_time_set(v[(Index)(i + 1)]);
                                }
                            } else {
                                rampTimeInSamples = this->mstosamps(this->linetilde_04_time);
                            }
            
                            if (rampTimeInSamples <= 0) {
                                rampTimeInSamples = 1;
                            }
            
                            inc = (destinationValue - lastRampValue) / rampTimeInSamples;
                            lastRampEnd += rampTimeInSamples;
                            this->linetilde_04_activeRamps->push(destinationValue);
                            this->linetilde_04_activeRamps->push(inc);
                            this->linetilde_04_activeRamps->push(lastRampEnd);
                            lastRampValue = destinationValue;
                        }
                    }
                }
            }
            
            void eventinlet_06_out1_number_set(number v) {
                {
                    list converted = {v};
                    this->linetilde_04_segments_set(converted);
                }
            }
            
            void linetilde_04_segments_bang() {
                list v = this->linetilde_04_segments;
            
                if ((bool)(v->length)) {
                    if (v->length == 1 && this->linetilde_04_time == 0) {
                        this->linetilde_04_activeRamps->length = 0;
                        this->linetilde_04_currentValue = v[0];
                    } else {
                        auto currentTime = this->currentsampletime();
                        number lastRampValue = this->linetilde_04_currentValue;
                        number rampEnd = currentTime - this->sampleOffsetIntoNextAudioBuffer;
            
                        for (Index i = 0; i < this->linetilde_04_activeRamps->length; i += 3) {
                            rampEnd = this->linetilde_04_activeRamps[(Index)(i + 2)];
            
                            if (rampEnd > currentTime) {
                                this->linetilde_04_activeRamps[(Index)(i + 2)] = currentTime;
                                number diff = rampEnd - currentTime;
                                number valueDiff = diff * this->linetilde_04_activeRamps[(Index)(i + 1)];
                                lastRampValue = this->linetilde_04_activeRamps[(Index)i] - valueDiff;
                                this->linetilde_04_activeRamps[(Index)i] = lastRampValue;
                                this->linetilde_04_activeRamps->length = i + 3;
                                rampEnd = currentTime;
                            } else {
                                lastRampValue = this->linetilde_04_activeRamps[(Index)i];
                            }
                        }
            
                        if (rampEnd < currentTime) {
                            this->linetilde_04_activeRamps->push(lastRampValue);
                            this->linetilde_04_activeRamps->push(0);
                            this->linetilde_04_activeRamps->push(currentTime);
                        }
            
                        number lastRampEnd = currentTime;
            
                        for (Index i = 0; i < v->length; i += 2) {
                            number destinationValue = v[(Index)i];
                            number inc = 0;
                            number rampTimeInSamples;
            
                            if (v->length > i + 1) {
                                rampTimeInSamples = this->mstosamps(v[(Index)(i + 1)]);
            
                                if ((bool)(this->linetilde_04_keepramp)) {
                                    this->linetilde_04_time_set(v[(Index)(i + 1)]);
                                }
                            } else {
                                rampTimeInSamples = this->mstosamps(this->linetilde_04_time);
                            }
            
                            if (rampTimeInSamples <= 0) {
                                rampTimeInSamples = 1;
                            }
            
                            inc = (destinationValue - lastRampValue) / rampTimeInSamples;
                            lastRampEnd += rampTimeInSamples;
                            this->linetilde_04_activeRamps->push(destinationValue);
                            this->linetilde_04_activeRamps->push(inc);
                            this->linetilde_04_activeRamps->push(lastRampEnd);
                            lastRampValue = destinationValue;
                        }
                    }
                }
            }
            
            void ip_02_perform(SampleValue * out, Index n) {
                auto __ip_02_lastValue = this->ip_02_lastValue;
                auto __ip_02_lastIndex = this->ip_02_lastIndex;
            
                for (Index i = 0; i < n; i++) {
                    out[(Index)i] = ((SampleIndex)(i) >= __ip_02_lastIndex ? __ip_02_lastValue : this->ip_02_sigbuf[(Index)i]);
                }
            
                __ip_02_lastIndex = 0;
                this->ip_02_lastIndex = __ip_02_lastIndex;
            }
            
            void dspexpr_14_perform(const Sample * in1, number in2, number in3, SampleValue * out1, Index n) {
                RNBO_UNUSED(in3);
                RNBO_UNUSED(in2);
                Index i;
            
                for (i = 0; i < n; i++) {
                    out1[(Index)i] = (in1[(Index)i] > 1.5 ? 1.5 : (in1[(Index)i] < 0 ? 0 : in1[(Index)i]));//#map:_###_obj_###_:1
                }
            }
            
            void linetilde_04_perform(SampleValue * out, Index n) {
                auto __linetilde_04_time = this->linetilde_04_time;
                auto __linetilde_04_keepramp = this->linetilde_04_keepramp;
                auto __linetilde_04_currentValue = this->linetilde_04_currentValue;
                Index i = 0;
            
                if ((bool)(this->linetilde_04_activeRamps->length)) {
                    while ((bool)(this->linetilde_04_activeRamps->length) && i < n) {
                        number destinationValue = this->linetilde_04_activeRamps[0];
                        number inc = this->linetilde_04_activeRamps[1];
                        number rampTimeInSamples = this->linetilde_04_activeRamps[2] - this->audioProcessSampleCount - i;
                        number val = __linetilde_04_currentValue;
            
                        while (rampTimeInSamples > 0 && i < n) {
                            out[(Index)i] = val;
                            val += inc;
                            i++;
                            rampTimeInSamples--;
                        }
            
                        if (rampTimeInSamples <= 0) {
                            val = destinationValue;
                            this->linetilde_04_activeRamps->splice(0, 3);
            
                            if ((bool)(!(bool)(this->linetilde_04_activeRamps->length))) {
                                this->getEngine()->scheduleClockEventWithValue(
                                    this,
                                    -281953904,
                                    this->sampsToMs((SampleIndex)(this->vs)) + this->_currentTime,
                                    0
                                );;
            
                                if ((bool)(!(bool)(__linetilde_04_keepramp))) {
                                    __linetilde_04_time = 0;
                                }
                            }
                        }
            
                        __linetilde_04_currentValue = val;
                    }
                }
            
                while (i < n) {
                    out[(Index)i] = __linetilde_04_currentValue;
                    i++;
                }
            
                this->linetilde_04_currentValue = __linetilde_04_currentValue;
                this->linetilde_04_time = __linetilde_04_time;
            }
            
            void dspexpr_12_perform(
                const Sample * in1,
                const Sample * in2,
                const Sample * in3,
                SampleValue * out1,
                Index n
            ) {
                Index i;
            
                for (i = 0; i < n; i++) {
                    out1[(Index)i] = in1[(Index)i] + in3[(Index)i] * (in2[(Index)i] - in1[(Index)i]);//#map:_###_obj_###_:1
                }
            }
            
            void dspexpr_13_perform(const Sample * in1, number in2, number in3, SampleValue * out1, Index n) {
                RNBO_UNUSED(in3);
                RNBO_UNUSED(in2);
                Index i;
            
                for (i = 0; i < n; i++) {
                    out1[(Index)i] = (in1[(Index)i] > 1.5 ? 1.5 : (in1[(Index)i] < 0 ? 0 : in1[(Index)i]));//#map:_###_obj_###_:1
                }
            }
            
            void stackprotect_perform(Index n) {
                RNBO_UNUSED(n);
                auto __stackprotect_count = this->stackprotect_count;
                __stackprotect_count = 0;
                this->stackprotect_count = __stackprotect_count;
            }
            
            void ip_02_init() {
                this->ip_02_lastValue = this->ip_02_value;
            }
            
            void ip_02_dspsetup(bool force) {
                if ((bool)(this->ip_02_setupDone) && (bool)(!(bool)(force)))
                    return;
            
                this->ip_02_lastIndex = 0;
                this->ip_02_setupDone = true;
            }
            
            bool stackprotect_check() {
                this->stackprotect_count++;
            
                if (this->stackprotect_count > 128) {
                    console->log("STACK OVERFLOW DETECTED - stopped processing branch !");
                    return true;
                }
            
                return false;
            }
            
            void updateTime(MillisecondTime time) {
                this->_currentTime = time;
                this->sampleOffsetIntoNextAudioBuffer = (SampleIndex)(rnbo_fround(this->msToSamps(time - this->getEngine()->getCurrentTime(), this->sr)));
            
                if (this->sampleOffsetIntoNextAudioBuffer >= (SampleIndex)(this->vs))
                    this->sampleOffsetIntoNextAudioBuffer = (SampleIndex)(this->vs) - 1;
            
                if (this->sampleOffsetIntoNextAudioBuffer < 0)
                    this->sampleOffsetIntoNextAudioBuffer = 0;
            }
            
            void assign_defaults()
            {
                ip_02_value = 1;
                ip_02_impulse = 0;
                dspexpr_12_in1 = 0;
                dspexpr_12_in2 = 0;
                dspexpr_12_in3 = 0;
                dspexpr_13_in1 = 0;
                dspexpr_13_in2 = 0;
                dspexpr_13_in3 = 1.5;
                dspexpr_14_in1 = 0;
                dspexpr_14_in2 = 0;
                dspexpr_14_in3 = 1.5;
                linetilde_04_time = 0;
                linetilde_04_keepramp = 0;
                _currentTime = 0;
                audioProcessSampleCount = 0;
                sampleOffsetIntoNextAudioBuffer = 0;
                zeroBuffer = nullptr;
                dummyBuffer = nullptr;
                signals[0] = nullptr;
                signals[1] = nullptr;
                signals[2] = nullptr;
                signals[3] = nullptr;
                didAllocateSignals = 0;
                vs = 0;
                maxvs = 0;
                sr = 44100;
                invsr = 0.00002267573696;
                ip_02_lastIndex = 0;
                ip_02_lastValue = 0;
                ip_02_resetCount = 0;
                ip_02_sigbuf = nullptr;
                ip_02_setupDone = false;
                linetilde_04_currentValue = 100;
                stackprotect_count = 0;
                _voiceIndex = 0;
                _noteNumber = 0;
                isMuted = 1;
                parameterOffset = 0;
            }
            
            // member variables
            
                number ip_02_value;
                number ip_02_impulse;
                number dspexpr_12_in1;
                number dspexpr_12_in2;
                number dspexpr_12_in3;
                number dspexpr_13_in1;
                number dspexpr_13_in2;
                number dspexpr_13_in3;
                number dspexpr_14_in1;
                number dspexpr_14_in2;
                number dspexpr_14_in3;
                list linetilde_04_segments;
                number linetilde_04_time;
                number linetilde_04_keepramp;
                MillisecondTime _currentTime;
                UInt64 audioProcessSampleCount;
                SampleIndex sampleOffsetIntoNextAudioBuffer;
                signal zeroBuffer;
                signal dummyBuffer;
                SampleValue * signals[4];
                bool didAllocateSignals;
                Index vs;
                Index maxvs;
                number sr;
                number invsr;
                SampleIndex ip_02_lastIndex;
                number ip_02_lastValue;
                SampleIndex ip_02_resetCount;
                signal ip_02_sigbuf;
                bool ip_02_setupDone;
                list linetilde_04_activeRamps;
                number linetilde_04_currentValue;
                number stackprotect_count;
                Index _voiceIndex;
                Int _noteNumber;
                Index isMuted;
                ParameterIndex parameterOffset;
            
    };
    
    class RNBOSubpatcher_647 : public PatcherInterfaceImpl {
            
            friend class RNBOSubpatcher_655;
            friend class LoFiDrifter;
            
            public:
            
            RNBOSubpatcher_647()
            {
            }
            
            ~RNBOSubpatcher_647()
            {
            }
            
            virtual RNBOSubpatcher_655* getPatcher() const {
                return static_cast<RNBOSubpatcher_655 *>(_parentPatcher);
            }
            
            LoFiDrifter* getTopLevelPatcher() {
                return this->getPatcher()->getTopLevelPatcher();
            }
            
            void cancelClockEvents()
            {
                getEngine()->flushClockEvents(this, 892732297, false);
                getEngine()->flushClockEvents(this, 29237386, false);
            }
            
            inline number safediv(number num, number denom) {
                return (denom == 0.0 ? 0.0 : num / denom);
            }
            
            number safepow(number base, number exponent) {
                return fixnan(rnbo_pow(base, exponent));
            }
            
            Index voice() {
                return this->_voiceIndex;
            }
            
            number random(number low, number high) {
                number range = high - low;
                return globalrandom() * range + low;
            }
            
            number maximum(number x, number y) {
                return (x < y ? y : x);
            }
            
            number samplerate() const {
                return this->sr;
            }
            
            Index getNumMidiInputPorts() const {
                return 0;
            }
            
            void processMidiEvent(MillisecondTime , int , ConstByteArray , Index ) {}
            
            Index getNumMidiOutputPorts() const {
                return 0;
            }
            
            void process(
                const SampleValue * const* inputs,
                Index numInputs,
                SampleValue * const* outputs,
                Index numOutputs,
                Index n
            ) {
                RNBO_UNUSED(numInputs);
                RNBO_UNUSED(inputs);
                this->vs = n;
                this->updateTime(this->getEngine()->getCurrentTime());
                SampleValue * out1 = (numOutputs >= 1 && outputs[0] ? outputs[0] : this->dummyBuffer);
                this->noise_tilde_05_perform(this->signals[0], n);
                this->phasor_01_perform(this->phasor_01_freq, this->signals[1], n);
            
                this->sah_tilde_01_perform(
                    this->signals[0],
                    this->signals[1],
                    this->sah_tilde_01_thresh,
                    this->signals[2],
                    n
                );
            
                this->slide_tilde_01_perform(
                    this->signals[2],
                    this->slide_tilde_01_up,
                    this->slide_tilde_01_down,
                    this->signals[1],
                    n
                );
            
                this->scale_tilde_01_perform(
                    this->signals[1],
                    this->scale_tilde_01_lowin,
                    this->scale_tilde_01_hiin,
                    this->scale_tilde_01_lowout,
                    this->scale_tilde_01_highout,
                    this->scale_tilde_01_pow,
                    out1,
                    n
                );
            
                this->stackprotect_perform(n);
                this->audioProcessSampleCount += this->vs;
            }
            
            void prepareToProcess(number sampleRate, Index maxBlockSize, bool force) {
                if (this->maxvs < maxBlockSize || !this->didAllocateSignals) {
                    Index i;
            
                    for (i = 0; i < 3; i++) {
                        this->signals[i] = resizeSignal(this->signals[i], this->maxvs, maxBlockSize);
                    }
            
                    this->phasor_01_sigbuf = resizeSignal(this->phasor_01_sigbuf, this->maxvs, maxBlockSize);
                    this->zeroBuffer = resizeSignal(this->zeroBuffer, this->maxvs, maxBlockSize);
                    this->dummyBuffer = resizeSignal(this->dummyBuffer, this->maxvs, maxBlockSize);
                    this->didAllocateSignals = true;
                }
            
                const bool sampleRateChanged = sampleRate != this->sr;
                const bool maxvsChanged = maxBlockSize != this->maxvs;
                const bool forceDSPSetup = sampleRateChanged || maxvsChanged || force;
            
                if (sampleRateChanged || maxvsChanged) {
                    this->vs = maxBlockSize;
                    this->maxvs = maxBlockSize;
                    this->sr = sampleRate;
                    this->invsr = 1 / sampleRate;
                }
            
                this->phasor_01_dspsetup(forceDSPSetup);
            
                if (sampleRateChanged)
                    this->onSampleRateChanged(sampleRate);
            }
            
            void setProbingTarget(MessageTag id) {
                switch (id) {
                default:
                    {
                    this->setProbingIndex(-1);
                    break;
                    }
                }
            }
            
            void setProbingIndex(ProbingIndex ) {}
            
            Index getProbingChannels(MessageTag outletId) const {
                RNBO_UNUSED(outletId);
                return 0;
            }
            
            Index getIsMuted()  {
                return this->isMuted;
            }
            
            void setIsMuted(Index v)  {
                this->isMuted = v;
            }
            
            void onSampleRateChanged(double ) {}
            
            Index getPatcherSerial() const {
                return 0;
            }
            
            void getState(PatcherStateInterface& ) {}
            
            void setState() {}
            
            void getPreset(PatcherStateInterface& ) {}
            
            void setParameterValue(ParameterIndex , ParameterValue , MillisecondTime ) {}
            
            void processParameterEvent(ParameterIndex index, ParameterValue value, MillisecondTime time) {
                this->setParameterValue(index, value, time);
            }
            
            void processParameterBangEvent(ParameterIndex index, MillisecondTime time) {
                this->setParameterValue(index, this->getParameterValue(index), time);
            }
            
            void processNormalizedParameterEvent(ParameterIndex index, ParameterValue value, MillisecondTime time) {
                this->setParameterValueNormalized(index, value, time);
            }
            
            ParameterValue getParameterValue(ParameterIndex index)  {
                switch (index) {
                default:
                    {
                    return 0;
                    }
                }
            }
            
            ParameterIndex getNumSignalInParameters() const {
                return 0;
            }
            
            ParameterIndex getNumSignalOutParameters() const {
                return 0;
            }
            
            ParameterIndex getNumParameters() const {
                return 0;
            }
            
            ConstCharPointer getParameterName(ParameterIndex index) const {
                switch (index) {
                default:
                    {
                    return "bogus";
                    }
                }
            }
            
            ConstCharPointer getParameterId(ParameterIndex index) const {
                switch (index) {
                default:
                    {
                    return "bogus";
                    }
                }
            }
            
            void getParameterInfo(ParameterIndex , ParameterInfo * ) const {}
            
            void sendParameter(ParameterIndex index, bool ignoreValue) {
                this->getPatcher()->sendParameter(index + this->parameterOffset, ignoreValue);
            }
            
            void setParameterOffset(ParameterIndex offset) {
                this->parameterOffset = offset;
            }
            
            ParameterValue applyStepsToNormalizedParameterValue(ParameterValue normalizedValue, int steps) const {
                if (steps == 1) {
                    if (normalizedValue > 0) {
                        normalizedValue = 1.;
                    }
                } else {
                    ParameterValue oneStep = (number)1. / (steps - 1);
                    ParameterValue numberOfSteps = rnbo_fround(normalizedValue / oneStep * 1 / (number)1) * (number)1;
                    normalizedValue = numberOfSteps * oneStep;
                }
            
                return normalizedValue;
            }
            
            ParameterValue convertToNormalizedParameterValue(ParameterIndex index, ParameterValue value) const {
                switch (index) {
                default:
                    {
                    return value;
                    }
                }
            }
            
            ParameterValue convertFromNormalizedParameterValue(ParameterIndex index, ParameterValue value) const {
                value = (value < 0 ? 0 : (value > 1 ? 1 : value));
            
                switch (index) {
                default:
                    {
                    return value;
                    }
                }
            }
            
            ParameterValue constrainParameterValue(ParameterIndex index, ParameterValue value) const {
                switch (index) {
                default:
                    {
                    return value;
                    }
                }
            }
            
            void scheduleParamInit(ParameterIndex index, Index order) {
                this->getPatcher()->scheduleParamInit(index + this->parameterOffset, order);
            }
            
            void processClockEvent(MillisecondTime time, ClockId index, bool hasValue, ParameterValue value) {
                RNBO_UNUSED(value);
                RNBO_UNUSED(hasValue);
                this->updateTime(time);
            
                switch (index) {
                case 892732297:
                    {
                    this->loadmess_01_startupbang_bang();
                    break;
                    }
                case 29237386:
                    {
                    this->loadmess_02_startupbang_bang();
                    break;
                    }
                }
            }
            
            void processOutletAtCurrentTime(EngineLink* , OutletIndex , ParameterValue ) {}
            
            void processOutletEvent(
                EngineLink* sender,
                OutletIndex index,
                ParameterValue value,
                MillisecondTime time
            ) {
                this->updateTime(time);
                this->processOutletAtCurrentTime(sender, index, value);
            }
            
            void processNumMessage(MessageTag , MessageTag , MillisecondTime , number ) {}
            
            void processListMessage(MessageTag , MessageTag , MillisecondTime , const list& ) {}
            
            void processBangMessage(MessageTag tag, MessageTag objectId, MillisecondTime time) {
                this->updateTime(time);
            
                switch (tag) {
                case TAG("startupbang"):
                    {
                    if (TAG("drifter/crackle[2]/loadmess_obj-3") == objectId)
                        this->loadmess_01_startupbang_bang();
            
                    if (TAG("drifter/crackle[2]/loadmess_obj-2") == objectId)
                        this->loadmess_02_startupbang_bang();
            
                    break;
                    }
                }
            }
            
            MessageTagInfo resolveTag(MessageTag tag) const {
                switch (tag) {
                case TAG("startupbang"):
                    {
                    return "startupbang";
                    }
                case TAG("drifter/crackle[2]/loadmess_obj-3"):
                    {
                    return "drifter/crackle[2]/loadmess_obj-3";
                    }
                case TAG("drifter/crackle[2]/loadmess_obj-2"):
                    {
                    return "drifter/crackle[2]/loadmess_obj-2";
                    }
                }
            
                return nullptr;
            }
            
            DataRef* getDataRef(DataRefIndex index)  {
                switch (index) {
                default:
                    {
                    return nullptr;
                    }
                }
            }
            
            DataRefIndex getNumDataRefs() const {
                return 0;
            }
            
            void fillDataRef(DataRefIndex , DataRef& ) {}
            
            void processDataViewUpdate(DataRefIndex , MillisecondTime ) {}
            
            void initialize() {
                this->assign_defaults();
                this->setState();
            }
            
            protected:
            
            void loadmess_01_startupbang_bang() {
                this->loadmess_01_message_bang();
            }
            
            void loadmess_02_startupbang_bang() {
                this->loadmess_02_message_bang();
            }
            
            void eventinlet_07_out1_bang_bang() {
                this->select_01_input_bang_bang();
            }
            
            void eventinlet_07_out1_list_set(const list& v) {
                {
                    number converted = (v->length > 0 ? v[0] : 0);
                    this->select_01_input_number_set(converted);
                }
            }
            
            number msToSamps(MillisecondTime ms, number sampleRate) {
                return ms * sampleRate * 0.001;
            }
            
            MillisecondTime sampsToMs(SampleIndex samps) {
                return samps * (this->invsr * 1000);
            }
            
            Index getMaxBlockSize() const {
                return this->maxvs;
            }
            
            number getSampleRate() const {
                return this->sr;
            }
            
            bool hasFixedVectorSize() const {
                return false;
            }
            
            Index getNumInputChannels() const {
                return 0;
            }
            
            Index getNumOutputChannels() const {
                return 1;
            }
            
            void initializeObjects() {
                this->noise_tilde_05_init();
            }
            
            void sendOutlet(OutletIndex index, ParameterValue value) {
                this->getEngine()->sendOutlet(this, index, value);
            }
            
            void startup() {
                this->updateTime(this->getEngine()->getCurrentTime());
                this->getEngine()->scheduleClockEvent(this, 892732297, 0 + this->_currentTime);;
                this->getEngine()->scheduleClockEvent(this, 29237386, 0 + this->_currentTime);;
            }
            
            void allocateDataRefs() {}
            
            void phasor_01_freq_set(number v) {
                this->phasor_01_freq = v;
            }
            
            void trigger_11_out1_set(number v) {
                this->phasor_01_freq_set(v);
            }
            
            void trigger_11_input_bang_bang() {
                this->trigger_11_out1_set(42);
            }
            
            void slide_tilde_01_down_set(number v) {
                this->slide_tilde_01_down = v;
            }
            
            void mstosamps_02_out1_set(number v) {
                this->slide_tilde_01_down_set(v);
            }
            
            void mstosamps_02_ms_set(number ms) {
                this->mstosamps_02_ms = ms;
            
                {
                    this->mstosamps_02_out1_set(ms * this->sr * 0.001);
                    return;
                }
            }
            
            void trigger_06_out1_set(number v) {
                this->mstosamps_02_ms_set(v);
            }
            
            void trigger_06_input_bang_bang() {
                this->trigger_06_out1_set(2.5);
            }
            
            void slide_tilde_01_up_set(number v) {
                this->slide_tilde_01_up = v;
            }
            
            void mstosamps_01_out1_set(number v) {
                this->slide_tilde_01_up_set(v);
            }
            
            void mstosamps_01_ms_set(number ms) {
                this->mstosamps_01_ms = ms;
            
                {
                    this->mstosamps_01_out1_set(ms * this->sr * 0.001);
                    return;
                }
            }
            
            void trigger_01_out1_set(number v) {
                this->mstosamps_01_ms_set(v);
            }
            
            void trigger_01_input_bang_bang() {
                this->trigger_01_out1_set(7.4);
            }
            
            void select_01_match1_bang() {
                this->trigger_11_input_bang_bang();
                this->trigger_06_input_bang_bang();
                this->trigger_01_input_bang_bang();
            }
            
            void trigger_12_out1_set(number v) {
                this->phasor_01_freq_set(v);
            }
            
            void trigger_12_input_bang_bang() {
                this->trigger_12_out1_set(22);
            }
            
            void trigger_07_out1_set(number v) {
                this->mstosamps_02_ms_set(v);
            }
            
            void trigger_07_input_bang_bang() {
                this->trigger_07_out1_set(9.1);
            }
            
            void trigger_02_out1_set(number v) {
                this->mstosamps_01_ms_set(v);
            }
            
            void trigger_02_input_bang_bang() {
                this->trigger_02_out1_set(18);
            }
            
            void select_01_match2_bang() {
                this->trigger_12_input_bang_bang();
                this->trigger_07_input_bang_bang();
                this->trigger_02_input_bang_bang();
            }
            
            void trigger_13_out1_set(number v) {
                this->phasor_01_freq_set(v);
            }
            
            void trigger_13_input_bang_bang() {
                this->trigger_13_out1_set(92);
            }
            
            void trigger_08_out1_set(number v) {
                this->mstosamps_02_ms_set(v);
            }
            
            void trigger_08_input_bang_bang() {
                this->trigger_08_out1_set(7);
            }
            
            void trigger_03_out1_set(number v) {
                this->mstosamps_01_ms_set(v);
            }
            
            void trigger_03_input_bang_bang() {
                this->trigger_03_out1_set(3);
            }
            
            void select_01_match3_bang() {
                this->trigger_13_input_bang_bang();
                this->trigger_08_input_bang_bang();
                this->trigger_03_input_bang_bang();
            }
            
            void trigger_14_out1_set(number v) {
                this->phasor_01_freq_set(v);
            }
            
            void trigger_14_input_bang_bang() {
                this->trigger_14_out1_set(14);
            }
            
            void trigger_09_out1_set(number v) {
                this->mstosamps_02_ms_set(v);
            }
            
            void trigger_09_input_bang_bang() {
                this->trigger_09_out1_set(12.7);
            }
            
            void trigger_04_out1_set(number v) {
                this->mstosamps_01_ms_set(v);
            }
            
            void trigger_04_input_bang_bang() {
                this->trigger_04_out1_set(26);
            }
            
            void select_01_match4_bang() {
                this->trigger_14_input_bang_bang();
                this->trigger_09_input_bang_bang();
                this->trigger_04_input_bang_bang();
            }
            
            void trigger_15_out1_set(number v) {
                this->phasor_01_freq_set(v);
            }
            
            void trigger_15_input_bang_bang() {
                this->trigger_15_out1_set(277);
            }
            
            void trigger_10_out1_set(number v) {
                this->mstosamps_02_ms_set(v);
            }
            
            void trigger_10_input_bang_bang() {
                this->trigger_10_out1_set(3.2);
            }
            
            void trigger_05_out1_set(number v) {
                this->mstosamps_01_ms_set(v);
            }
            
            void trigger_05_input_bang_bang() {
                this->trigger_05_out1_set(3);
            }
            
            void select_01_match5_bang() {
                this->trigger_15_input_bang_bang();
                this->trigger_10_input_bang_bang();
                this->trigger_05_input_bang_bang();
            }
            
            void select_01_match6_bang() {}
            
            void select_01_match7_bang() {}
            
            void select_01_match8_bang() {}
            
            void select_01_match9_bang() {}
            
            void select_01_nomatch_number_set(number ) {}
            
            void select_01_input_number_set(number v) {
                if (v == this->select_01_test1)
                    this->select_01_match1_bang();
                else if (v == this->select_01_test2)
                    this->select_01_match2_bang();
                else if (v == this->select_01_test3)
                    this->select_01_match3_bang();
                else if (v == this->select_01_test4)
                    this->select_01_match4_bang();
                else if (v == this->select_01_test5)
                    this->select_01_match5_bang();
                else if (v == this->select_01_test6)
                    this->select_01_match6_bang();
                else if (v == this->select_01_test7)
                    this->select_01_match7_bang();
                else if (v == this->select_01_test8)
                    this->select_01_match8_bang();
                else if (v == this->select_01_test9)
                    this->select_01_match9_bang();
                else
                    this->select_01_nomatch_number_set(v);
            }
            
            void eventinlet_07_out1_number_set(number v) {
                this->select_01_input_number_set(v);
            }
            
            void scale_tilde_01_lowout_set(number v) {
                this->scale_tilde_01_lowout = v;
            }
            
            void loadmess_01_message_bang() {
                list v = this->loadmess_01_message;
            
                {
                    number converted = (v->length > 0 ? v[0] : 0);
                    this->scale_tilde_01_lowout_set(converted);
                }
            }
            
            void scale_tilde_01_highout_set(number v) {
                this->scale_tilde_01_highout = v;
            }
            
            void loadmess_02_message_bang() {
                list v = this->loadmess_02_message;
            
                {
                    number converted = (v->length > 0 ? v[0] : 0);
                    this->scale_tilde_01_highout_set(converted);
                }
            }
            
            void select_01_nomatch_bang_bang() {}
            
            void select_01_input_bang_bang() {
                this->select_01_nomatch_bang_bang();
            }
            
            void noise_tilde_05_perform(SampleValue * out1, Index n) {
                auto __noise_tilde_05_state = this->noise_tilde_05_state;
                Index i;
            
                for (i = 0; i < n; i++) {
                    out1[(Index)i] = xoshiro_next(__noise_tilde_05_state);
                }
            }
            
            void phasor_01_perform(number freq, SampleValue * out, Index n) {
                for (Index i = 0; i < n; i++) {
                    out[(Index)i] = this->phasor_01_ph_next(freq, -1);
                    this->phasor_01_sigbuf[(Index)i] = -1;
                }
            }
            
            void sah_tilde_01_perform(
                const Sample * input,
                const Sample * trig,
                number thresh,
                SampleValue * out,
                Index n
            ) {
                RNBO_UNUSED(thresh);
            
                for (Index i = 0; i < n; i++) {
                    out[(Index)i] = this->sah_tilde_01_s_next(input[(Index)i], trig[(Index)i], 0.5);
                }
            }
            
            void slide_tilde_01_perform(const Sample * x, number up, number down, SampleValue * out1, Index n) {
                auto __slide_tilde_01_prev = this->slide_tilde_01_prev;
                auto iup = this->safediv(1., this->maximum(1., rnbo_abs(up)));
                auto idown = this->safediv(1., this->maximum(1., rnbo_abs(down)));
                Index i;
            
                for (i = 0; i < n; i++) {
                    number temp = x[(Index)i] - __slide_tilde_01_prev;
                    __slide_tilde_01_prev = __slide_tilde_01_prev + ((x[(Index)i] > __slide_tilde_01_prev ? iup : idown)) * temp;
                    out1[(Index)i] = __slide_tilde_01_prev;
                }
            
                this->slide_tilde_01_prev = __slide_tilde_01_prev;
            }
            
            void scale_tilde_01_perform(
                const Sample * x,
                number lowin,
                number hiin,
                number lowout,
                number highout,
                number pow,
                SampleValue * out1,
                Index n
            ) {
                RNBO_UNUSED(pow);
                RNBO_UNUSED(hiin);
                RNBO_UNUSED(lowin);
                auto inscale = this->safediv(1., 1 - -1);
                number outdiff = highout - lowout;
                Index i;
            
                for (i = 0; i < n; i++) {
                    number value = (x[(Index)i] - -1) * inscale;
                    value = value * outdiff + lowout;
                    out1[(Index)i] = value;
                }
            }
            
            void stackprotect_perform(Index n) {
                RNBO_UNUSED(n);
                auto __stackprotect_count = this->stackprotect_count;
                __stackprotect_count = 0;
                this->stackprotect_count = __stackprotect_count;
            }
            
            void noise_tilde_05_init() {
                this->noise_tilde_05_reset();
            }
            
            void noise_tilde_05_reset() {
                xoshiro_reset(
                    systemticks() + this->voice() + this->random(0, 10000),
                    this->noise_tilde_05_state
                );
            }
            
            number sah_tilde_01_s_next(number x, number trig, number thresh) {
                if (this->sah_tilde_01_s_prev <= thresh && trig > thresh)
                    this->sah_tilde_01_s_value = x;
            
                this->sah_tilde_01_s_prev = trig;
                return this->sah_tilde_01_s_value;
            }
            
            void sah_tilde_01_s_reset() {
                this->sah_tilde_01_s_prev = 0.;
                this->sah_tilde_01_s_value = 0.;
            }
            
            number phasor_01_ph_next(number freq, number reset) {
                RNBO_UNUSED(reset);
                number pincr = freq * this->phasor_01_ph_conv;
            
                if (this->phasor_01_ph_currentPhase < 0.)
                    this->phasor_01_ph_currentPhase = 1. + this->phasor_01_ph_currentPhase;
            
                if (this->phasor_01_ph_currentPhase > 1.)
                    this->phasor_01_ph_currentPhase = this->phasor_01_ph_currentPhase - 1.;
            
                number tmp = this->phasor_01_ph_currentPhase;
                this->phasor_01_ph_currentPhase += pincr;
                return tmp;
            }
            
            void phasor_01_ph_reset() {
                this->phasor_01_ph_currentPhase = 0;
            }
            
            void phasor_01_ph_dspsetup() {
                this->phasor_01_ph_conv = (number)1 / this->sr;
            }
            
            void phasor_01_dspsetup(bool force) {
                if ((bool)(this->phasor_01_setupDone) && (bool)(!(bool)(force)))
                    return;
            
                this->phasor_01_conv = (number)1 / this->samplerate();
                this->phasor_01_setupDone = true;
                this->phasor_01_ph_dspsetup();
            }
            
            bool stackprotect_check() {
                this->stackprotect_count++;
            
                if (this->stackprotect_count > 128) {
                    console->log("STACK OVERFLOW DETECTED - stopped processing branch !");
                    return true;
                }
            
                return false;
            }
            
            void updateTime(MillisecondTime time) {
                this->_currentTime = time;
                this->sampleOffsetIntoNextAudioBuffer = (SampleIndex)(rnbo_fround(this->msToSamps(time - this->getEngine()->getCurrentTime(), this->sr)));
            
                if (this->sampleOffsetIntoNextAudioBuffer >= (SampleIndex)(this->vs))
                    this->sampleOffsetIntoNextAudioBuffer = (SampleIndex)(this->vs) - 1;
            
                if (this->sampleOffsetIntoNextAudioBuffer < 0)
                    this->sampleOffsetIntoNextAudioBuffer = 0;
            }
            
            void assign_defaults()
            {
                scale_tilde_01_x = 0;
                scale_tilde_01_lowin = -1;
                scale_tilde_01_hiin = 1;
                scale_tilde_01_lowout = 0;
                scale_tilde_01_highout = 1;
                scale_tilde_01_pow = 1;
                loadmess_01_message = { 0.09 };
                loadmess_02_message = { 1.2 };
                slide_tilde_01_x = 0;
                slide_tilde_01_up = 5;
                slide_tilde_01_down = 5000;
                sah_tilde_01_input = 0;
                sah_tilde_01_trig = -1;
                sah_tilde_01_thresh = 0.5;
                select_01_test1 = 0;
                select_01_test2 = 1;
                select_01_test3 = 2;
                select_01_test4 = 3;
                select_01_test5 = 4;
                select_01_test6 = 5;
                select_01_test7 = 6;
                select_01_test8 = 7;
                select_01_test9 = 8;
                mstosamps_01_ms = 0;
                mstosamps_02_ms = 0;
                phasor_01_freq = 5;
                _currentTime = 0;
                audioProcessSampleCount = 0;
                sampleOffsetIntoNextAudioBuffer = 0;
                zeroBuffer = nullptr;
                dummyBuffer = nullptr;
                signals[0] = nullptr;
                signals[1] = nullptr;
                signals[2] = nullptr;
                didAllocateSignals = 0;
                vs = 0;
                maxvs = 0;
                sr = 44100;
                invsr = 0.00002267573696;
                slide_tilde_01_prev = 0;
                sah_tilde_01_s_prev = 0;
                sah_tilde_01_s_value = 0;
                phasor_01_sigbuf = nullptr;
                phasor_01_lastLockedPhase = 0;
                phasor_01_conv = 0;
                phasor_01_ph_currentPhase = 0;
                phasor_01_ph_conv = 0;
                phasor_01_setupDone = false;
                stackprotect_count = 0;
                _voiceIndex = 0;
                _noteNumber = 0;
                isMuted = 1;
                parameterOffset = 0;
            }
            
            // member variables
            
                number scale_tilde_01_x;
                number scale_tilde_01_lowin;
                number scale_tilde_01_hiin;
                number scale_tilde_01_lowout;
                number scale_tilde_01_highout;
                number scale_tilde_01_pow;
                list loadmess_01_message;
                list loadmess_02_message;
                number slide_tilde_01_x;
                number slide_tilde_01_up;
                number slide_tilde_01_down;
                number sah_tilde_01_input;
                number sah_tilde_01_trig;
                number sah_tilde_01_thresh;
                number select_01_test1;
                number select_01_test2;
                number select_01_test3;
                number select_01_test4;
                number select_01_test5;
                number select_01_test6;
                number select_01_test7;
                number select_01_test8;
                number select_01_test9;
                number mstosamps_01_ms;
                number mstosamps_02_ms;
                number phasor_01_freq;
                MillisecondTime _currentTime;
                UInt64 audioProcessSampleCount;
                SampleIndex sampleOffsetIntoNextAudioBuffer;
                signal zeroBuffer;
                signal dummyBuffer;
                SampleValue * signals[3];
                bool didAllocateSignals;
                Index vs;
                Index maxvs;
                number sr;
                number invsr;
                UInt noise_tilde_05_state[4] = { };
                number slide_tilde_01_prev;
                number sah_tilde_01_s_prev;
                number sah_tilde_01_s_value;
                signal phasor_01_sigbuf;
                number phasor_01_lastLockedPhase;
                number phasor_01_conv;
                number phasor_01_ph_currentPhase;
                number phasor_01_ph_conv;
                bool phasor_01_setupDone;
                number stackprotect_count;
                Index _voiceIndex;
                Int _noteNumber;
                Index isMuted;
                ParameterIndex parameterOffset;
            
    };
    
    class RNBOSubpatcher_648 : public PatcherInterfaceImpl {
            
            friend class RNBOSubpatcher_655;
            friend class LoFiDrifter;
            
            public:
            
            RNBOSubpatcher_648()
            {
            }
            
            ~RNBOSubpatcher_648()
            {
            }
            
            virtual RNBOSubpatcher_655* getPatcher() const {
                return static_cast<RNBOSubpatcher_655 *>(_parentPatcher);
            }
            
            LoFiDrifter* getTopLevelPatcher() {
                return this->getPatcher()->getTopLevelPatcher();
            }
            
            void cancelClockEvents()
            {
                getEngine()->flushClockEvents(this, -281953904, false);
            }
            
            SampleIndex currentsampletime() {
                return this->audioProcessSampleCount + this->sampleOffsetIntoNextAudioBuffer;
            }
            
            number mstosamps(MillisecondTime ms) {
                return ms * this->sr * 0.001;
            }
            
            Index getNumMidiInputPorts() const {
                return 0;
            }
            
            void processMidiEvent(MillisecondTime , int , ConstByteArray , Index ) {}
            
            Index getNumMidiOutputPorts() const {
                return 0;
            }
            
            void process(
                const SampleValue * const* inputs,
                Index numInputs,
                SampleValue * const* outputs,
                Index numOutputs,
                Index n
            ) {
                this->vs = n;
                this->updateTime(this->getEngine()->getCurrentTime());
                SampleValue * out1 = (numOutputs >= 1 && outputs[0] ? outputs[0] : this->dummyBuffer);
                const SampleValue * in1 = (numInputs >= 1 && inputs[0] ? inputs[0] : this->zeroBuffer);
                this->ip_03_perform(this->signals[0], n);
                this->dspexpr_17_perform(in1, this->dspexpr_17_in2, this->dspexpr_17_in3, this->signals[1], n);
                this->linetilde_05_perform(this->signals[2], n);
                this->dspexpr_15_perform(this->signals[0], this->signals[1], this->signals[2], this->signals[3], n);
                this->dspexpr_16_perform(this->signals[3], this->dspexpr_16_in2, this->dspexpr_16_in3, out1, n);
                this->stackprotect_perform(n);
                this->audioProcessSampleCount += this->vs;
            }
            
            void prepareToProcess(number sampleRate, Index maxBlockSize, bool force) {
                if (this->maxvs < maxBlockSize || !this->didAllocateSignals) {
                    Index i;
            
                    for (i = 0; i < 4; i++) {
                        this->signals[i] = resizeSignal(this->signals[i], this->maxvs, maxBlockSize);
                    }
            
                    this->ip_03_sigbuf = resizeSignal(this->ip_03_sigbuf, this->maxvs, maxBlockSize);
                    this->zeroBuffer = resizeSignal(this->zeroBuffer, this->maxvs, maxBlockSize);
                    this->dummyBuffer = resizeSignal(this->dummyBuffer, this->maxvs, maxBlockSize);
                    this->didAllocateSignals = true;
                }
            
                const bool sampleRateChanged = sampleRate != this->sr;
                const bool maxvsChanged = maxBlockSize != this->maxvs;
                const bool forceDSPSetup = sampleRateChanged || maxvsChanged || force;
            
                if (sampleRateChanged || maxvsChanged) {
                    this->vs = maxBlockSize;
                    this->maxvs = maxBlockSize;
                    this->sr = sampleRate;
                    this->invsr = 1 / sampleRate;
                }
            
                this->ip_03_dspsetup(forceDSPSetup);
            
                if (sampleRateChanged)
                    this->onSampleRateChanged(sampleRate);
            }
            
            void setProbingTarget(MessageTag id) {
                switch (id) {
                default:
                    {
                    this->setProbingIndex(-1);
                    break;
                    }
                }
            }
            
            void setProbingIndex(ProbingIndex ) {}
            
            Index getProbingChannels(MessageTag outletId) const {
                RNBO_UNUSED(outletId);
                return 0;
            }
            
            Index getIsMuted()  {
                return this->isMuted;
            }
            
            void setIsMuted(Index v)  {
                this->isMuted = v;
            }
            
            void onSampleRateChanged(double ) {}
            
            Index getPatcherSerial() const {
                return 0;
            }
            
            void getState(PatcherStateInterface& ) {}
            
            void setState() {}
            
            void getPreset(PatcherStateInterface& ) {}
            
            void setParameterValue(ParameterIndex , ParameterValue , MillisecondTime ) {}
            
            void processParameterEvent(ParameterIndex index, ParameterValue value, MillisecondTime time) {
                this->setParameterValue(index, value, time);
            }
            
            void processParameterBangEvent(ParameterIndex index, MillisecondTime time) {
                this->setParameterValue(index, this->getParameterValue(index), time);
            }
            
            void processNormalizedParameterEvent(ParameterIndex index, ParameterValue value, MillisecondTime time) {
                this->setParameterValueNormalized(index, value, time);
            }
            
            ParameterValue getParameterValue(ParameterIndex index)  {
                switch (index) {
                default:
                    {
                    return 0;
                    }
                }
            }
            
            ParameterIndex getNumSignalInParameters() const {
                return 0;
            }
            
            ParameterIndex getNumSignalOutParameters() const {
                return 0;
            }
            
            ParameterIndex getNumParameters() const {
                return 0;
            }
            
            ConstCharPointer getParameterName(ParameterIndex index) const {
                switch (index) {
                default:
                    {
                    return "bogus";
                    }
                }
            }
            
            ConstCharPointer getParameterId(ParameterIndex index) const {
                switch (index) {
                default:
                    {
                    return "bogus";
                    }
                }
            }
            
            void getParameterInfo(ParameterIndex , ParameterInfo * ) const {}
            
            void sendParameter(ParameterIndex index, bool ignoreValue) {
                this->getPatcher()->sendParameter(index + this->parameterOffset, ignoreValue);
            }
            
            void setParameterOffset(ParameterIndex offset) {
                this->parameterOffset = offset;
            }
            
            ParameterValue applyStepsToNormalizedParameterValue(ParameterValue normalizedValue, int steps) const {
                if (steps == 1) {
                    if (normalizedValue > 0) {
                        normalizedValue = 1.;
                    }
                } else {
                    ParameterValue oneStep = (number)1. / (steps - 1);
                    ParameterValue numberOfSteps = rnbo_fround(normalizedValue / oneStep * 1 / (number)1) * (number)1;
                    normalizedValue = numberOfSteps * oneStep;
                }
            
                return normalizedValue;
            }
            
            ParameterValue convertToNormalizedParameterValue(ParameterIndex index, ParameterValue value) const {
                switch (index) {
                default:
                    {
                    return value;
                    }
                }
            }
            
            ParameterValue convertFromNormalizedParameterValue(ParameterIndex index, ParameterValue value) const {
                value = (value < 0 ? 0 : (value > 1 ? 1 : value));
            
                switch (index) {
                default:
                    {
                    return value;
                    }
                }
            }
            
            ParameterValue constrainParameterValue(ParameterIndex index, ParameterValue value) const {
                switch (index) {
                default:
                    {
                    return value;
                    }
                }
            }
            
            void scheduleParamInit(ParameterIndex index, Index order) {
                this->getPatcher()->scheduleParamInit(index + this->parameterOffset, order);
            }
            
            void processClockEvent(MillisecondTime time, ClockId index, bool hasValue, ParameterValue value) {
                RNBO_UNUSED(value);
                RNBO_UNUSED(hasValue);
                this->updateTime(time);
            
                switch (index) {
                case -281953904:
                    {
                    this->linetilde_05_target_bang();
                    break;
                    }
                }
            }
            
            void processOutletAtCurrentTime(EngineLink* , OutletIndex , ParameterValue ) {}
            
            void processOutletEvent(
                EngineLink* sender,
                OutletIndex index,
                ParameterValue value,
                MillisecondTime time
            ) {
                this->updateTime(time);
                this->processOutletAtCurrentTime(sender, index, value);
            }
            
            void processNumMessage(MessageTag , MessageTag , MillisecondTime , number ) {}
            
            void processListMessage(MessageTag , MessageTag , MillisecondTime , const list& ) {}
            
            void processBangMessage(MessageTag , MessageTag , MillisecondTime ) {}
            
            MessageTagInfo resolveTag(MessageTag tag) const {
                switch (tag) {
            
                }
            
                return nullptr;
            }
            
            DataRef* getDataRef(DataRefIndex index)  {
                switch (index) {
                default:
                    {
                    return nullptr;
                    }
                }
            }
            
            DataRefIndex getNumDataRefs() const {
                return 0;
            }
            
            void fillDataRef(DataRefIndex , DataRef& ) {}
            
            void processDataViewUpdate(DataRefIndex , MillisecondTime ) {}
            
            void initialize() {
                this->assign_defaults();
                this->setState();
            }
            
            protected:
            
            void eventinlet_08_out1_bang_bang() {
                this->linetilde_05_segments_bang();
            }
            
            void eventinlet_08_out1_list_set(const list& v) {
                this->linetilde_05_segments_set(v);
            }
            
            void linetilde_05_target_bang() {}
            
            number msToSamps(MillisecondTime ms, number sampleRate) {
                return ms * sampleRate * 0.001;
            }
            
            MillisecondTime sampsToMs(SampleIndex samps) {
                return samps * (this->invsr * 1000);
            }
            
            Index getMaxBlockSize() const {
                return this->maxvs;
            }
            
            number getSampleRate() const {
                return this->sr;
            }
            
            bool hasFixedVectorSize() const {
                return false;
            }
            
            Index getNumInputChannels() const {
                return 1;
            }
            
            Index getNumOutputChannels() const {
                return 1;
            }
            
            void initializeObjects() {
                this->ip_03_init();
            }
            
            void sendOutlet(OutletIndex index, ParameterValue value) {
                this->getEngine()->sendOutlet(this, index, value);
            }
            
            void startup() {}
            
            void allocateDataRefs() {}
            
            void linetilde_05_time_set(number v) {
                this->linetilde_05_time = v;
            }
            
            void linetilde_05_segments_set(const list& v) {
                this->linetilde_05_segments = jsCreateListCopy(v);
            
                if ((bool)(v->length)) {
                    if (v->length == 1 && this->linetilde_05_time == 0) {
                        this->linetilde_05_activeRamps->length = 0;
                        this->linetilde_05_currentValue = v[0];
                    } else {
                        auto currentTime = this->currentsampletime();
                        number lastRampValue = this->linetilde_05_currentValue;
                        number rampEnd = currentTime - this->sampleOffsetIntoNextAudioBuffer;
            
                        for (Index i = 0; i < this->linetilde_05_activeRamps->length; i += 3) {
                            rampEnd = this->linetilde_05_activeRamps[(Index)(i + 2)];
            
                            if (rampEnd > currentTime) {
                                this->linetilde_05_activeRamps[(Index)(i + 2)] = currentTime;
                                number diff = rampEnd - currentTime;
                                number valueDiff = diff * this->linetilde_05_activeRamps[(Index)(i + 1)];
                                lastRampValue = this->linetilde_05_activeRamps[(Index)i] - valueDiff;
                                this->linetilde_05_activeRamps[(Index)i] = lastRampValue;
                                this->linetilde_05_activeRamps->length = i + 3;
                                rampEnd = currentTime;
                            } else {
                                lastRampValue = this->linetilde_05_activeRamps[(Index)i];
                            }
                        }
            
                        if (rampEnd < currentTime) {
                            this->linetilde_05_activeRamps->push(lastRampValue);
                            this->linetilde_05_activeRamps->push(0);
                            this->linetilde_05_activeRamps->push(currentTime);
                        }
            
                        number lastRampEnd = currentTime;
            
                        for (Index i = 0; i < v->length; i += 2) {
                            number destinationValue = v[(Index)i];
                            number inc = 0;
                            number rampTimeInSamples;
            
                            if (v->length > i + 1) {
                                rampTimeInSamples = this->mstosamps(v[(Index)(i + 1)]);
            
                                if ((bool)(this->linetilde_05_keepramp)) {
                                    this->linetilde_05_time_set(v[(Index)(i + 1)]);
                                }
                            } else {
                                rampTimeInSamples = this->mstosamps(this->linetilde_05_time);
                            }
            
                            if (rampTimeInSamples <= 0) {
                                rampTimeInSamples = 1;
                            }
            
                            inc = (destinationValue - lastRampValue) / rampTimeInSamples;
                            lastRampEnd += rampTimeInSamples;
                            this->linetilde_05_activeRamps->push(destinationValue);
                            this->linetilde_05_activeRamps->push(inc);
                            this->linetilde_05_activeRamps->push(lastRampEnd);
                            lastRampValue = destinationValue;
                        }
                    }
                }
            }
            
            void eventinlet_08_out1_number_set(number v) {
                {
                    list converted = {v};
                    this->linetilde_05_segments_set(converted);
                }
            }
            
            void linetilde_05_segments_bang() {
                list v = this->linetilde_05_segments;
            
                if ((bool)(v->length)) {
                    if (v->length == 1 && this->linetilde_05_time == 0) {
                        this->linetilde_05_activeRamps->length = 0;
                        this->linetilde_05_currentValue = v[0];
                    } else {
                        auto currentTime = this->currentsampletime();
                        number lastRampValue = this->linetilde_05_currentValue;
                        number rampEnd = currentTime - this->sampleOffsetIntoNextAudioBuffer;
            
                        for (Index i = 0; i < this->linetilde_05_activeRamps->length; i += 3) {
                            rampEnd = this->linetilde_05_activeRamps[(Index)(i + 2)];
            
                            if (rampEnd > currentTime) {
                                this->linetilde_05_activeRamps[(Index)(i + 2)] = currentTime;
                                number diff = rampEnd - currentTime;
                                number valueDiff = diff * this->linetilde_05_activeRamps[(Index)(i + 1)];
                                lastRampValue = this->linetilde_05_activeRamps[(Index)i] - valueDiff;
                                this->linetilde_05_activeRamps[(Index)i] = lastRampValue;
                                this->linetilde_05_activeRamps->length = i + 3;
                                rampEnd = currentTime;
                            } else {
                                lastRampValue = this->linetilde_05_activeRamps[(Index)i];
                            }
                        }
            
                        if (rampEnd < currentTime) {
                            this->linetilde_05_activeRamps->push(lastRampValue);
                            this->linetilde_05_activeRamps->push(0);
                            this->linetilde_05_activeRamps->push(currentTime);
                        }
            
                        number lastRampEnd = currentTime;
            
                        for (Index i = 0; i < v->length; i += 2) {
                            number destinationValue = v[(Index)i];
                            number inc = 0;
                            number rampTimeInSamples;
            
                            if (v->length > i + 1) {
                                rampTimeInSamples = this->mstosamps(v[(Index)(i + 1)]);
            
                                if ((bool)(this->linetilde_05_keepramp)) {
                                    this->linetilde_05_time_set(v[(Index)(i + 1)]);
                                }
                            } else {
                                rampTimeInSamples = this->mstosamps(this->linetilde_05_time);
                            }
            
                            if (rampTimeInSamples <= 0) {
                                rampTimeInSamples = 1;
                            }
            
                            inc = (destinationValue - lastRampValue) / rampTimeInSamples;
                            lastRampEnd += rampTimeInSamples;
                            this->linetilde_05_activeRamps->push(destinationValue);
                            this->linetilde_05_activeRamps->push(inc);
                            this->linetilde_05_activeRamps->push(lastRampEnd);
                            lastRampValue = destinationValue;
                        }
                    }
                }
            }
            
            void ip_03_perform(SampleValue * out, Index n) {
                auto __ip_03_lastValue = this->ip_03_lastValue;
                auto __ip_03_lastIndex = this->ip_03_lastIndex;
            
                for (Index i = 0; i < n; i++) {
                    out[(Index)i] = ((SampleIndex)(i) >= __ip_03_lastIndex ? __ip_03_lastValue : this->ip_03_sigbuf[(Index)i]);
                }
            
                __ip_03_lastIndex = 0;
                this->ip_03_lastIndex = __ip_03_lastIndex;
            }
            
            void dspexpr_17_perform(const Sample * in1, number in2, number in3, SampleValue * out1, Index n) {
                RNBO_UNUSED(in3);
                RNBO_UNUSED(in2);
                Index i;
            
                for (i = 0; i < n; i++) {
                    out1[(Index)i] = (in1[(Index)i] > 1.5 ? 1.5 : (in1[(Index)i] < 0 ? 0 : in1[(Index)i]));//#map:_###_obj_###_:1
                }
            }
            
            void linetilde_05_perform(SampleValue * out, Index n) {
                auto __linetilde_05_time = this->linetilde_05_time;
                auto __linetilde_05_keepramp = this->linetilde_05_keepramp;
                auto __linetilde_05_currentValue = this->linetilde_05_currentValue;
                Index i = 0;
            
                if ((bool)(this->linetilde_05_activeRamps->length)) {
                    while ((bool)(this->linetilde_05_activeRamps->length) && i < n) {
                        number destinationValue = this->linetilde_05_activeRamps[0];
                        number inc = this->linetilde_05_activeRamps[1];
                        number rampTimeInSamples = this->linetilde_05_activeRamps[2] - this->audioProcessSampleCount - i;
                        number val = __linetilde_05_currentValue;
            
                        while (rampTimeInSamples > 0 && i < n) {
                            out[(Index)i] = val;
                            val += inc;
                            i++;
                            rampTimeInSamples--;
                        }
            
                        if (rampTimeInSamples <= 0) {
                            val = destinationValue;
                            this->linetilde_05_activeRamps->splice(0, 3);
            
                            if ((bool)(!(bool)(this->linetilde_05_activeRamps->length))) {
                                this->getEngine()->scheduleClockEventWithValue(
                                    this,
                                    -281953904,
                                    this->sampsToMs((SampleIndex)(this->vs)) + this->_currentTime,
                                    0
                                );;
            
                                if ((bool)(!(bool)(__linetilde_05_keepramp))) {
                                    __linetilde_05_time = 0;
                                }
                            }
                        }
            
                        __linetilde_05_currentValue = val;
                    }
                }
            
                while (i < n) {
                    out[(Index)i] = __linetilde_05_currentValue;
                    i++;
                }
            
                this->linetilde_05_currentValue = __linetilde_05_currentValue;
                this->linetilde_05_time = __linetilde_05_time;
            }
            
            void dspexpr_15_perform(
                const Sample * in1,
                const Sample * in2,
                const Sample * in3,
                SampleValue * out1,
                Index n
            ) {
                Index i;
            
                for (i = 0; i < n; i++) {
                    out1[(Index)i] = in1[(Index)i] + in3[(Index)i] * (in2[(Index)i] - in1[(Index)i]);//#map:_###_obj_###_:1
                }
            }
            
            void dspexpr_16_perform(const Sample * in1, number in2, number in3, SampleValue * out1, Index n) {
                RNBO_UNUSED(in3);
                RNBO_UNUSED(in2);
                Index i;
            
                for (i = 0; i < n; i++) {
                    out1[(Index)i] = (in1[(Index)i] > 1.5 ? 1.5 : (in1[(Index)i] < 0 ? 0 : in1[(Index)i]));//#map:_###_obj_###_:1
                }
            }
            
            void stackprotect_perform(Index n) {
                RNBO_UNUSED(n);
                auto __stackprotect_count = this->stackprotect_count;
                __stackprotect_count = 0;
                this->stackprotect_count = __stackprotect_count;
            }
            
            void ip_03_init() {
                this->ip_03_lastValue = this->ip_03_value;
            }
            
            void ip_03_dspsetup(bool force) {
                if ((bool)(this->ip_03_setupDone) && (bool)(!(bool)(force)))
                    return;
            
                this->ip_03_lastIndex = 0;
                this->ip_03_setupDone = true;
            }
            
            bool stackprotect_check() {
                this->stackprotect_count++;
            
                if (this->stackprotect_count > 128) {
                    console->log("STACK OVERFLOW DETECTED - stopped processing branch !");
                    return true;
                }
            
                return false;
            }
            
            void updateTime(MillisecondTime time) {
                this->_currentTime = time;
                this->sampleOffsetIntoNextAudioBuffer = (SampleIndex)(rnbo_fround(this->msToSamps(time - this->getEngine()->getCurrentTime(), this->sr)));
            
                if (this->sampleOffsetIntoNextAudioBuffer >= (SampleIndex)(this->vs))
                    this->sampleOffsetIntoNextAudioBuffer = (SampleIndex)(this->vs) - 1;
            
                if (this->sampleOffsetIntoNextAudioBuffer < 0)
                    this->sampleOffsetIntoNextAudioBuffer = 0;
            }
            
            void assign_defaults()
            {
                ip_03_value = 1;
                ip_03_impulse = 0;
                dspexpr_15_in1 = 0;
                dspexpr_15_in2 = 0;
                dspexpr_15_in3 = 0;
                dspexpr_16_in1 = 0;
                dspexpr_16_in2 = 0;
                dspexpr_16_in3 = 1.5;
                dspexpr_17_in1 = 0;
                dspexpr_17_in2 = 0;
                dspexpr_17_in3 = 1.5;
                linetilde_05_time = 0;
                linetilde_05_keepramp = 0;
                _currentTime = 0;
                audioProcessSampleCount = 0;
                sampleOffsetIntoNextAudioBuffer = 0;
                zeroBuffer = nullptr;
                dummyBuffer = nullptr;
                signals[0] = nullptr;
                signals[1] = nullptr;
                signals[2] = nullptr;
                signals[3] = nullptr;
                didAllocateSignals = 0;
                vs = 0;
                maxvs = 0;
                sr = 44100;
                invsr = 0.00002267573696;
                ip_03_lastIndex = 0;
                ip_03_lastValue = 0;
                ip_03_resetCount = 0;
                ip_03_sigbuf = nullptr;
                ip_03_setupDone = false;
                linetilde_05_currentValue = 10;
                stackprotect_count = 0;
                _voiceIndex = 0;
                _noteNumber = 0;
                isMuted = 1;
                parameterOffset = 0;
            }
            
            // member variables
            
                number ip_03_value;
                number ip_03_impulse;
                number dspexpr_15_in1;
                number dspexpr_15_in2;
                number dspexpr_15_in3;
                number dspexpr_16_in1;
                number dspexpr_16_in2;
                number dspexpr_16_in3;
                number dspexpr_17_in1;
                number dspexpr_17_in2;
                number dspexpr_17_in3;
                list linetilde_05_segments;
                number linetilde_05_time;
                number linetilde_05_keepramp;
                MillisecondTime _currentTime;
                UInt64 audioProcessSampleCount;
                SampleIndex sampleOffsetIntoNextAudioBuffer;
                signal zeroBuffer;
                signal dummyBuffer;
                SampleValue * signals[4];
                bool didAllocateSignals;
                Index vs;
                Index maxvs;
                number sr;
                number invsr;
                SampleIndex ip_03_lastIndex;
                number ip_03_lastValue;
                SampleIndex ip_03_resetCount;
                signal ip_03_sigbuf;
                bool ip_03_setupDone;
                list linetilde_05_activeRamps;
                number linetilde_05_currentValue;
                number stackprotect_count;
                Index _voiceIndex;
                Int _noteNumber;
                Index isMuted;
                ParameterIndex parameterOffset;
            
    };
    
    class RNBOSubpatcher_649 : public PatcherInterfaceImpl {
            
            friend class RNBOSubpatcher_655;
            friend class LoFiDrifter;
            
            public:
            
            RNBOSubpatcher_649()
            {
            }
            
            ~RNBOSubpatcher_649()
            {
            }
            
            virtual RNBOSubpatcher_655* getPatcher() const {
                return static_cast<RNBOSubpatcher_655 *>(_parentPatcher);
            }
            
            LoFiDrifter* getTopLevelPatcher() {
                return this->getPatcher()->getTopLevelPatcher();
            }
            
            void cancelClockEvents()
            {
                getEngine()->flushClockEvents(this, 892732297, false);
                getEngine()->flushClockEvents(this, 1329140575, false);
                getEngine()->flushClockEvents(this, -281953904, false);
            }
            
            Index voice() {
                return this->_voiceIndex;
            }
            
            number random(number low, number high) {
                number range = high - low;
                return globalrandom() * range + low;
            }
            
            inline number safediv(number num, number denom) {
                return (denom == 0.0 ? 0.0 : num / denom);
            }
            
            number maximum(number x, number y) {
                return (x < y ? y : x);
            }
            
            number safepow(number base, number exponent) {
                return fixnan(rnbo_pow(base, exponent));
            }
            
            SampleIndex currentsampletime() {
                return this->audioProcessSampleCount + this->sampleOffsetIntoNextAudioBuffer;
            }
            
            number mstosamps(MillisecondTime ms) {
                return ms * this->sr * 0.001;
            }
            
            number samplerate() const {
                return this->sr;
            }
            
            Index getNumMidiInputPorts() const {
                return 0;
            }
            
            void processMidiEvent(MillisecondTime , int , ConstByteArray , Index ) {}
            
            Index getNumMidiOutputPorts() const {
                return 0;
            }
            
            void process(
                const SampleValue * const* inputs,
                Index numInputs,
                SampleValue * const* outputs,
                Index numOutputs,
                Index n
            ) {
                RNBO_UNUSED(numInputs);
                RNBO_UNUSED(inputs);
                this->vs = n;
                this->updateTime(this->getEngine()->getCurrentTime());
                SampleValue * out1 = (numOutputs >= 1 && outputs[0] ? outputs[0] : this->dummyBuffer);
                this->noise_tilde_06_perform(this->signals[0], n);
                this->linetilde_06_perform(this->signals[1], n);
                this->noise_tilde_07_perform(this->signals[2], n);
                this->feedbackreader_01_perform(this->signals[3], n);
            
                this->cycle_tilde_01_perform(
                    this->signals[3],
                    this->cycle_tilde_01_phase_offset,
                    this->signals[4],
                    this->dummyBuffer,
                    n
                );
            
                this->sah_tilde_02_perform(
                    this->signals[0],
                    this->signals[4],
                    this->sah_tilde_02_thresh,
                    this->signals[3],
                    n
                );
            
                this->scale_tilde_02_perform(
                    this->signals[3],
                    this->scale_tilde_02_lowin,
                    this->scale_tilde_02_hiin,
                    this->scale_tilde_02_lowout,
                    this->scale_tilde_02_highout,
                    this->scale_tilde_02_pow,
                    this->signals[0],
                    n
                );
            
                this->scale_tilde_04_perform(
                    this->signals[4],
                    this->scale_tilde_04_lowin,
                    this->scale_tilde_04_hiin,
                    this->signals[0],
                    this->scale_tilde_04_highout,
                    this->scale_tilde_04_pow,
                    this->signals[3],
                    n
                );
            
                this->slide_tilde_02_perform(this->signals[3], this->signals[1], this->signals[1], out1, n);
            
                this->sah_tilde_03_perform(
                    this->signals[2],
                    this->signals[4],
                    this->sah_tilde_03_thresh,
                    this->signals[1],
                    n
                );
            
                this->scale_tilde_03_perform(
                    this->signals[1],
                    this->scale_tilde_03_lowin,
                    this->scale_tilde_03_hiin,
                    this->scale_tilde_03_lowout,
                    this->scale_tilde_03_highout,
                    this->scale_tilde_03_pow,
                    this->signals[4],
                    n
                );
            
                this->feedbackwriter_01_perform(this->signals[4], n);
                this->stackprotect_perform(n);
                this->audioProcessSampleCount += this->vs;
            }
            
            void prepareToProcess(number sampleRate, Index maxBlockSize, bool force) {
                if (this->maxvs < maxBlockSize || !this->didAllocateSignals) {
                    Index i;
            
                    for (i = 0; i < 5; i++) {
                        this->signals[i] = resizeSignal(this->signals[i], this->maxvs, maxBlockSize);
                    }
            
                    this->feedbacktilde_01_feedbackbuffer = resizeSignal(this->feedbacktilde_01_feedbackbuffer, this->maxvs, maxBlockSize);
                    this->zeroBuffer = resizeSignal(this->zeroBuffer, this->maxvs, maxBlockSize);
                    this->dummyBuffer = resizeSignal(this->dummyBuffer, this->maxvs, maxBlockSize);
                    this->didAllocateSignals = true;
                }
            
                const bool sampleRateChanged = sampleRate != this->sr;
                const bool maxvsChanged = maxBlockSize != this->maxvs;
                const bool forceDSPSetup = sampleRateChanged || maxvsChanged || force;
            
                if (sampleRateChanged || maxvsChanged) {
                    this->vs = maxBlockSize;
                    this->maxvs = maxBlockSize;
                    this->sr = sampleRate;
                    this->invsr = 1 / sampleRate;
                }
            
                this->cycle_tilde_01_dspsetup(forceDSPSetup);
            
                if (sampleRateChanged)
                    this->onSampleRateChanged(sampleRate);
            }
            
            void setProbingTarget(MessageTag id) {
                switch (id) {
                default:
                    {
                    this->setProbingIndex(-1);
                    break;
                    }
                }
            }
            
            void setProbingIndex(ProbingIndex ) {}
            
            Index getProbingChannels(MessageTag outletId) const {
                RNBO_UNUSED(outletId);
                return 0;
            }
            
            Index getIsMuted()  {
                return this->isMuted;
            }
            
            void setIsMuted(Index v)  {
                this->isMuted = v;
            }
            
            void onSampleRateChanged(double ) {}
            
            Index getPatcherSerial() const {
                return 0;
            }
            
            void getState(PatcherStateInterface& ) {}
            
            void setState() {}
            
            void getPreset(PatcherStateInterface& ) {}
            
            void setParameterValue(ParameterIndex , ParameterValue , MillisecondTime ) {}
            
            void processParameterEvent(ParameterIndex index, ParameterValue value, MillisecondTime time) {
                this->setParameterValue(index, value, time);
            }
            
            void processParameterBangEvent(ParameterIndex index, MillisecondTime time) {
                this->setParameterValue(index, this->getParameterValue(index), time);
            }
            
            void processNormalizedParameterEvent(ParameterIndex index, ParameterValue value, MillisecondTime time) {
                this->setParameterValueNormalized(index, value, time);
            }
            
            ParameterValue getParameterValue(ParameterIndex index)  {
                switch (index) {
                default:
                    {
                    return 0;
                    }
                }
            }
            
            ParameterIndex getNumSignalInParameters() const {
                return 0;
            }
            
            ParameterIndex getNumSignalOutParameters() const {
                return 0;
            }
            
            ParameterIndex getNumParameters() const {
                return 0;
            }
            
            ConstCharPointer getParameterName(ParameterIndex index) const {
                switch (index) {
                default:
                    {
                    return "bogus";
                    }
                }
            }
            
            ConstCharPointer getParameterId(ParameterIndex index) const {
                switch (index) {
                default:
                    {
                    return "bogus";
                    }
                }
            }
            
            void getParameterInfo(ParameterIndex , ParameterInfo * ) const {}
            
            void sendParameter(ParameterIndex index, bool ignoreValue) {
                this->getPatcher()->sendParameter(index + this->parameterOffset, ignoreValue);
            }
            
            void setParameterOffset(ParameterIndex offset) {
                this->parameterOffset = offset;
            }
            
            ParameterValue applyStepsToNormalizedParameterValue(ParameterValue normalizedValue, int steps) const {
                if (steps == 1) {
                    if (normalizedValue > 0) {
                        normalizedValue = 1.;
                    }
                } else {
                    ParameterValue oneStep = (number)1. / (steps - 1);
                    ParameterValue numberOfSteps = rnbo_fround(normalizedValue / oneStep * 1 / (number)1) * (number)1;
                    normalizedValue = numberOfSteps * oneStep;
                }
            
                return normalizedValue;
            }
            
            ParameterValue convertToNormalizedParameterValue(ParameterIndex index, ParameterValue value) const {
                switch (index) {
                default:
                    {
                    return value;
                    }
                }
            }
            
            ParameterValue convertFromNormalizedParameterValue(ParameterIndex index, ParameterValue value) const {
                value = (value < 0 ? 0 : (value > 1 ? 1 : value));
            
                switch (index) {
                default:
                    {
                    return value;
                    }
                }
            }
            
            ParameterValue constrainParameterValue(ParameterIndex index, ParameterValue value) const {
                switch (index) {
                default:
                    {
                    return value;
                    }
                }
            }
            
            void scheduleParamInit(ParameterIndex index, Index order) {
                this->getPatcher()->scheduleParamInit(index + this->parameterOffset, order);
            }
            
            void processClockEvent(MillisecondTime time, ClockId index, bool hasValue, ParameterValue value) {
                RNBO_UNUSED(hasValue);
                this->updateTime(time);
            
                switch (index) {
                case 892732297:
                    {
                    this->loadmess_03_startupbang_bang();
                    break;
                    }
                case 1329140575:
                    {
                    this->pipe_01_out1_set(value);
                    break;
                    }
                case -281953904:
                    {
                    this->linetilde_06_target_bang();
                    break;
                    }
                }
            }
            
            void processOutletAtCurrentTime(EngineLink* , OutletIndex , ParameterValue ) {}
            
            void processOutletEvent(
                EngineLink* sender,
                OutletIndex index,
                ParameterValue value,
                MillisecondTime time
            ) {
                this->updateTime(time);
                this->processOutletAtCurrentTime(sender, index, value);
            }
            
            void processNumMessage(MessageTag tag, MessageTag objectId, MillisecondTime time, number payload) {
                this->updateTime(time);
            
                switch (tag) {
                case TAG("listin"):
                    {
                    if (TAG("drifter/warble[2]/message_obj-36") == objectId)
                        this->message_01_listin_number_set(payload);
            
                    break;
                    }
                }
            }
            
            void processListMessage(
                MessageTag tag,
                MessageTag objectId,
                MillisecondTime time,
                const list& payload
            ) {
                this->updateTime(time);
            
                switch (tag) {
                case TAG("listin"):
                    {
                    if (TAG("drifter/warble[2]/message_obj-36") == objectId)
                        this->message_01_listin_list_set(payload);
            
                    break;
                    }
                }
            }
            
            void processBangMessage(MessageTag tag, MessageTag objectId, MillisecondTime time) {
                this->updateTime(time);
            
                switch (tag) {
                case TAG("startupbang"):
                    {
                    if (TAG("drifter/warble[2]/loadmess_obj-27") == objectId)
                        this->loadmess_03_startupbang_bang();
            
                    break;
                    }
                case TAG("listin"):
                    {
                    if (TAG("drifter/warble[2]/message_obj-36") == objectId)
                        this->message_01_listin_bang_bang();
            
                    break;
                    }
                case TAG("bangin"):
                    {
                    if (TAG("drifter/warble[2]/button_obj-41") == objectId)
                        this->button_01_bangin_bang();
            
                    break;
                    }
                }
            }
            
            MessageTagInfo resolveTag(MessageTag tag) const {
                switch (tag) {
                case TAG("listout"):
                    {
                    return "listout";
                    }
                case TAG("drifter/warble[2]/message_obj-36"):
                    {
                    return "drifter/warble[2]/message_obj-36";
                    }
                case TAG("bangout"):
                    {
                    return "bangout";
                    }
                case TAG("drifter/warble[2]/button_obj-41"):
                    {
                    return "drifter/warble[2]/button_obj-41";
                    }
                case TAG("startupbang"):
                    {
                    return "startupbang";
                    }
                case TAG("drifter/warble[2]/loadmess_obj-27"):
                    {
                    return "drifter/warble[2]/loadmess_obj-27";
                    }
                case TAG("listin"):
                    {
                    return "listin";
                    }
                case TAG("bangin"):
                    {
                    return "bangin";
                    }
                }
            
                return nullptr;
            }
            
            DataRef* getDataRef(DataRefIndex index)  {
                switch (index) {
                default:
                    {
                    return nullptr;
                    }
                }
            }
            
            DataRefIndex getNumDataRefs() const {
                return 0;
            }
            
            void fillDataRef(DataRefIndex , DataRef& ) {}
            
            void processDataViewUpdate(DataRefIndex index, MillisecondTime time) {
                this->updateTime(time);
            
                if (index == 0) {
                    this->cycle_tilde_01_buffer = new Float64Buffer(this->getPatcher()->getPatcher()->RNBODefaultSinus);
                    this->cycle_tilde_01_bufferUpdated();
                }
            }
            
            void initialize() {
                this->assign_defaults();
                this->setState();
                this->cycle_tilde_01_buffer = new Float64Buffer(this->getPatcher()->getPatcher()->RNBODefaultSinus);
            }
            
            protected:
            
            void loadmess_03_startupbang_bang() {
                this->loadmess_03_message_bang();
            }
            
            void message_01_listin_list_set(const list& v) {
                this->message_01_set_set(v);
            }
            
            void message_01_listin_number_set(number v) {
                this->message_01_set_set(v);
            }
            
            void message_01_listin_bang_bang() {
                this->message_01_trigger_bang();
            }
            
            void button_01_bangin_bang() {
                this->button_01_bangval_bang();
            }
            
            void pipe_01_out1_set(number v) {
                this->select_02_input_number_set(v);
            }
            
            void eventinlet_09_out1_bang_bang() {
                this->pipe_01_in1_bang();
                this->button_01_bangval_bang();
            }
            
            void eventinlet_09_out1_list_set(const list& v) {
                {
                    if (v->length > 1)
                        this->pipe_01_time_set(v[1]);
            
                    number converted = (v->length > 0 ? v[0] : 0);
                    this->pipe_01_in1_set(converted);
                }
            
                this->button_01_bangval_bang();
            }
            
            void linetilde_06_target_bang() {}
            
            number msToSamps(MillisecondTime ms, number sampleRate) {
                return ms * sampleRate * 0.001;
            }
            
            MillisecondTime sampsToMs(SampleIndex samps) {
                return samps * (this->invsr * 1000);
            }
            
            Index getMaxBlockSize() const {
                return this->maxvs;
            }
            
            number getSampleRate() const {
                return this->sr;
            }
            
            bool hasFixedVectorSize() const {
                return false;
            }
            
            Index getNumInputChannels() const {
                return 0;
            }
            
            Index getNumOutputChannels() const {
                return 1;
            }
            
            void initializeObjects() {
                this->noise_tilde_06_init();
                this->message_01_init();
                this->noise_tilde_07_init();
            }
            
            void sendOutlet(OutletIndex index, ParameterValue value) {
                this->getEngine()->sendOutlet(this, index, value);
            }
            
            void startup() {
                this->updateTime(this->getEngine()->getCurrentTime());
                this->getEngine()->scheduleClockEvent(this, 892732297, 0 + this->_currentTime);;
            }
            
            void allocateDataRefs() {
                this->cycle_tilde_01_buffer->requestSize(16384, 1);
                this->cycle_tilde_01_buffer->setSampleRate(this->sr);
                this->cycle_tilde_01_buffer = this->cycle_tilde_01_buffer->allocateIfNeeded();
            }
            
            void pipe_01_in1_set(number v) {
                this->pipe_01_in1 = v;
            
                this->getEngine()->scheduleClockEventWithValue(
                    this,
                    1329140575,
                    this->pipe_01_time + this->_currentTime,
                    this->pipe_01_in1
                );;
            }
            
            void linetilde_06_time_set(number v) {
                this->linetilde_06_time = v;
            }
            
            void linetilde_06_segments_set(const list& v) {
                this->linetilde_06_segments = jsCreateListCopy(v);
            
                if ((bool)(v->length)) {
                    if (v->length == 1 && this->linetilde_06_time == 0) {
                        this->linetilde_06_activeRamps->length = 0;
                        this->linetilde_06_currentValue = v[0];
                    } else {
                        auto currentTime = this->currentsampletime();
                        number lastRampValue = this->linetilde_06_currentValue;
                        number rampEnd = currentTime - this->sampleOffsetIntoNextAudioBuffer;
            
                        for (Index i = 0; i < this->linetilde_06_activeRamps->length; i += 3) {
                            rampEnd = this->linetilde_06_activeRamps[(Index)(i + 2)];
            
                            if (rampEnd > currentTime) {
                                this->linetilde_06_activeRamps[(Index)(i + 2)] = currentTime;
                                number diff = rampEnd - currentTime;
                                number valueDiff = diff * this->linetilde_06_activeRamps[(Index)(i + 1)];
                                lastRampValue = this->linetilde_06_activeRamps[(Index)i] - valueDiff;
                                this->linetilde_06_activeRamps[(Index)i] = lastRampValue;
                                this->linetilde_06_activeRamps->length = i + 3;
                                rampEnd = currentTime;
                            } else {
                                lastRampValue = this->linetilde_06_activeRamps[(Index)i];
                            }
                        }
            
                        if (rampEnd < currentTime) {
                            this->linetilde_06_activeRamps->push(lastRampValue);
                            this->linetilde_06_activeRamps->push(0);
                            this->linetilde_06_activeRamps->push(currentTime);
                        }
            
                        number lastRampEnd = currentTime;
            
                        for (Index i = 0; i < v->length; i += 2) {
                            number destinationValue = v[(Index)i];
                            number inc = 0;
                            number rampTimeInSamples;
            
                            if (v->length > i + 1) {
                                rampTimeInSamples = this->mstosamps(v[(Index)(i + 1)]);
            
                                if ((bool)(this->linetilde_06_keepramp)) {
                                    this->linetilde_06_time_set(v[(Index)(i + 1)]);
                                }
                            } else {
                                rampTimeInSamples = this->mstosamps(this->linetilde_06_time);
                            }
            
                            if (rampTimeInSamples <= 0) {
                                rampTimeInSamples = 1;
                            }
            
                            inc = (destinationValue - lastRampValue) / rampTimeInSamples;
                            lastRampEnd += rampTimeInSamples;
                            this->linetilde_06_activeRamps->push(destinationValue);
                            this->linetilde_06_activeRamps->push(inc);
                            this->linetilde_06_activeRamps->push(lastRampEnd);
                            lastRampValue = destinationValue;
                        }
                    }
                }
            }
            
            void message_01_out_set(const list& v) {
                this->linetilde_06_segments_set(v);
            }
            
            void message_01_trigger_bang() {
                this->message_01_out_set(this->message_01_set);
            }
            
            void button_01_output_bang() {
                this->message_01_trigger_bang();
            }
            
            void button_01_bangval_bang() {
                this->getEngine()->sendBangMessage(TAG("bangout"), TAG("drifter/warble[2]/button_obj-41"), this->_currentTime);;
                this->button_01_output_bang();
            }
            
            void eventinlet_09_out1_number_set(number v) {
                this->pipe_01_in1_set(v);
                this->button_01_bangval_bang();
            }
            
            void scale_tilde_02_lowout_set(number v) {
                this->scale_tilde_02_lowout = v;
            }
            
            void loadmess_03_message_bang() {
                list v = this->loadmess_03_message;
            
                {
                    number converted = (v->length > 0 ? v[0] : 0);
                    this->scale_tilde_02_lowout_set(converted);
                }
            }
            
            void message_01_set_set(const list& v) {
                this->message_01_set = jsCreateListCopy(v);
            
                this->getEngine()->sendListMessage(
                    TAG("listout"),
                    TAG("drifter/warble[2]/message_obj-36"),
                    v,
                    this->_currentTime
                );
            }
            
            void scale_tilde_03_highout_set(number v) {
                this->scale_tilde_03_highout = v;
            }
            
            void trigger_24_out1_set(number v) {
                this->scale_tilde_03_highout_set(v);
            }
            
            void trigger_24_input_bang_bang() {
                this->trigger_24_out1_set(3);
            }
            
            void scale_tilde_03_lowout_set(number v) {
                this->scale_tilde_03_lowout = v;
            }
            
            void trigger_20_out1_set(number v) {
                this->scale_tilde_03_lowout_set(v);
            }
            
            void trigger_20_input_bang_bang() {
                this->trigger_20_out1_set(1);
            }
            
            void scale_tilde_02_highout_set(number v) {
                this->scale_tilde_02_highout = v;
            }
            
            void trigger_16_out1_set(number v) {
                this->scale_tilde_02_highout_set(v);
            }
            
            void trigger_16_input_bang_bang() {
                this->trigger_16_out1_set(0.5);
            }
            
            void select_02_match1_bang() {
                this->trigger_24_input_bang_bang();
                this->trigger_20_input_bang_bang();
                this->trigger_16_input_bang_bang();
            }
            
            void trigger_25_out1_set(number v) {
                this->scale_tilde_03_highout_set(v);
            }
            
            void trigger_25_input_bang_bang() {
                this->trigger_25_out1_set(1);
            }
            
            void trigger_21_out1_set(number v) {
                this->scale_tilde_03_lowout_set(v);
            }
            
            void trigger_21_input_bang_bang() {
                this->trigger_21_out1_set(0.5);
            }
            
            void trigger_17_out1_set(number v) {
                this->scale_tilde_02_highout_set(v);
            }
            
            void trigger_17_input_bang_bang() {
                this->trigger_17_out1_set(1);
            }
            
            void select_02_match2_bang() {
                this->trigger_25_input_bang_bang();
                this->trigger_21_input_bang_bang();
                this->trigger_17_input_bang_bang();
            }
            
            void trigger_26_out1_set(number v) {
                this->scale_tilde_03_highout_set(v);
            }
            
            void trigger_26_input_bang_bang() {
                this->trigger_26_out1_set(7.3);
            }
            
            void trigger_22_out1_set(number v) {
                this->scale_tilde_03_lowout_set(v);
            }
            
            void trigger_22_input_bang_bang() {
                this->trigger_22_out1_set(3);
            }
            
            void trigger_18_out1_set(number v) {
                this->scale_tilde_02_highout_set(v);
            }
            
            void trigger_18_input_bang_bang() {
                this->trigger_18_out1_set(0.715);
            }
            
            void select_02_match3_bang() {
                this->trigger_26_input_bang_bang();
                this->trigger_22_input_bang_bang();
                this->trigger_18_input_bang_bang();
            }
            
            void trigger_27_out1_set(number v) {
                this->scale_tilde_03_highout_set(v);
            }
            
            void trigger_27_input_bang_bang() {
                this->trigger_27_out1_set(0.25);
            }
            
            void trigger_23_out1_set(number v) {
                this->scale_tilde_03_lowout_set(v);
            }
            
            void trigger_23_input_bang_bang() {
                this->trigger_23_out1_set(0.15);
            }
            
            void trigger_19_out1_set(number v) {
                this->scale_tilde_02_highout_set(v);
            }
            
            void trigger_19_input_bang_bang() {
                this->trigger_19_out1_set(1);
            }
            
            void select_02_match4_bang() {
                this->trigger_27_input_bang_bang();
                this->trigger_23_input_bang_bang();
                this->trigger_19_input_bang_bang();
            }
            
            void select_02_match5_bang() {}
            
            void select_02_match6_bang() {}
            
            void select_02_match7_bang() {}
            
            void select_02_match8_bang() {}
            
            void select_02_match9_bang() {}
            
            void select_02_nomatch_number_set(number ) {}
            
            void select_02_input_number_set(number v) {
                if (v == this->select_02_test1)
                    this->select_02_match1_bang();
                else if (v == this->select_02_test2)
                    this->select_02_match2_bang();
                else if (v == this->select_02_test3)
                    this->select_02_match3_bang();
                else if (v == this->select_02_test4)
                    this->select_02_match4_bang();
                else if (v == this->select_02_test5)
                    this->select_02_match5_bang();
                else if (v == this->select_02_test6)
                    this->select_02_match6_bang();
                else if (v == this->select_02_test7)
                    this->select_02_match7_bang();
                else if (v == this->select_02_test8)
                    this->select_02_match8_bang();
                else if (v == this->select_02_test9)
                    this->select_02_match9_bang();
                else
                    this->select_02_nomatch_number_set(v);
            }
            
            void pipe_01_in1_bang() {
                this->getEngine()->scheduleClockEventWithValue(
                    this,
                    1329140575,
                    this->pipe_01_time + this->_currentTime,
                    this->pipe_01_in1
                );;
            }
            
            void pipe_01_time_set(number v) {
                this->pipe_01_time = v;
            }
            
            void noise_tilde_06_perform(SampleValue * out1, Index n) {
                auto __noise_tilde_06_state = this->noise_tilde_06_state;
                Index i;
            
                for (i = 0; i < n; i++) {
                    out1[(Index)i] = xoshiro_next(__noise_tilde_06_state);
                }
            }
            
            void linetilde_06_perform(SampleValue * out, Index n) {
                auto __linetilde_06_time = this->linetilde_06_time;
                auto __linetilde_06_keepramp = this->linetilde_06_keepramp;
                auto __linetilde_06_currentValue = this->linetilde_06_currentValue;
                Index i = 0;
            
                if ((bool)(this->linetilde_06_activeRamps->length)) {
                    while ((bool)(this->linetilde_06_activeRamps->length) && i < n) {
                        number destinationValue = this->linetilde_06_activeRamps[0];
                        number inc = this->linetilde_06_activeRamps[1];
                        number rampTimeInSamples = this->linetilde_06_activeRamps[2] - this->audioProcessSampleCount - i;
                        number val = __linetilde_06_currentValue;
            
                        while (rampTimeInSamples > 0 && i < n) {
                            out[(Index)i] = val;
                            val += inc;
                            i++;
                            rampTimeInSamples--;
                        }
            
                        if (rampTimeInSamples <= 0) {
                            val = destinationValue;
                            this->linetilde_06_activeRamps->splice(0, 3);
            
                            if ((bool)(!(bool)(this->linetilde_06_activeRamps->length))) {
                                this->getEngine()->scheduleClockEventWithValue(
                                    this,
                                    -281953904,
                                    this->sampsToMs((SampleIndex)(this->vs)) + this->_currentTime,
                                    0
                                );;
            
                                if ((bool)(!(bool)(__linetilde_06_keepramp))) {
                                    __linetilde_06_time = 0;
                                }
                            }
                        }
            
                        __linetilde_06_currentValue = val;
                    }
                }
            
                while (i < n) {
                    out[(Index)i] = __linetilde_06_currentValue;
                    i++;
                }
            
                this->linetilde_06_currentValue = __linetilde_06_currentValue;
                this->linetilde_06_time = __linetilde_06_time;
            }
            
            void noise_tilde_07_perform(SampleValue * out1, Index n) {
                auto __noise_tilde_07_state = this->noise_tilde_07_state;
                Index i;
            
                for (i = 0; i < n; i++) {
                    out1[(Index)i] = xoshiro_next(__noise_tilde_07_state);
                }
            }
            
            void feedbackreader_01_perform(SampleValue * output, Index n) {
                auto& buffer = this->feedbacktilde_01_feedbackbuffer;
            
                for (Index i = 0; i < n; i++) {
                    output[(Index)i] = buffer[(Index)i];
                }
            }
            
            void cycle_tilde_01_perform(
                const Sample * frequency,
                number phase_offset,
                SampleValue * out1,
                SampleValue * out2,
                Index n
            ) {
                RNBO_UNUSED(phase_offset);
                auto __cycle_tilde_01_f2i = this->cycle_tilde_01_f2i;
                auto __cycle_tilde_01_buffer = this->cycle_tilde_01_buffer;
                auto __cycle_tilde_01_phasei = this->cycle_tilde_01_phasei;
                Index i;
            
                for (i = 0; i < n; i++) {
                    {
                        uint32_t uint_phase;
            
                        {
                            {
                                uint_phase = __cycle_tilde_01_phasei;
                            }
                        }
            
                        uint32_t idx = (uint32_t)(uint32_rshift(uint_phase, 18));
                        number frac = ((BinOpInt)((BinOpInt)uint_phase & (BinOpInt)262143)) * 3.81471181759574e-6;
                        number y0 = __cycle_tilde_01_buffer[(Index)idx];
                        number y1 = __cycle_tilde_01_buffer[(Index)((BinOpInt)(idx + 1) & (BinOpInt)16383)];
                        number y = y0 + frac * (y1 - y0);
            
                        {
                            uint32_t pincr = (uint32_t)(uint32_trunc(frequency[(Index)i] * __cycle_tilde_01_f2i));
                            __cycle_tilde_01_phasei = uint32_add(__cycle_tilde_01_phasei, pincr);
                        }
            
                        out1[(Index)i] = y;
                        out2[(Index)i] = uint_phase * 0.232830643653869629e-9;
                        continue;
                    }
                }
            
                this->cycle_tilde_01_phasei = __cycle_tilde_01_phasei;
            }
            
            void sah_tilde_02_perform(
                const Sample * input,
                const Sample * trig,
                number thresh,
                SampleValue * out,
                Index n
            ) {
                RNBO_UNUSED(thresh);
            
                for (Index i = 0; i < n; i++) {
                    out[(Index)i] = this->sah_tilde_02_s_next(input[(Index)i], trig[(Index)i], 0.9999);
                }
            }
            
            void scale_tilde_02_perform(
                const Sample * x,
                number lowin,
                number hiin,
                number lowout,
                number highout,
                number pow,
                SampleValue * out1,
                Index n
            ) {
                RNBO_UNUSED(pow);
                RNBO_UNUSED(hiin);
                RNBO_UNUSED(lowin);
                auto inscale = this->safediv(1., 1 - -1);
                number outdiff = highout - lowout;
                Index i;
            
                for (i = 0; i < n; i++) {
                    number value = (x[(Index)i] - -1) * inscale;
                    value = value * outdiff + lowout;
                    out1[(Index)i] = value;
                }
            }
            
            void scale_tilde_04_perform(
                const Sample * x,
                number lowin,
                number hiin,
                const Sample * lowout,
                number highout,
                number pow,
                SampleValue * out1,
                Index n
            ) {
                RNBO_UNUSED(pow);
                RNBO_UNUSED(highout);
                RNBO_UNUSED(hiin);
                RNBO_UNUSED(lowin);
                auto inscale = this->safediv(1., 1 - -1);
                Index i;
            
                for (i = 0; i < n; i++) {
                    number outdiff = 1 - lowout[(Index)i];
                    number value = (x[(Index)i] - -1) * inscale;
                    value = value * outdiff + lowout[(Index)i];
                    out1[(Index)i] = value;
                }
            }
            
            void slide_tilde_02_perform(
                const Sample * x,
                const Sample * up,
                const Sample * down,
                SampleValue * out1,
                Index n
            ) {
                auto __slide_tilde_02_prev = this->slide_tilde_02_prev;
                Index i;
            
                for (i = 0; i < n; i++) {
                    number temp = x[(Index)i] - __slide_tilde_02_prev;
                    auto iup = this->safediv(1., this->maximum(1., rnbo_abs(up[(Index)i])));
                    auto idown = this->safediv(1., this->maximum(1., rnbo_abs(down[(Index)i])));
                    __slide_tilde_02_prev = __slide_tilde_02_prev + ((x[(Index)i] > __slide_tilde_02_prev ? iup : idown)) * temp;
                    out1[(Index)i] = __slide_tilde_02_prev;
                }
            
                this->slide_tilde_02_prev = __slide_tilde_02_prev;
            }
            
            void sah_tilde_03_perform(
                const Sample * input,
                const Sample * trig,
                number thresh,
                SampleValue * out,
                Index n
            ) {
                RNBO_UNUSED(thresh);
            
                for (Index i = 0; i < n; i++) {
                    out[(Index)i] = this->sah_tilde_03_s_next(input[(Index)i], trig[(Index)i], 0.5);
                }
            }
            
            void scale_tilde_03_perform(
                const Sample * x,
                number lowin,
                number hiin,
                number lowout,
                number highout,
                number pow,
                SampleValue * out1,
                Index n
            ) {
                RNBO_UNUSED(pow);
                RNBO_UNUSED(hiin);
                RNBO_UNUSED(lowin);
                auto inscale = this->safediv(1., 1 - -1);
                number outdiff = highout - lowout;
                Index i;
            
                for (i = 0; i < n; i++) {
                    number value = (x[(Index)i] - -1) * inscale;
                    value = value * outdiff + lowout;
                    out1[(Index)i] = value;
                }
            }
            
            void feedbackwriter_01_perform(const SampleValue * input, Index n) {
                auto& buffer = this->feedbacktilde_01_feedbackbuffer;
            
                for (Index i = 0; i < n; i++) {
                    buffer[(Index)i] = input[(Index)i];
                }
            }
            
            void stackprotect_perform(Index n) {
                RNBO_UNUSED(n);
                auto __stackprotect_count = this->stackprotect_count;
                __stackprotect_count = 0;
                this->stackprotect_count = __stackprotect_count;
            }
            
            number sah_tilde_02_s_next(number x, number trig, number thresh) {
                if (this->sah_tilde_02_s_prev <= thresh && trig > thresh)
                    this->sah_tilde_02_s_value = x;
            
                this->sah_tilde_02_s_prev = trig;
                return this->sah_tilde_02_s_value;
            }
            
            void sah_tilde_02_s_reset() {
                this->sah_tilde_02_s_prev = 0.;
                this->sah_tilde_02_s_value = 0.;
            }
            
            void noise_tilde_06_init() {
                this->noise_tilde_06_reset();
            }
            
            void noise_tilde_06_reset() {
                xoshiro_reset(
                    systemticks() + this->voice() + this->random(0, 10000),
                    this->noise_tilde_06_state
                );
            }
            
            void message_01_init() {
                this->message_01_set_set({1, 500});
            }
            
            number sah_tilde_03_s_next(number x, number trig, number thresh) {
                if (this->sah_tilde_03_s_prev <= thresh && trig > thresh)
                    this->sah_tilde_03_s_value = x;
            
                this->sah_tilde_03_s_prev = trig;
                return this->sah_tilde_03_s_value;
            }
            
            void sah_tilde_03_s_reset() {
                this->sah_tilde_03_s_prev = 0.;
                this->sah_tilde_03_s_value = 0.;
            }
            
            void noise_tilde_07_init() {
                this->noise_tilde_07_reset();
            }
            
            void noise_tilde_07_reset() {
                xoshiro_reset(
                    systemticks() + this->voice() + this->random(0, 10000),
                    this->noise_tilde_07_state
                );
            }
            
            number cycle_tilde_01_ph_next(number freq, number reset) {
                {
                    {
                        if (reset >= 0.)
                            this->cycle_tilde_01_ph_currentPhase = reset;
                    }
                }
            
                number pincr = freq * this->cycle_tilde_01_ph_conv;
            
                if (this->cycle_tilde_01_ph_currentPhase < 0.)
                    this->cycle_tilde_01_ph_currentPhase = 1. + this->cycle_tilde_01_ph_currentPhase;
            
                if (this->cycle_tilde_01_ph_currentPhase > 1.)
                    this->cycle_tilde_01_ph_currentPhase = this->cycle_tilde_01_ph_currentPhase - 1.;
            
                number tmp = this->cycle_tilde_01_ph_currentPhase;
                this->cycle_tilde_01_ph_currentPhase += pincr;
                return tmp;
            }
            
            void cycle_tilde_01_ph_reset() {
                this->cycle_tilde_01_ph_currentPhase = 0;
            }
            
            void cycle_tilde_01_ph_dspsetup() {
                this->cycle_tilde_01_ph_conv = (number)1 / this->sr;
            }
            
            void cycle_tilde_01_dspsetup(bool force) {
                if ((bool)(this->cycle_tilde_01_setupDone) && (bool)(!(bool)(force)))
                    return;
            
                this->cycle_tilde_01_phasei = 0;
                this->cycle_tilde_01_f2i = (number)4294967296 / this->samplerate();
                this->cycle_tilde_01_wrap = (long)(this->cycle_tilde_01_buffer->getSize()) - 1;
                this->cycle_tilde_01_setupDone = true;
                this->cycle_tilde_01_ph_dspsetup();
            }
            
            void cycle_tilde_01_bufferUpdated() {
                this->cycle_tilde_01_wrap = (long)(this->cycle_tilde_01_buffer->getSize()) - 1;
            }
            
            bool stackprotect_check() {
                this->stackprotect_count++;
            
                if (this->stackprotect_count > 128) {
                    console->log("STACK OVERFLOW DETECTED - stopped processing branch !");
                    return true;
                }
            
                return false;
            }
            
            void updateTime(MillisecondTime time) {
                this->_currentTime = time;
                this->sampleOffsetIntoNextAudioBuffer = (SampleIndex)(rnbo_fround(this->msToSamps(time - this->getEngine()->getCurrentTime(), this->sr)));
            
                if (this->sampleOffsetIntoNextAudioBuffer >= (SampleIndex)(this->vs))
                    this->sampleOffsetIntoNextAudioBuffer = (SampleIndex)(this->vs) - 1;
            
                if (this->sampleOffsetIntoNextAudioBuffer < 0)
                    this->sampleOffsetIntoNextAudioBuffer = 0;
            }
            
            void assign_defaults()
            {
                loadmess_03_message = { 0.15 };
                sah_tilde_02_input = 0;
                sah_tilde_02_trig = -1;
                sah_tilde_02_thresh = 0.9999;
                slide_tilde_02_x = 0;
                slide_tilde_02_up = 0;
                slide_tilde_02_down = 0;
                scale_tilde_02_x = 0;
                scale_tilde_02_lowin = -1;
                scale_tilde_02_hiin = 1;
                scale_tilde_02_lowout = 0;
                scale_tilde_02_highout = 1;
                scale_tilde_02_pow = 1;
                linetilde_06_time = 0;
                linetilde_06_keepramp = 0;
                sah_tilde_03_input = 0;
                sah_tilde_03_trig = -1;
                sah_tilde_03_thresh = 0.5;
                scale_tilde_03_x = 0;
                scale_tilde_03_lowin = -1;
                scale_tilde_03_hiin = 1;
                scale_tilde_03_lowout = 0.5;
                scale_tilde_03_highout = 10;
                scale_tilde_03_pow = 1;
                scale_tilde_04_x = 0;
                scale_tilde_04_lowin = -1;
                scale_tilde_04_hiin = 1;
                scale_tilde_04_lowout = 0;
                scale_tilde_04_highout = 1;
                scale_tilde_04_pow = 1;
                cycle_tilde_01_frequency = 0.5;
                cycle_tilde_01_phase_offset = 0;
                pipe_01_in1 = 0;
                pipe_01_time = 1;
                select_02_test1 = 0;
                select_02_test2 = 1;
                select_02_test3 = 2;
                select_02_test4 = 3;
                select_02_test5 = 4;
                select_02_test6 = 5;
                select_02_test7 = 6;
                select_02_test8 = 7;
                select_02_test9 = 8;
                _currentTime = 0;
                audioProcessSampleCount = 0;
                sampleOffsetIntoNextAudioBuffer = 0;
                zeroBuffer = nullptr;
                dummyBuffer = nullptr;
                signals[0] = nullptr;
                signals[1] = nullptr;
                signals[2] = nullptr;
                signals[3] = nullptr;
                signals[4] = nullptr;
                didAllocateSignals = 0;
                vs = 0;
                maxvs = 0;
                sr = 44100;
                invsr = 0.00002267573696;
                sah_tilde_02_s_prev = 0;
                sah_tilde_02_s_value = 0;
                slide_tilde_02_prev = 0;
                linetilde_06_currentValue = 0;
                sah_tilde_03_s_prev = 0;
                sah_tilde_03_s_value = 0;
                feedbacktilde_01_feedbackbuffer = nullptr;
                cycle_tilde_01_wrap = 0;
                cycle_tilde_01_ph_currentPhase = 0;
                cycle_tilde_01_ph_conv = 0;
                cycle_tilde_01_setupDone = false;
                stackprotect_count = 0;
                _voiceIndex = 0;
                _noteNumber = 0;
                isMuted = 1;
                parameterOffset = 0;
            }
            
            // member variables
            
                list loadmess_03_message;
                number sah_tilde_02_input;
                number sah_tilde_02_trig;
                number sah_tilde_02_thresh;
                number slide_tilde_02_x;
                number slide_tilde_02_up;
                number slide_tilde_02_down;
                number scale_tilde_02_x;
                number scale_tilde_02_lowin;
                number scale_tilde_02_hiin;
                number scale_tilde_02_lowout;
                number scale_tilde_02_highout;
                number scale_tilde_02_pow;
                list message_01_set;
                list linetilde_06_segments;
                number linetilde_06_time;
                number linetilde_06_keepramp;
                number sah_tilde_03_input;
                number sah_tilde_03_trig;
                number sah_tilde_03_thresh;
                number scale_tilde_03_x;
                number scale_tilde_03_lowin;
                number scale_tilde_03_hiin;
                number scale_tilde_03_lowout;
                number scale_tilde_03_highout;
                number scale_tilde_03_pow;
                number scale_tilde_04_x;
                number scale_tilde_04_lowin;
                number scale_tilde_04_hiin;
                number scale_tilde_04_lowout;
                number scale_tilde_04_highout;
                number scale_tilde_04_pow;
                number cycle_tilde_01_frequency;
                number cycle_tilde_01_phase_offset;
                number pipe_01_in1;
                number pipe_01_time;
                number select_02_test1;
                number select_02_test2;
                number select_02_test3;
                number select_02_test4;
                number select_02_test5;
                number select_02_test6;
                number select_02_test7;
                number select_02_test8;
                number select_02_test9;
                MillisecondTime _currentTime;
                UInt64 audioProcessSampleCount;
                SampleIndex sampleOffsetIntoNextAudioBuffer;
                signal zeroBuffer;
                signal dummyBuffer;
                SampleValue * signals[5];
                bool didAllocateSignals;
                Index vs;
                Index maxvs;
                number sr;
                number invsr;
                number sah_tilde_02_s_prev;
                number sah_tilde_02_s_value;
                UInt noise_tilde_06_state[4] = { };
                number slide_tilde_02_prev;
                list linetilde_06_activeRamps;
                number linetilde_06_currentValue;
                number sah_tilde_03_s_prev;
                number sah_tilde_03_s_value;
                UInt noise_tilde_07_state[4] = { };
                signal feedbacktilde_01_feedbackbuffer;
                Float64BufferRef cycle_tilde_01_buffer;
                long cycle_tilde_01_wrap;
                uint32_t cycle_tilde_01_phasei;
                SampleValue cycle_tilde_01_f2i;
                number cycle_tilde_01_ph_currentPhase;
                number cycle_tilde_01_ph_conv;
                bool cycle_tilde_01_setupDone;
                number stackprotect_count;
                Index _voiceIndex;
                Int _noteNumber;
                Index isMuted;
                ParameterIndex parameterOffset;
            
    };
    
    class RNBOSubpatcher_650 : public PatcherInterfaceImpl {
            
            friend class RNBOSubpatcher_655;
            friend class LoFiDrifter;
            
            public:
            
            RNBOSubpatcher_650()
            {
            }
            
            ~RNBOSubpatcher_650()
            {
            }
            
            virtual RNBOSubpatcher_655* getPatcher() const {
                return static_cast<RNBOSubpatcher_655 *>(_parentPatcher);
            }
            
            LoFiDrifter* getTopLevelPatcher() {
                return this->getPatcher()->getTopLevelPatcher();
            }
            
            void cancelClockEvents()
            {
                getEngine()->flushClockEvents(this, -281953904, false);
            }
            
            SampleIndex currentsampletime() {
                return this->audioProcessSampleCount + this->sampleOffsetIntoNextAudioBuffer;
            }
            
            number mstosamps(MillisecondTime ms) {
                return ms * this->sr * 0.001;
            }
            
            Index getNumMidiInputPorts() const {
                return 0;
            }
            
            void processMidiEvent(MillisecondTime , int , ConstByteArray , Index ) {}
            
            Index getNumMidiOutputPorts() const {
                return 0;
            }
            
            void process(
                const SampleValue * const* inputs,
                Index numInputs,
                SampleValue * const* outputs,
                Index numOutputs,
                Index n
            ) {
                this->vs = n;
                this->updateTime(this->getEngine()->getCurrentTime());
                SampleValue * out1 = (numOutputs >= 1 && outputs[0] ? outputs[0] : this->dummyBuffer);
                const SampleValue * in1 = (numInputs >= 1 && inputs[0] ? inputs[0] : this->zeroBuffer);
                this->ip_04_perform(this->signals[0], n);
                this->dspexpr_20_perform(in1, this->dspexpr_20_in2, this->dspexpr_20_in3, this->signals[1], n);
                this->linetilde_07_perform(this->signals[2], n);
                this->dspexpr_18_perform(this->signals[0], this->signals[1], this->signals[2], this->signals[3], n);
                this->dspexpr_19_perform(this->signals[3], this->dspexpr_19_in2, this->dspexpr_19_in3, out1, n);
                this->stackprotect_perform(n);
                this->audioProcessSampleCount += this->vs;
            }
            
            void prepareToProcess(number sampleRate, Index maxBlockSize, bool force) {
                if (this->maxvs < maxBlockSize || !this->didAllocateSignals) {
                    Index i;
            
                    for (i = 0; i < 4; i++) {
                        this->signals[i] = resizeSignal(this->signals[i], this->maxvs, maxBlockSize);
                    }
            
                    this->ip_04_sigbuf = resizeSignal(this->ip_04_sigbuf, this->maxvs, maxBlockSize);
                    this->zeroBuffer = resizeSignal(this->zeroBuffer, this->maxvs, maxBlockSize);
                    this->dummyBuffer = resizeSignal(this->dummyBuffer, this->maxvs, maxBlockSize);
                    this->didAllocateSignals = true;
                }
            
                const bool sampleRateChanged = sampleRate != this->sr;
                const bool maxvsChanged = maxBlockSize != this->maxvs;
                const bool forceDSPSetup = sampleRateChanged || maxvsChanged || force;
            
                if (sampleRateChanged || maxvsChanged) {
                    this->vs = maxBlockSize;
                    this->maxvs = maxBlockSize;
                    this->sr = sampleRate;
                    this->invsr = 1 / sampleRate;
                }
            
                this->ip_04_dspsetup(forceDSPSetup);
            
                if (sampleRateChanged)
                    this->onSampleRateChanged(sampleRate);
            }
            
            void setProbingTarget(MessageTag id) {
                switch (id) {
                default:
                    {
                    this->setProbingIndex(-1);
                    break;
                    }
                }
            }
            
            void setProbingIndex(ProbingIndex ) {}
            
            Index getProbingChannels(MessageTag outletId) const {
                RNBO_UNUSED(outletId);
                return 0;
            }
            
            Index getIsMuted()  {
                return this->isMuted;
            }
            
            void setIsMuted(Index v)  {
                this->isMuted = v;
            }
            
            void onSampleRateChanged(double ) {}
            
            Index getPatcherSerial() const {
                return 0;
            }
            
            void getState(PatcherStateInterface& ) {}
            
            void setState() {}
            
            void getPreset(PatcherStateInterface& ) {}
            
            void setParameterValue(ParameterIndex , ParameterValue , MillisecondTime ) {}
            
            void processParameterEvent(ParameterIndex index, ParameterValue value, MillisecondTime time) {
                this->setParameterValue(index, value, time);
            }
            
            void processParameterBangEvent(ParameterIndex index, MillisecondTime time) {
                this->setParameterValue(index, this->getParameterValue(index), time);
            }
            
            void processNormalizedParameterEvent(ParameterIndex index, ParameterValue value, MillisecondTime time) {
                this->setParameterValueNormalized(index, value, time);
            }
            
            ParameterValue getParameterValue(ParameterIndex index)  {
                switch (index) {
                default:
                    {
                    return 0;
                    }
                }
            }
            
            ParameterIndex getNumSignalInParameters() const {
                return 0;
            }
            
            ParameterIndex getNumSignalOutParameters() const {
                return 0;
            }
            
            ParameterIndex getNumParameters() const {
                return 0;
            }
            
            ConstCharPointer getParameterName(ParameterIndex index) const {
                switch (index) {
                default:
                    {
                    return "bogus";
                    }
                }
            }
            
            ConstCharPointer getParameterId(ParameterIndex index) const {
                switch (index) {
                default:
                    {
                    return "bogus";
                    }
                }
            }
            
            void getParameterInfo(ParameterIndex , ParameterInfo * ) const {}
            
            void sendParameter(ParameterIndex index, bool ignoreValue) {
                this->getPatcher()->sendParameter(index + this->parameterOffset, ignoreValue);
            }
            
            void setParameterOffset(ParameterIndex offset) {
                this->parameterOffset = offset;
            }
            
            ParameterValue applyStepsToNormalizedParameterValue(ParameterValue normalizedValue, int steps) const {
                if (steps == 1) {
                    if (normalizedValue > 0) {
                        normalizedValue = 1.;
                    }
                } else {
                    ParameterValue oneStep = (number)1. / (steps - 1);
                    ParameterValue numberOfSteps = rnbo_fround(normalizedValue / oneStep * 1 / (number)1) * (number)1;
                    normalizedValue = numberOfSteps * oneStep;
                }
            
                return normalizedValue;
            }
            
            ParameterValue convertToNormalizedParameterValue(ParameterIndex index, ParameterValue value) const {
                switch (index) {
                default:
                    {
                    return value;
                    }
                }
            }
            
            ParameterValue convertFromNormalizedParameterValue(ParameterIndex index, ParameterValue value) const {
                value = (value < 0 ? 0 : (value > 1 ? 1 : value));
            
                switch (index) {
                default:
                    {
                    return value;
                    }
                }
            }
            
            ParameterValue constrainParameterValue(ParameterIndex index, ParameterValue value) const {
                switch (index) {
                default:
                    {
                    return value;
                    }
                }
            }
            
            void scheduleParamInit(ParameterIndex index, Index order) {
                this->getPatcher()->scheduleParamInit(index + this->parameterOffset, order);
            }
            
            void processClockEvent(MillisecondTime time, ClockId index, bool hasValue, ParameterValue value) {
                RNBO_UNUSED(value);
                RNBO_UNUSED(hasValue);
                this->updateTime(time);
            
                switch (index) {
                case -281953904:
                    {
                    this->linetilde_07_target_bang();
                    break;
                    }
                }
            }
            
            void processOutletAtCurrentTime(EngineLink* , OutletIndex , ParameterValue ) {}
            
            void processOutletEvent(
                EngineLink* sender,
                OutletIndex index,
                ParameterValue value,
                MillisecondTime time
            ) {
                this->updateTime(time);
                this->processOutletAtCurrentTime(sender, index, value);
            }
            
            void processNumMessage(MessageTag , MessageTag , MillisecondTime , number ) {}
            
            void processListMessage(MessageTag , MessageTag , MillisecondTime , const list& ) {}
            
            void processBangMessage(MessageTag , MessageTag , MillisecondTime ) {}
            
            MessageTagInfo resolveTag(MessageTag tag) const {
                switch (tag) {
            
                }
            
                return nullptr;
            }
            
            DataRef* getDataRef(DataRefIndex index)  {
                switch (index) {
                default:
                    {
                    return nullptr;
                    }
                }
            }
            
            DataRefIndex getNumDataRefs() const {
                return 0;
            }
            
            void fillDataRef(DataRefIndex , DataRef& ) {}
            
            void processDataViewUpdate(DataRefIndex , MillisecondTime ) {}
            
            void initialize() {
                this->assign_defaults();
                this->setState();
            }
            
            protected:
            
            void eventinlet_10_out1_bang_bang() {
                this->linetilde_07_segments_bang();
            }
            
            void eventinlet_10_out1_list_set(const list& v) {
                this->linetilde_07_segments_set(v);
            }
            
            void linetilde_07_target_bang() {}
            
            number msToSamps(MillisecondTime ms, number sampleRate) {
                return ms * sampleRate * 0.001;
            }
            
            MillisecondTime sampsToMs(SampleIndex samps) {
                return samps * (this->invsr * 1000);
            }
            
            Index getMaxBlockSize() const {
                return this->maxvs;
            }
            
            number getSampleRate() const {
                return this->sr;
            }
            
            bool hasFixedVectorSize() const {
                return false;
            }
            
            Index getNumInputChannels() const {
                return 1;
            }
            
            Index getNumOutputChannels() const {
                return 1;
            }
            
            void initializeObjects() {
                this->ip_04_init();
            }
            
            void sendOutlet(OutletIndex index, ParameterValue value) {
                this->getEngine()->sendOutlet(this, index, value);
            }
            
            void startup() {}
            
            void allocateDataRefs() {}
            
            void linetilde_07_time_set(number v) {
                this->linetilde_07_time = v;
            }
            
            void linetilde_07_segments_set(const list& v) {
                this->linetilde_07_segments = jsCreateListCopy(v);
            
                if ((bool)(v->length)) {
                    if (v->length == 1 && this->linetilde_07_time == 0) {
                        this->linetilde_07_activeRamps->length = 0;
                        this->linetilde_07_currentValue = v[0];
                    } else {
                        auto currentTime = this->currentsampletime();
                        number lastRampValue = this->linetilde_07_currentValue;
                        number rampEnd = currentTime - this->sampleOffsetIntoNextAudioBuffer;
            
                        for (Index i = 0; i < this->linetilde_07_activeRamps->length; i += 3) {
                            rampEnd = this->linetilde_07_activeRamps[(Index)(i + 2)];
            
                            if (rampEnd > currentTime) {
                                this->linetilde_07_activeRamps[(Index)(i + 2)] = currentTime;
                                number diff = rampEnd - currentTime;
                                number valueDiff = diff * this->linetilde_07_activeRamps[(Index)(i + 1)];
                                lastRampValue = this->linetilde_07_activeRamps[(Index)i] - valueDiff;
                                this->linetilde_07_activeRamps[(Index)i] = lastRampValue;
                                this->linetilde_07_activeRamps->length = i + 3;
                                rampEnd = currentTime;
                            } else {
                                lastRampValue = this->linetilde_07_activeRamps[(Index)i];
                            }
                        }
            
                        if (rampEnd < currentTime) {
                            this->linetilde_07_activeRamps->push(lastRampValue);
                            this->linetilde_07_activeRamps->push(0);
                            this->linetilde_07_activeRamps->push(currentTime);
                        }
            
                        number lastRampEnd = currentTime;
            
                        for (Index i = 0; i < v->length; i += 2) {
                            number destinationValue = v[(Index)i];
                            number inc = 0;
                            number rampTimeInSamples;
            
                            if (v->length > i + 1) {
                                rampTimeInSamples = this->mstosamps(v[(Index)(i + 1)]);
            
                                if ((bool)(this->linetilde_07_keepramp)) {
                                    this->linetilde_07_time_set(v[(Index)(i + 1)]);
                                }
                            } else {
                                rampTimeInSamples = this->mstosamps(this->linetilde_07_time);
                            }
            
                            if (rampTimeInSamples <= 0) {
                                rampTimeInSamples = 1;
                            }
            
                            inc = (destinationValue - lastRampValue) / rampTimeInSamples;
                            lastRampEnd += rampTimeInSamples;
                            this->linetilde_07_activeRamps->push(destinationValue);
                            this->linetilde_07_activeRamps->push(inc);
                            this->linetilde_07_activeRamps->push(lastRampEnd);
                            lastRampValue = destinationValue;
                        }
                    }
                }
            }
            
            void eventinlet_10_out1_number_set(number v) {
                {
                    list converted = {v};
                    this->linetilde_07_segments_set(converted);
                }
            }
            
            void linetilde_07_segments_bang() {
                list v = this->linetilde_07_segments;
            
                if ((bool)(v->length)) {
                    if (v->length == 1 && this->linetilde_07_time == 0) {
                        this->linetilde_07_activeRamps->length = 0;
                        this->linetilde_07_currentValue = v[0];
                    } else {
                        auto currentTime = this->currentsampletime();
                        number lastRampValue = this->linetilde_07_currentValue;
                        number rampEnd = currentTime - this->sampleOffsetIntoNextAudioBuffer;
            
                        for (Index i = 0; i < this->linetilde_07_activeRamps->length; i += 3) {
                            rampEnd = this->linetilde_07_activeRamps[(Index)(i + 2)];
            
                            if (rampEnd > currentTime) {
                                this->linetilde_07_activeRamps[(Index)(i + 2)] = currentTime;
                                number diff = rampEnd - currentTime;
                                number valueDiff = diff * this->linetilde_07_activeRamps[(Index)(i + 1)];
                                lastRampValue = this->linetilde_07_activeRamps[(Index)i] - valueDiff;
                                this->linetilde_07_activeRamps[(Index)i] = lastRampValue;
                                this->linetilde_07_activeRamps->length = i + 3;
                                rampEnd = currentTime;
                            } else {
                                lastRampValue = this->linetilde_07_activeRamps[(Index)i];
                            }
                        }
            
                        if (rampEnd < currentTime) {
                            this->linetilde_07_activeRamps->push(lastRampValue);
                            this->linetilde_07_activeRamps->push(0);
                            this->linetilde_07_activeRamps->push(currentTime);
                        }
            
                        number lastRampEnd = currentTime;
            
                        for (Index i = 0; i < v->length; i += 2) {
                            number destinationValue = v[(Index)i];
                            number inc = 0;
                            number rampTimeInSamples;
            
                            if (v->length > i + 1) {
                                rampTimeInSamples = this->mstosamps(v[(Index)(i + 1)]);
            
                                if ((bool)(this->linetilde_07_keepramp)) {
                                    this->linetilde_07_time_set(v[(Index)(i + 1)]);
                                }
                            } else {
                                rampTimeInSamples = this->mstosamps(this->linetilde_07_time);
                            }
            
                            if (rampTimeInSamples <= 0) {
                                rampTimeInSamples = 1;
                            }
            
                            inc = (destinationValue - lastRampValue) / rampTimeInSamples;
                            lastRampEnd += rampTimeInSamples;
                            this->linetilde_07_activeRamps->push(destinationValue);
                            this->linetilde_07_activeRamps->push(inc);
                            this->linetilde_07_activeRamps->push(lastRampEnd);
                            lastRampValue = destinationValue;
                        }
                    }
                }
            }
            
            void ip_04_perform(SampleValue * out, Index n) {
                auto __ip_04_lastValue = this->ip_04_lastValue;
                auto __ip_04_lastIndex = this->ip_04_lastIndex;
            
                for (Index i = 0; i < n; i++) {
                    out[(Index)i] = ((SampleIndex)(i) >= __ip_04_lastIndex ? __ip_04_lastValue : this->ip_04_sigbuf[(Index)i]);
                }
            
                __ip_04_lastIndex = 0;
                this->ip_04_lastIndex = __ip_04_lastIndex;
            }
            
            void dspexpr_20_perform(const Sample * in1, number in2, number in3, SampleValue * out1, Index n) {
                RNBO_UNUSED(in3);
                RNBO_UNUSED(in2);
                Index i;
            
                for (i = 0; i < n; i++) {
                    out1[(Index)i] = (in1[(Index)i] > 1.5 ? 1.5 : (in1[(Index)i] < 0 ? 0 : in1[(Index)i]));//#map:_###_obj_###_:1
                }
            }
            
            void linetilde_07_perform(SampleValue * out, Index n) {
                auto __linetilde_07_time = this->linetilde_07_time;
                auto __linetilde_07_keepramp = this->linetilde_07_keepramp;
                auto __linetilde_07_currentValue = this->linetilde_07_currentValue;
                Index i = 0;
            
                if ((bool)(this->linetilde_07_activeRamps->length)) {
                    while ((bool)(this->linetilde_07_activeRamps->length) && i < n) {
                        number destinationValue = this->linetilde_07_activeRamps[0];
                        number inc = this->linetilde_07_activeRamps[1];
                        number rampTimeInSamples = this->linetilde_07_activeRamps[2] - this->audioProcessSampleCount - i;
                        number val = __linetilde_07_currentValue;
            
                        while (rampTimeInSamples > 0 && i < n) {
                            out[(Index)i] = val;
                            val += inc;
                            i++;
                            rampTimeInSamples--;
                        }
            
                        if (rampTimeInSamples <= 0) {
                            val = destinationValue;
                            this->linetilde_07_activeRamps->splice(0, 3);
            
                            if ((bool)(!(bool)(this->linetilde_07_activeRamps->length))) {
                                this->getEngine()->scheduleClockEventWithValue(
                                    this,
                                    -281953904,
                                    this->sampsToMs((SampleIndex)(this->vs)) + this->_currentTime,
                                    0
                                );;
            
                                if ((bool)(!(bool)(__linetilde_07_keepramp))) {
                                    __linetilde_07_time = 0;
                                }
                            }
                        }
            
                        __linetilde_07_currentValue = val;
                    }
                }
            
                while (i < n) {
                    out[(Index)i] = __linetilde_07_currentValue;
                    i++;
                }
            
                this->linetilde_07_currentValue = __linetilde_07_currentValue;
                this->linetilde_07_time = __linetilde_07_time;
            }
            
            void dspexpr_18_perform(
                const Sample * in1,
                const Sample * in2,
                const Sample * in3,
                SampleValue * out1,
                Index n
            ) {
                Index i;
            
                for (i = 0; i < n; i++) {
                    out1[(Index)i] = in1[(Index)i] + in3[(Index)i] * (in2[(Index)i] - in1[(Index)i]);//#map:_###_obj_###_:1
                }
            }
            
            void dspexpr_19_perform(const Sample * in1, number in2, number in3, SampleValue * out1, Index n) {
                RNBO_UNUSED(in3);
                RNBO_UNUSED(in2);
                Index i;
            
                for (i = 0; i < n; i++) {
                    out1[(Index)i] = (in1[(Index)i] > 1.5 ? 1.5 : (in1[(Index)i] < 0 ? 0 : in1[(Index)i]));//#map:_###_obj_###_:1
                }
            }
            
            void stackprotect_perform(Index n) {
                RNBO_UNUSED(n);
                auto __stackprotect_count = this->stackprotect_count;
                __stackprotect_count = 0;
                this->stackprotect_count = __stackprotect_count;
            }
            
            void ip_04_init() {
                this->ip_04_lastValue = this->ip_04_value;
            }
            
            void ip_04_dspsetup(bool force) {
                if ((bool)(this->ip_04_setupDone) && (bool)(!(bool)(force)))
                    return;
            
                this->ip_04_lastIndex = 0;
                this->ip_04_setupDone = true;
            }
            
            bool stackprotect_check() {
                this->stackprotect_count++;
            
                if (this->stackprotect_count > 128) {
                    console->log("STACK OVERFLOW DETECTED - stopped processing branch !");
                    return true;
                }
            
                return false;
            }
            
            void updateTime(MillisecondTime time) {
                this->_currentTime = time;
                this->sampleOffsetIntoNextAudioBuffer = (SampleIndex)(rnbo_fround(this->msToSamps(time - this->getEngine()->getCurrentTime(), this->sr)));
            
                if (this->sampleOffsetIntoNextAudioBuffer >= (SampleIndex)(this->vs))
                    this->sampleOffsetIntoNextAudioBuffer = (SampleIndex)(this->vs) - 1;
            
                if (this->sampleOffsetIntoNextAudioBuffer < 0)
                    this->sampleOffsetIntoNextAudioBuffer = 0;
            }
            
            void assign_defaults()
            {
                ip_04_value = 1;
                ip_04_impulse = 0;
                dspexpr_18_in1 = 0;
                dspexpr_18_in2 = 0;
                dspexpr_18_in3 = 0;
                dspexpr_19_in1 = 0;
                dspexpr_19_in2 = 0;
                dspexpr_19_in3 = 1.5;
                dspexpr_20_in1 = 0;
                dspexpr_20_in2 = 0;
                dspexpr_20_in3 = 1.5;
                linetilde_07_time = 0;
                linetilde_07_keepramp = 0;
                _currentTime = 0;
                audioProcessSampleCount = 0;
                sampleOffsetIntoNextAudioBuffer = 0;
                zeroBuffer = nullptr;
                dummyBuffer = nullptr;
                signals[0] = nullptr;
                signals[1] = nullptr;
                signals[2] = nullptr;
                signals[3] = nullptr;
                didAllocateSignals = 0;
                vs = 0;
                maxvs = 0;
                sr = 44100;
                invsr = 0.00002267573696;
                ip_04_lastIndex = 0;
                ip_04_lastValue = 0;
                ip_04_resetCount = 0;
                ip_04_sigbuf = nullptr;
                ip_04_setupDone = false;
                linetilde_07_currentValue = 10;
                stackprotect_count = 0;
                _voiceIndex = 0;
                _noteNumber = 0;
                isMuted = 1;
                parameterOffset = 0;
            }
            
            // member variables
            
                number ip_04_value;
                number ip_04_impulse;
                number dspexpr_18_in1;
                number dspexpr_18_in2;
                number dspexpr_18_in3;
                number dspexpr_19_in1;
                number dspexpr_19_in2;
                number dspexpr_19_in3;
                number dspexpr_20_in1;
                number dspexpr_20_in2;
                number dspexpr_20_in3;
                list linetilde_07_segments;
                number linetilde_07_time;
                number linetilde_07_keepramp;
                MillisecondTime _currentTime;
                UInt64 audioProcessSampleCount;
                SampleIndex sampleOffsetIntoNextAudioBuffer;
                signal zeroBuffer;
                signal dummyBuffer;
                SampleValue * signals[4];
                bool didAllocateSignals;
                Index vs;
                Index maxvs;
                number sr;
                number invsr;
                SampleIndex ip_04_lastIndex;
                number ip_04_lastValue;
                SampleIndex ip_04_resetCount;
                signal ip_04_sigbuf;
                bool ip_04_setupDone;
                list linetilde_07_activeRamps;
                number linetilde_07_currentValue;
                number stackprotect_count;
                Index _voiceIndex;
                Int _noteNumber;
                Index isMuted;
                ParameterIndex parameterOffset;
            
    };
    
    class RNBOSubpatcher_651 : public PatcherInterfaceImpl {
            
            friend class RNBOSubpatcher_655;
            friend class LoFiDrifter;
            
            public:
            
            class RNBOSubpatcher_635 : public PatcherInterfaceImpl {
                        
                        friend class RNBOSubpatcher_651;
                        friend class LoFiDrifter;
                        
                        public:
                        
                        RNBOSubpatcher_635()
                        {
                        }
                        
                        ~RNBOSubpatcher_635()
                        {
                        }
                        
                        virtual RNBOSubpatcher_651* getPatcher() const {
                            return static_cast<RNBOSubpatcher_651 *>(_parentPatcher);
                        }
                        
                        LoFiDrifter* getTopLevelPatcher() {
                            return this->getPatcher()->getTopLevelPatcher();
                        }
                        
                        void cancelClockEvents()
                        {
                        }
                        
                        Index voice() {
                            return this->_voiceIndex;
                        }
                        
                        number random(number low, number high) {
                            number range = high - low;
                            return globalrandom() * range + low;
                        }
                        
                        inline number safediv(number num, number denom) {
                            return (denom == 0.0 ? 0.0 : num / denom);
                        }
                        
                        number safepow(number base, number exponent) {
                            return fixnan(rnbo_pow(base, exponent));
                        }
                        
                        number scale(
                            number x,
                            number lowin,
                            number hiin,
                            number lowout,
                            number highout,
                            number pow
                        ) {
                            auto inscale = this->safediv(1., hiin - lowin);
                            number outdiff = highout - lowout;
                            number value = (x - lowin) * inscale;
                        
                            if (pow != 1) {
                                if (value > 0)
                                    value = this->safepow(value, pow);
                                else
                                    value = -this->safepow(-value, pow);
                            }
                        
                            value = value * outdiff + lowout;
                            return value;
                        }
                        
                        Index getNumMidiInputPorts() const {
                            return 0;
                        }
                        
                        void processMidiEvent(MillisecondTime , int , ConstByteArray , Index ) {}
                        
                        Index getNumMidiOutputPorts() const {
                            return 0;
                        }
                        
                        void process(
                            const SampleValue * const* inputs,
                            Index numInputs,
                            SampleValue * const* outputs,
                            Index numOutputs,
                            Index n
                        ) {
                            RNBO_UNUSED(numOutputs);
                            RNBO_UNUSED(outputs);
                            RNBO_UNUSED(numInputs);
                            RNBO_UNUSED(inputs);
                            this->vs = n;
                            this->updateTime(this->getEngine()->getCurrentTime());
                            this->stackprotect_perform(n);
                            this->audioProcessSampleCount += this->vs;
                        }
                        
                        void prepareToProcess(number sampleRate, Index maxBlockSize, bool force) {
                            if (this->maxvs < maxBlockSize || !this->didAllocateSignals) {
                                this->zeroBuffer = resizeSignal(this->zeroBuffer, this->maxvs, maxBlockSize);
                                this->dummyBuffer = resizeSignal(this->dummyBuffer, this->maxvs, maxBlockSize);
                                this->didAllocateSignals = true;
                            }
                        
                            const bool sampleRateChanged = sampleRate != this->sr;
                            const bool maxvsChanged = maxBlockSize != this->maxvs;
                            const bool forceDSPSetup = sampleRateChanged || maxvsChanged || force;
                        
                            if (sampleRateChanged || maxvsChanged) {
                                this->vs = maxBlockSize;
                                this->maxvs = maxBlockSize;
                                this->sr = sampleRate;
                                this->invsr = 1 / sampleRate;
                            }
                        
                            RNBO_UNUSED(forceDSPSetup);
                        
                            if (sampleRateChanged)
                                this->onSampleRateChanged(sampleRate);
                        }
                        
                        void setProbingTarget(MessageTag id) {
                            switch (id) {
                            default:
                                {
                                this->setProbingIndex(-1);
                                break;
                                }
                            }
                        }
                        
                        void setProbingIndex(ProbingIndex ) {}
                        
                        Index getProbingChannels(MessageTag outletId) const {
                            RNBO_UNUSED(outletId);
                            return 0;
                        }
                        
                        Index getIsMuted()  {
                            return this->isMuted;
                        }
                        
                        void setIsMuted(Index v)  {
                            this->isMuted = v;
                        }
                        
                        void onSampleRateChanged(double ) {}
                        
                        Index getPatcherSerial() const {
                            return 0;
                        }
                        
                        void getState(PatcherStateInterface& ) {}
                        
                        void setState() {}
                        
                        void getPreset(PatcherStateInterface& ) {}
                        
                        void setParameterValue(ParameterIndex , ParameterValue , MillisecondTime ) {}
                        
                        void processParameterEvent(ParameterIndex index, ParameterValue value, MillisecondTime time) {
                            this->setParameterValue(index, value, time);
                        }
                        
                        void processParameterBangEvent(ParameterIndex index, MillisecondTime time) {
                            this->setParameterValue(index, this->getParameterValue(index), time);
                        }
                        
                        void processNormalizedParameterEvent(ParameterIndex index, ParameterValue value, MillisecondTime time) {
                            this->setParameterValueNormalized(index, value, time);
                        }
                        
                        ParameterValue getParameterValue(ParameterIndex index)  {
                            switch (index) {
                            default:
                                {
                                return 0;
                                }
                            }
                        }
                        
                        ParameterIndex getNumSignalInParameters() const {
                            return 0;
                        }
                        
                        ParameterIndex getNumSignalOutParameters() const {
                            return 0;
                        }
                        
                        ParameterIndex getNumParameters() const {
                            return 0;
                        }
                        
                        ConstCharPointer getParameterName(ParameterIndex index) const {
                            switch (index) {
                            default:
                                {
                                return "bogus";
                                }
                            }
                        }
                        
                        ConstCharPointer getParameterId(ParameterIndex index) const {
                            switch (index) {
                            default:
                                {
                                return "bogus";
                                }
                            }
                        }
                        
                        void getParameterInfo(ParameterIndex , ParameterInfo * ) const {}
                        
                        void sendParameter(ParameterIndex index, bool ignoreValue) {
                            this->getPatcher()->sendParameter(index + this->parameterOffset, ignoreValue);
                        }
                        
                        void setParameterOffset(ParameterIndex offset) {
                            this->parameterOffset = offset;
                        }
                        
                        ParameterValue applyStepsToNormalizedParameterValue(ParameterValue normalizedValue, int steps) const {
                            if (steps == 1) {
                                if (normalizedValue > 0) {
                                    normalizedValue = 1.;
                                }
                            } else {
                                ParameterValue oneStep = (number)1. / (steps - 1);
                                ParameterValue numberOfSteps = rnbo_fround(normalizedValue / oneStep * 1 / (number)1) * (number)1;
                                normalizedValue = numberOfSteps * oneStep;
                            }
                        
                            return normalizedValue;
                        }
                        
                        ParameterValue convertToNormalizedParameterValue(ParameterIndex index, ParameterValue value) const {
                            switch (index) {
                            default:
                                {
                                return value;
                                }
                            }
                        }
                        
                        ParameterValue convertFromNormalizedParameterValue(ParameterIndex index, ParameterValue value) const {
                            value = (value < 0 ? 0 : (value > 1 ? 1 : value));
                        
                            switch (index) {
                            default:
                                {
                                return value;
                                }
                            }
                        }
                        
                        ParameterValue constrainParameterValue(ParameterIndex index, ParameterValue value) const {
                            switch (index) {
                            default:
                                {
                                return value;
                                }
                            }
                        }
                        
                        void scheduleParamInit(ParameterIndex index, Index order) {
                            this->getPatcher()->scheduleParamInit(index + this->parameterOffset, order);
                        }
                        
                        void processClockEvent(MillisecondTime , ClockId , bool , ParameterValue ) {}
                        
                        void processOutletAtCurrentTime(EngineLink* , OutletIndex , ParameterValue ) {}
                        
                        void processOutletEvent(
                            EngineLink* sender,
                            OutletIndex index,
                            ParameterValue value,
                            MillisecondTime time
                        ) {
                            this->updateTime(time);
                            this->processOutletAtCurrentTime(sender, index, value);
                        }
                        
                        void processNumMessage(MessageTag , MessageTag , MillisecondTime , number ) {}
                        
                        void processListMessage(MessageTag , MessageTag , MillisecondTime , const list& ) {}
                        
                        void processBangMessage(MessageTag , MessageTag , MillisecondTime ) {}
                        
                        MessageTagInfo resolveTag(MessageTag tag) const {
                            switch (tag) {
                        
                            }
                        
                            return nullptr;
                        }
                        
                        DataRef* getDataRef(DataRefIndex index)  {
                            switch (index) {
                            default:
                                {
                                return nullptr;
                                }
                            }
                        }
                        
                        DataRefIndex getNumDataRefs() const {
                            return 0;
                        }
                        
                        void fillDataRef(DataRefIndex , DataRef& ) {}
                        
                        void processDataViewUpdate(DataRefIndex , MillisecondTime ) {}
                        
                        void initialize() {
                            this->assign_defaults();
                            this->setState();
                        }
                        
                        protected:
                        
                        void eventinlet_11_out1_bang_bang() {
                            this->trigger_28_input_bang_bang();
                        }
                        
                        void eventinlet_11_out1_number_set(number v) {
                            this->trigger_28_input_number_set(v);
                        }
                        
                        number msToSamps(MillisecondTime ms, number sampleRate) {
                            return ms * sampleRate * 0.001;
                        }
                        
                        MillisecondTime sampsToMs(SampleIndex samps) {
                            return samps * (this->invsr * 1000);
                        }
                        
                        Index getMaxBlockSize() const {
                            return this->maxvs;
                        }
                        
                        number getSampleRate() const {
                            return this->sr;
                        }
                        
                        bool hasFixedVectorSize() const {
                            return false;
                        }
                        
                        Index getNumInputChannels() const {
                            return 0;
                        }
                        
                        Index getNumOutputChannels() const {
                            return 0;
                        }
                        
                        void initializeObjects() {
                            this->random_01_nz_init();
                        }
                        
                        void sendOutlet(OutletIndex index, ParameterValue value) {
                            this->getEngine()->sendOutlet(this, index, value);
                        }
                        
                        void startup() {}
                        
                        void allocateDataRefs() {}
                        
                        void unjoin_01_extra_set(const list& ) {}
                        
                        void scale_05_outhigh_set(number v) {
                            this->scale_05_outhigh = v;
                        }
                        
                        void unjoin_01_out2_set(const list& v) {
                            {
                                number converted = (v->length > 0 ? v[0] : 0);
                                this->scale_05_outhigh_set(converted);
                            }
                        }
                        
                        void scale_05_outlow_set(number v) {
                            this->scale_05_outlow = v;
                        }
                        
                        void unjoin_01_out1_set(const list& v) {
                            {
                                number converted = (v->length > 0 ? v[0] : 0);
                                this->scale_05_outlow_set(converted);
                            }
                        }
                        
                        void unjoin_01_input_set(const list& v) {
                            if (v->length > 2) {
                                list tmp = {};
                        
                                for (number i = 2; i < v->length; i++) {
                                    tmp->push(v[(Index)i]);
                                }
                        
                                this->unjoin_01_extra_set(tmp);
                            }
                        
                            if (v->length > 1) {
                                list tmp = {};
                        
                                for (Index i = 1; i < 2 && i < v->length; i++) {
                                    tmp->push(v[(Index)i]);
                                }
                        
                                this->unjoin_01_out2_set(tmp);
                            }
                        
                            if (v->length > 0) {
                                list tmp = {};
                        
                                for (Index i = 0; i < 1 && i < v->length; i++) {
                                    tmp->push(v[(Index)i]);
                                }
                        
                                this->unjoin_01_out1_set(tmp);
                            }
                        }
                        
                        void trigger_28_out2_set(const list& v) {
                            this->unjoin_01_input_set(v);
                        }
                        
                        void eventoutlet_02_in1_list_set(const list& v) {
                            this->getPatcher()->updateTime(this->_currentTime);
                            this->getPatcher()->p_01_out1_list_set((list)v);
                        }
                        
                        void scale_05_out_set(const list& v) {
                            this->scale_05_out = jsCreateListCopy(v);
                            this->eventoutlet_02_in1_list_set(v);
                        }
                        
                        void scale_05_input_set(const list& v) {
                            this->scale_05_input = jsCreateListCopy(v);
                            list tmp = {};
                        
                            for (Index i = 0; i < v->length; i++) {
                                tmp->push(this->scale(
                                    v[(Index)i],
                                    this->scale_05_inlow,
                                    this->scale_05_inhigh,
                                    this->scale_05_outlow,
                                    this->scale_05_outhigh,
                                    this->scale_05_power
                                ));
                            }
                        
                            this->scale_05_out_set(tmp);
                        }
                        
                        void random_01_result_set(number v) {
                            {
                                list converted = {v};
                                this->scale_05_input_set(converted);
                            }
                        }
                        
                        void random_01_trigger_bang() {
                            this->random_01_result_set(rnbo_abs(this->random_01_nz_next()) * this->random_01_limit);
                        }
                        
                        void trigger_28_out1_bang() {
                            this->random_01_trigger_bang();
                        }
                        
                        void trigger_28_input_list_set(const list& v) {
                            this->trigger_28_out2_set(v);
                            this->trigger_28_out1_bang();
                        }
                        
                        void eventinlet_11_out1_list_set(const list& v) {
                            this->trigger_28_input_list_set(v);
                        }
                        
                        void trigger_28_input_bang_bang() {
                            list l_2 = list();
                            this->trigger_28_out2_set(l_2);
                            this->trigger_28_out1_bang();
                        }
                        
                        void trigger_28_input_number_set(number v) {
                            list l_2 = list(0);
                            l_2[0] = v;
                            this->trigger_28_out2_set(l_2);
                            this->trigger_28_out1_bang();
                        }
                        
                        void stackprotect_perform(Index n) {
                            RNBO_UNUSED(n);
                            auto __stackprotect_count = this->stackprotect_count;
                            __stackprotect_count = 0;
                            this->stackprotect_count = __stackprotect_count;
                        }
                        
                        void random_01_limit_setter(number v) {
                            if (v >= 0)
                                this->random_01_limit = v;
                        }
                        
                        void random_01_nz_reset() {
                            xoshiro_reset(
                                systemticks() + this->voice() + this->random(0, 10000),
                                this->random_01_nz_state
                            );
                        }
                        
                        void random_01_nz_init() {
                            this->random_01_nz_reset();
                        }
                        
                        void random_01_nz_seed(number v) {
                            xoshiro_reset(v, this->random_01_nz_state);
                        }
                        
                        number random_01_nz_next() {
                            return xoshiro_next(this->random_01_nz_state);
                        }
                        
                        bool stackprotect_check() {
                            this->stackprotect_count++;
                        
                            if (this->stackprotect_count > 128) {
                                console->log("STACK OVERFLOW DETECTED - stopped processing branch !");
                                return true;
                            }
                        
                            return false;
                        }
                        
                        void updateTime(MillisecondTime time) {
                            this->_currentTime = time;
                            this->sampleOffsetIntoNextAudioBuffer = (SampleIndex)(rnbo_fround(this->msToSamps(time - this->getEngine()->getCurrentTime(), this->sr)));
                        
                            if (this->sampleOffsetIntoNextAudioBuffer >= (SampleIndex)(this->vs))
                                this->sampleOffsetIntoNextAudioBuffer = (SampleIndex)(this->vs) - 1;
                        
                            if (this->sampleOffsetIntoNextAudioBuffer < 0)
                                this->sampleOffsetIntoNextAudioBuffer = 0;
                        }
                        
                        void assign_defaults()
                        {
                            random_01_limit = 1;
                            random_01_limit_setter(random_01_limit);
                            random_01_seed = 0;
                            scale_05_inlow = 0;
                            scale_05_inhigh = 1;
                            scale_05_outlow = 0;
                            scale_05_outhigh = 1;
                            scale_05_power = 1;
                            _currentTime = 0;
                            audioProcessSampleCount = 0;
                            sampleOffsetIntoNextAudioBuffer = 0;
                            zeroBuffer = nullptr;
                            dummyBuffer = nullptr;
                            didAllocateSignals = 0;
                            vs = 0;
                            maxvs = 0;
                            sr = 44100;
                            invsr = 0.00002267573696;
                            stackprotect_count = 0;
                            _voiceIndex = 0;
                            _noteNumber = 0;
                            isMuted = 1;
                            parameterOffset = 0;
                        }
                        
                        // member variables
                        
                            number random_01_limit;
                            number random_01_seed;
                            list scale_05_input;
                            number scale_05_inlow;
                            number scale_05_inhigh;
                            number scale_05_outlow;
                            number scale_05_outhigh;
                            number scale_05_power;
                            list scale_05_out;
                            MillisecondTime _currentTime;
                            UInt64 audioProcessSampleCount;
                            SampleIndex sampleOffsetIntoNextAudioBuffer;
                            signal zeroBuffer;
                            signal dummyBuffer;
                            bool didAllocateSignals;
                            Index vs;
                            Index maxvs;
                            number sr;
                            number invsr;
                            UInt random_01_nz_state[4] = { };
                            number stackprotect_count;
                            Index _voiceIndex;
                            Int _noteNumber;
                            Index isMuted;
                            ParameterIndex parameterOffset;
                        
            };
            
            class RNBOSubpatcher_636 : public PatcherInterfaceImpl {
                        
                        friend class RNBOSubpatcher_651;
                        friend class LoFiDrifter;
                        
                        public:
                        
                        RNBOSubpatcher_636()
                        {
                        }
                        
                        ~RNBOSubpatcher_636()
                        {
                        }
                        
                        virtual RNBOSubpatcher_651* getPatcher() const {
                            return static_cast<RNBOSubpatcher_651 *>(_parentPatcher);
                        }
                        
                        LoFiDrifter* getTopLevelPatcher() {
                            return this->getPatcher()->getTopLevelPatcher();
                        }
                        
                        void cancelClockEvents()
                        {
                            getEngine()->flushClockEvents(this, -1357044121, false);
                            getEngine()->flushClockEvents(this, -1468824490, false);
                        }
                        
                        inline number safediv(number num, number denom) {
                            return (denom == 0.0 ? 0.0 : num / denom);
                        }
                        
                        number safepow(number base, number exponent) {
                            return fixnan(rnbo_pow(base, exponent));
                        }
                        
                        Index vectorsize() const {
                            return this->vs;
                        }
                        
                        Index getNumMidiInputPorts() const {
                            return 0;
                        }
                        
                        void processMidiEvent(MillisecondTime , int , ConstByteArray , Index ) {}
                        
                        Index getNumMidiOutputPorts() const {
                            return 0;
                        }
                        
                        void process(
                            const SampleValue * const* inputs,
                            Index numInputs,
                            SampleValue * const* outputs,
                            Index numOutputs,
                            Index n
                        ) {
                            RNBO_UNUSED(numInputs);
                            RNBO_UNUSED(inputs);
                            this->vs = n;
                            this->updateTime(this->getEngine()->getCurrentTime());
                            SampleValue * out1 = (numOutputs >= 1 && outputs[0] ? outputs[0] : this->dummyBuffer);
                        
                            this->adsr_01_perform(
                                this->adsr_01_attack,
                                this->adsr_01_decay,
                                this->adsr_01_sustain,
                                this->adsr_01_release,
                                this->zeroBuffer,
                                this->signals[0],
                                n
                            );
                        
                            this->scale_tilde_05_perform(
                                this->signals[0],
                                this->scale_tilde_05_lowin,
                                this->scale_tilde_05_hiin,
                                this->scale_tilde_05_lowout,
                                this->scale_tilde_05_highout,
                                this->scale_tilde_05_pow,
                                out1,
                                n
                            );
                        
                            this->stackprotect_perform(n);
                            this->audioProcessSampleCount += this->vs;
                        }
                        
                        void prepareToProcess(number sampleRate, Index maxBlockSize, bool force) {
                            if (this->maxvs < maxBlockSize || !this->didAllocateSignals) {
                                Index i;
                        
                                for (i = 0; i < 1; i++) {
                                    this->signals[i] = resizeSignal(this->signals[i], this->maxvs, maxBlockSize);
                                }
                        
                                this->adsr_01_triggerBuf = resizeSignal(this->adsr_01_triggerBuf, this->maxvs, maxBlockSize);
                                this->adsr_01_triggerValueBuf = resizeSignal(this->adsr_01_triggerValueBuf, this->maxvs, maxBlockSize);
                                this->zeroBuffer = resizeSignal(this->zeroBuffer, this->maxvs, maxBlockSize);
                                this->dummyBuffer = resizeSignal(this->dummyBuffer, this->maxvs, maxBlockSize);
                                this->didAllocateSignals = true;
                            }
                        
                            const bool sampleRateChanged = sampleRate != this->sr;
                            const bool maxvsChanged = maxBlockSize != this->maxvs;
                            const bool forceDSPSetup = sampleRateChanged || maxvsChanged || force;
                        
                            if (sampleRateChanged || maxvsChanged) {
                                this->vs = maxBlockSize;
                                this->maxvs = maxBlockSize;
                                this->sr = sampleRate;
                                this->invsr = 1 / sampleRate;
                            }
                        
                            this->adsr_01_dspsetup(forceDSPSetup);
                        
                            if (sampleRateChanged)
                                this->onSampleRateChanged(sampleRate);
                        }
                        
                        void setProbingTarget(MessageTag id) {
                            switch (id) {
                            default:
                                {
                                this->setProbingIndex(-1);
                                break;
                                }
                            }
                        }
                        
                        void setProbingIndex(ProbingIndex ) {}
                        
                        Index getProbingChannels(MessageTag outletId) const {
                            RNBO_UNUSED(outletId);
                            return 0;
                        }
                        
                        Index getIsMuted()  {
                            return this->isMuted;
                        }
                        
                        void setIsMuted(Index v)  {
                            this->isMuted = v;
                        }
                        
                        void onSampleRateChanged(double ) {}
                        
                        Index getPatcherSerial() const {
                            return 0;
                        }
                        
                        void getState(PatcherStateInterface& ) {}
                        
                        void setState() {}
                        
                        void getPreset(PatcherStateInterface& ) {}
                        
                        void setParameterValue(ParameterIndex , ParameterValue , MillisecondTime ) {}
                        
                        void processParameterEvent(ParameterIndex index, ParameterValue value, MillisecondTime time) {
                            this->setParameterValue(index, value, time);
                        }
                        
                        void processParameterBangEvent(ParameterIndex index, MillisecondTime time) {
                            this->setParameterValue(index, this->getParameterValue(index), time);
                        }
                        
                        void processNormalizedParameterEvent(ParameterIndex index, ParameterValue value, MillisecondTime time) {
                            this->setParameterValueNormalized(index, value, time);
                        }
                        
                        ParameterValue getParameterValue(ParameterIndex index)  {
                            switch (index) {
                            default:
                                {
                                return 0;
                                }
                            }
                        }
                        
                        ParameterIndex getNumSignalInParameters() const {
                            return 0;
                        }
                        
                        ParameterIndex getNumSignalOutParameters() const {
                            return 0;
                        }
                        
                        ParameterIndex getNumParameters() const {
                            return 0;
                        }
                        
                        ConstCharPointer getParameterName(ParameterIndex index) const {
                            switch (index) {
                            default:
                                {
                                return "bogus";
                                }
                            }
                        }
                        
                        ConstCharPointer getParameterId(ParameterIndex index) const {
                            switch (index) {
                            default:
                                {
                                return "bogus";
                                }
                            }
                        }
                        
                        void getParameterInfo(ParameterIndex , ParameterInfo * ) const {}
                        
                        void sendParameter(ParameterIndex index, bool ignoreValue) {
                            this->getPatcher()->sendParameter(index + this->parameterOffset, ignoreValue);
                        }
                        
                        void setParameterOffset(ParameterIndex offset) {
                            this->parameterOffset = offset;
                        }
                        
                        ParameterValue applyStepsToNormalizedParameterValue(ParameterValue normalizedValue, int steps) const {
                            if (steps == 1) {
                                if (normalizedValue > 0) {
                                    normalizedValue = 1.;
                                }
                            } else {
                                ParameterValue oneStep = (number)1. / (steps - 1);
                                ParameterValue numberOfSteps = rnbo_fround(normalizedValue / oneStep * 1 / (number)1) * (number)1;
                                normalizedValue = numberOfSteps * oneStep;
                            }
                        
                            return normalizedValue;
                        }
                        
                        ParameterValue convertToNormalizedParameterValue(ParameterIndex index, ParameterValue value) const {
                            switch (index) {
                            default:
                                {
                                return value;
                                }
                            }
                        }
                        
                        ParameterValue convertFromNormalizedParameterValue(ParameterIndex index, ParameterValue value) const {
                            value = (value < 0 ? 0 : (value > 1 ? 1 : value));
                        
                            switch (index) {
                            default:
                                {
                                return value;
                                }
                            }
                        }
                        
                        ParameterValue constrainParameterValue(ParameterIndex index, ParameterValue value) const {
                            switch (index) {
                            default:
                                {
                                return value;
                                }
                            }
                        }
                        
                        void scheduleParamInit(ParameterIndex index, Index order) {
                            this->getPatcher()->scheduleParamInit(index + this->parameterOffset, order);
                        }
                        
                        void processClockEvent(MillisecondTime time, ClockId index, bool hasValue, ParameterValue value) {
                            RNBO_UNUSED(value);
                            RNBO_UNUSED(hasValue);
                            this->updateTime(time);
                        
                            switch (index) {
                            case -1357044121:
                                {
                                this->delay_01_out_bang();
                                break;
                                }
                            case -1468824490:
                                {
                                this->adsr_01_mute_bang();
                                break;
                                }
                            }
                        }
                        
                        void processOutletAtCurrentTime(EngineLink* , OutletIndex , ParameterValue ) {}
                        
                        void processOutletEvent(
                            EngineLink* sender,
                            OutletIndex index,
                            ParameterValue value,
                            MillisecondTime time
                        ) {
                            this->updateTime(time);
                            this->processOutletAtCurrentTime(sender, index, value);
                        }
                        
                        void processNumMessage(MessageTag tag, MessageTag objectId, MillisecondTime time, number payload) {
                            this->updateTime(time);
                        
                            switch (tag) {
                            case TAG("listin"):
                                {
                                if (TAG("drifter/dropout[1]/p_obj-50/message_obj-25") == objectId)
                                    this->message_02_listin_number_set(payload);
                        
                                if (TAG("drifter/dropout[1]/p_obj-50/message_obj-23") == objectId)
                                    this->message_03_listin_number_set(payload);
                        
                                break;
                                }
                            case TAG("valin"):
                                {
                                if (TAG("drifter/dropout[1]/p_obj-50/number_obj-18") == objectId)
                                    this->numberobj_06_valin_set(payload);
                        
                                if (TAG("drifter/dropout[1]/p_obj-50/number_obj-13") == objectId)
                                    this->numberobj_07_valin_set(payload);
                        
                                break;
                                }
                            case TAG("format"):
                                {
                                if (TAG("drifter/dropout[1]/p_obj-50/number_obj-18") == objectId)
                                    this->numberobj_06_format_set(payload);
                        
                                if (TAG("drifter/dropout[1]/p_obj-50/number_obj-13") == objectId)
                                    this->numberobj_07_format_set(payload);
                        
                                break;
                                }
                            }
                        }
                        
                        void processListMessage(
                            MessageTag tag,
                            MessageTag objectId,
                            MillisecondTime time,
                            const list& payload
                        ) {
                            this->updateTime(time);
                        
                            switch (tag) {
                            case TAG("listin"):
                                {
                                if (TAG("drifter/dropout[1]/p_obj-50/message_obj-25") == objectId)
                                    this->message_02_listin_list_set(payload);
                        
                                if (TAG("drifter/dropout[1]/p_obj-50/message_obj-23") == objectId)
                                    this->message_03_listin_list_set(payload);
                        
                                break;
                                }
                            }
                        }
                        
                        void processBangMessage(MessageTag tag, MessageTag objectId, MillisecondTime time) {
                            this->updateTime(time);
                        
                            switch (tag) {
                            case TAG("listin"):
                                {
                                if (TAG("drifter/dropout[1]/p_obj-50/message_obj-25") == objectId)
                                    this->message_02_listin_bang_bang();
                        
                                if (TAG("drifter/dropout[1]/p_obj-50/message_obj-23") == objectId)
                                    this->message_03_listin_bang_bang();
                        
                                break;
                                }
                            case TAG("bangin"):
                                {
                                if (TAG("drifter/dropout[1]/p_obj-50/button_obj-19") == objectId)
                                    this->button_02_bangin_bang();
                        
                                break;
                                }
                            }
                        }
                        
                        MessageTagInfo resolveTag(MessageTag tag) const {
                            switch (tag) {
                            case TAG("listout"):
                                {
                                return "listout";
                                }
                            case TAG("drifter/dropout[1]/p_obj-50/message_obj-25"):
                                {
                                return "drifter/dropout[1]/p_obj-50/message_obj-25";
                                }
                            case TAG("drifter/dropout[1]/p_obj-50/message_obj-23"):
                                {
                                return "drifter/dropout[1]/p_obj-50/message_obj-23";
                                }
                            case TAG("bangout"):
                                {
                                return "bangout";
                                }
                            case TAG("drifter/dropout[1]/p_obj-50/button_obj-19"):
                                {
                                return "drifter/dropout[1]/p_obj-50/button_obj-19";
                                }
                            case TAG("valout"):
                                {
                                return "valout";
                                }
                            case TAG("drifter/dropout[1]/p_obj-50/number_obj-18"):
                                {
                                return "drifter/dropout[1]/p_obj-50/number_obj-18";
                                }
                            case TAG("setup"):
                                {
                                return "setup";
                                }
                            case TAG("drifter/dropout[1]/p_obj-50/number_obj-13"):
                                {
                                return "drifter/dropout[1]/p_obj-50/number_obj-13";
                                }
                            case TAG("listin"):
                                {
                                return "listin";
                                }
                            case TAG("bangin"):
                                {
                                return "bangin";
                                }
                            case TAG("valin"):
                                {
                                return "valin";
                                }
                            case TAG("format"):
                                {
                                return "format";
                                }
                            }
                        
                            return nullptr;
                        }
                        
                        DataRef* getDataRef(DataRefIndex index)  {
                            switch (index) {
                            default:
                                {
                                return nullptr;
                                }
                            }
                        }
                        
                        DataRefIndex getNumDataRefs() const {
                            return 0;
                        }
                        
                        void fillDataRef(DataRefIndex , DataRef& ) {}
                        
                        void processDataViewUpdate(DataRefIndex , MillisecondTime ) {}
                        
                        void initialize() {
                            this->assign_defaults();
                            this->setState();
                        }
                        
                        protected:
                        
                        void delay_01_out_bang() {
                            this->message_02_trigger_bang();
                        }
                        
                        void message_02_listin_list_set(const list& v) {
                            this->message_02_set_set(v);
                        }
                        
                        void message_02_listin_number_set(number v) {
                            this->message_02_set_set(v);
                        }
                        
                        void message_02_listin_bang_bang() {
                            this->message_02_trigger_bang();
                        }
                        
                        void eventinlet_12_out1_bang_bang() {
                            this->delay_01_time_bang();
                        }
                        
                        void eventinlet_12_out1_number_set(number v) {
                            this->adsr_01_attack_set(v);
                            this->delay_01_time_set(v);
                        }
                        
                        void message_03_listin_list_set(const list& v) {
                            this->message_03_set_set(v);
                        }
                        
                        void message_03_listin_number_set(number v) {
                            this->message_03_set_set(v);
                        }
                        
                        void message_03_listin_bang_bang() {
                            this->message_03_trigger_bang();
                        }
                        
                        void button_02_bangin_bang() {
                            this->button_02_bangval_bang();
                        }
                        
                        void eventinlet_13_out1_number_set(number v) {
                            RNBO_UNUSED(v);
                            this->button_02_bangval_bang();
                        }
                        
                        void eventinlet_13_out1_list_set(const list& v) {
                            RNBO_UNUSED(v);
                            this->button_02_bangval_bang();
                        }
                        
                        void numberobj_06_valin_set(number v) {
                            this->numberobj_06_value_set(v);
                        }
                        
                        void numberobj_06_format_set(number v) {
                            this->numberobj_06_currentFormat = trunc((v > 6 ? 6 : (v < 0 ? 0 : v)));
                        }
                        
                        void numberobj_07_valin_set(number v) {
                            this->numberobj_07_value_set(v);
                        }
                        
                        void numberobj_07_format_set(number v) {
                            this->numberobj_07_currentFormat = trunc((v > 6 ? 6 : (v < 0 ? 0 : v)));
                        }
                        
                        void eventinlet_14_out1_bang_bang() {}
                        
                        void eventinlet_15_out1_bang_bang() {}
                        
                        void eventinlet_15_out1_number_set(number v) {
                            this->scale_tilde_05_pow_set(v);
                        }
                        
                        void adsr_01_mute_bang() {}
                        
                        number msToSamps(MillisecondTime ms, number sampleRate) {
                            return ms * sampleRate * 0.001;
                        }
                        
                        MillisecondTime sampsToMs(SampleIndex samps) {
                            return samps * (this->invsr * 1000);
                        }
                        
                        Index getMaxBlockSize() const {
                            return this->maxvs;
                        }
                        
                        number getSampleRate() const {
                            return this->sr;
                        }
                        
                        bool hasFixedVectorSize() const {
                            return false;
                        }
                        
                        Index getNumInputChannels() const {
                            return 0;
                        }
                        
                        Index getNumOutputChannels() const {
                            return 1;
                        }
                        
                        void initializeObjects() {
                            this->message_02_init();
                            this->message_03_init();
                            this->numberobj_06_init();
                            this->numberobj_07_init();
                        }
                        
                        void sendOutlet(OutletIndex index, ParameterValue value) {
                            this->getEngine()->sendOutlet(this, index, value);
                        }
                        
                        void startup() {}
                        
                        void allocateDataRefs() {}
                        
                        void adsr_01_release_set(number v) {
                            this->adsr_01_release = v;
                        }
                        
                        void eventinlet_14_out1_number_set(number v) {
                            this->adsr_01_release_set(v);
                        }
                        
                        void adsr_01_attack_set(number v) {
                            this->adsr_01_attack = v;
                        }
                        
                        number delay_01_time_constrain(number v) const {
                            if (v < 0)
                                v = 0;
                        
                            return v;
                        }
                        
                        void delay_01_time_set(number v) {
                            v = this->delay_01_time_constrain(v);
                            this->delay_01_time = v;
                        }
                        
                        void eventinlet_12_out1_list_set(const list& v) {
                            {
                                number converted = (v->length > 0 ? v[0] : 0);
                                this->adsr_01_attack_set(converted);
                            }
                        
                            {
                                number converted = (v->length > 0 ? v[0] : 0);
                                this->delay_01_time_set(converted);
                            }
                        }
                        
                        void eventinlet_14_out1_list_set(const list& v) {
                            {
                                number converted = (v->length > 0 ? v[0] : 0);
                                this->adsr_01_release_set(converted);
                            }
                        }
                        
                        void scale_tilde_05_pow_set(number v) {
                            this->scale_tilde_05_pow = v;
                        }
                        
                        void eventinlet_15_out1_list_set(const list& v) {
                            {
                                number converted = (v->length > 0 ? v[0] : 0);
                                this->scale_tilde_05_pow_set(converted);
                            }
                        }
                        
                        void adsr_01_trigger_number_set(number v) {
                            this->adsr_01_trigger_number = v;
                        
                            if (v != 0)
                                this->adsr_01_triggerBuf[(Index)this->sampleOffsetIntoNextAudioBuffer] = 1;
                        
                            for (number i = this->sampleOffsetIntoNextAudioBuffer; i < this->vectorsize(); i++) {
                                this->adsr_01_triggerValueBuf[(Index)i] = v;
                            }
                        }
                        
                        void message_03_out_set(const list& v) {
                            {
                                number converted = (v->length > 0 ? v[0] : 0);
                                this->adsr_01_trigger_number_set(converted);
                            }
                        }
                        
                        void message_03_trigger_bang() {
                            this->message_03_out_set(this->message_03_set);
                        }
                        
                        void delay_01_stop_bang() {
                            this->getEngine()->flushClockEvents(this, -1357044121, false);;
                        }
                        
                        void delay_01_input_bang() {
                            if ((bool)(!(bool)(this->delay_01_delayall)))
                                this->delay_01_stop_bang();
                        
                            this->getEngine()->scheduleClockEvent(this, -1357044121, this->delay_01_time + this->_currentTime);;
                        }
                        
                        void button_02_output_bang() {
                            this->message_03_trigger_bang();
                            this->delay_01_input_bang();
                        }
                        
                        void button_02_bangval_bang() {
                            this->getEngine()->sendBangMessage(
                                TAG("bangout"),
                                TAG("drifter/dropout[1]/p_obj-50/button_obj-19"),
                                this->_currentTime
                            );;
                        
                            this->button_02_output_bang();
                        }
                        
                        void eventinlet_13_out1_bang_bang() {
                            this->button_02_bangval_bang();
                        }
                        
                        void message_02_out_set(const list& v) {
                            {
                                number converted = (v->length > 0 ? v[0] : 0);
                                this->adsr_01_trigger_number_set(converted);
                            }
                        }
                        
                        void message_02_trigger_bang() {
                            this->message_02_out_set(this->message_02_set);
                        }
                        
                        void message_02_set_set(const list& v) {
                            this->message_02_set = jsCreateListCopy(v);
                        
                            this->getEngine()->sendListMessage(
                                TAG("listout"),
                                TAG("drifter/dropout[1]/p_obj-50/message_obj-25"),
                                v,
                                this->_currentTime
                            );
                        }
                        
                        void delay_01_time_bang() {}
                        
                        void message_03_set_set(const list& v) {
                            this->message_03_set = jsCreateListCopy(v);
                        
                            this->getEngine()->sendListMessage(
                                TAG("listout"),
                                TAG("drifter/dropout[1]/p_obj-50/message_obj-23"),
                                v,
                                this->_currentTime
                            );
                        }
                        
                        void adsr_01_decay_set(number v) {
                            this->adsr_01_decay = v;
                        }
                        
                        void numberobj_06_output_set(number v) {
                            this->adsr_01_decay_set(v);
                        }
                        
                        void numberobj_06_value_set(number v) {
                            this->numberobj_06_value_setter(v);
                            v = this->numberobj_06_value;
                            number localvalue = v;
                        
                            if (this->numberobj_06_currentFormat != 6) {
                                localvalue = trunc(localvalue);
                            }
                        
                            this->getEngine()->sendNumMessage(
                                TAG("valout"),
                                TAG("drifter/dropout[1]/p_obj-50/number_obj-18"),
                                localvalue,
                                this->_currentTime
                            );
                        
                            this->numberobj_06_output_set(localvalue);
                        }
                        
                        void adsr_01_sustain_set(number v) {
                            this->adsr_01_sustain = v;
                        }
                        
                        void numberobj_07_output_set(number v) {
                            this->adsr_01_sustain_set(v);
                        }
                        
                        void numberobj_07_value_set(number v) {
                            this->numberobj_07_value_setter(v);
                            v = this->numberobj_07_value;
                            number localvalue = v;
                        
                            if (this->numberobj_07_currentFormat != 6) {
                                localvalue = trunc(localvalue);
                            }
                        
                            this->getEngine()->sendNumMessage(
                                TAG("valout"),
                                TAG("drifter/dropout[1]/p_obj-50/number_obj-13"),
                                localvalue,
                                this->_currentTime
                            );
                        
                            this->numberobj_07_output_set(localvalue);
                        }
                        
                        void adsr_01_perform(
                            number attack,
                            number decay,
                            number sustain,
                            number release,
                            const SampleValue * trigger_signal,
                            SampleValue * out,
                            Index n
                        ) {
                            RNBO_UNUSED(trigger_signal);
                            auto __adsr_01_trigger_number = this->adsr_01_trigger_number;
                            auto __adsr_01_time = this->adsr_01_time;
                            auto __adsr_01_amplitude = this->adsr_01_amplitude;
                            auto __adsr_01_outval = this->adsr_01_outval;
                            auto __adsr_01_startingpoint = this->adsr_01_startingpoint;
                            auto __adsr_01_phase = this->adsr_01_phase;
                            auto __adsr_01_legato = this->adsr_01_legato;
                            auto __adsr_01_lastTriggerVal = this->adsr_01_lastTriggerVal;
                            auto __adsr_01_maxsustain = this->adsr_01_maxsustain;
                            auto __adsr_01_mspersamp = this->adsr_01_mspersamp;
                            bool bangMute = false;
                        
                            for (Index i = 0; i < n; i++) {
                                number clampedattack = (attack > __adsr_01_mspersamp ? attack : __adsr_01_mspersamp);
                                number clampeddecay = (decay > __adsr_01_mspersamp ? decay : __adsr_01_mspersamp);
                                number clampedsustain = (__adsr_01_maxsustain > __adsr_01_mspersamp ? __adsr_01_maxsustain : __adsr_01_mspersamp);
                                number clampedrelease = (release > __adsr_01_mspersamp ? release : __adsr_01_mspersamp);
                                number currentTriggerVal = this->adsr_01_triggerValueBuf[(Index)i];
                        
                                if ((__adsr_01_lastTriggerVal == 0.0 && currentTriggerVal != 0.0) || this->adsr_01_triggerBuf[(Index)i] == 1) {
                                    if ((bool)(__adsr_01_legato)) {
                                        if (__adsr_01_phase != 0) {
                                            __adsr_01_startingpoint = __adsr_01_outval;
                                        } else {
                                            __adsr_01_startingpoint = 0;
                                        }
                                    } else {
                                        __adsr_01_startingpoint = 0;
                                    }
                        
                                    __adsr_01_amplitude = currentTriggerVal;
                                    __adsr_01_phase = 1;
                                    __adsr_01_time = 0.0;
                                    bangMute = false;
                                } else if (__adsr_01_lastTriggerVal != 0.0 && currentTriggerVal == 0.0) {
                                    if (__adsr_01_phase != 4 && __adsr_01_phase != 0) {
                                        __adsr_01_phase = 4;
                                        __adsr_01_amplitude = __adsr_01_outval;
                                        __adsr_01_time = 0.0;
                                    }
                                }
                        
                                __adsr_01_time += __adsr_01_mspersamp;
                        
                                if (__adsr_01_phase == 0) {
                                    __adsr_01_outval = 0;
                                } else if (__adsr_01_phase == 1) {
                                    if (__adsr_01_time > clampedattack) {
                                        __adsr_01_time -= clampedattack;
                                        __adsr_01_phase = 2;
                                        __adsr_01_outval = __adsr_01_amplitude;
                                    } else {
                                        __adsr_01_outval = (__adsr_01_amplitude - __adsr_01_startingpoint) * __adsr_01_time / clampedattack + __adsr_01_startingpoint;
                                    }
                                } else if (__adsr_01_phase == 2) {
                                    if (__adsr_01_time > clampeddecay) {
                                        __adsr_01_time -= clampeddecay;
                                        __adsr_01_phase = 3;
                                        __adsr_01_outval = __adsr_01_amplitude * sustain;
                                    } else {
                                        __adsr_01_outval = __adsr_01_amplitude * sustain + (__adsr_01_amplitude - __adsr_01_amplitude * sustain) * (1. - __adsr_01_time / clampeddecay);
                                    }
                                } else if (__adsr_01_phase == 3) {
                                    if (__adsr_01_time > clampedsustain && __adsr_01_maxsustain > -1) {
                                        __adsr_01_time -= clampedsustain;
                                        __adsr_01_phase = 4;
                                        __adsr_01_amplitude = __adsr_01_outval;
                                    } else {
                                        __adsr_01_outval = __adsr_01_amplitude * sustain;
                                    }
                                } else if (__adsr_01_phase == 4) {
                                    if (__adsr_01_time > clampedrelease) {
                                        __adsr_01_time = 0;
                                        __adsr_01_phase = 0;
                                        __adsr_01_outval = 0;
                                        __adsr_01_amplitude = 0;
                                        bangMute = true;
                                    } else {
                                        __adsr_01_outval = __adsr_01_amplitude * (1.0 - __adsr_01_time / clampedrelease);
                                    }
                                }
                        
                                out[(Index)i] = __adsr_01_outval;
                                this->adsr_01_triggerBuf[(Index)i] = 0;
                                this->adsr_01_triggerValueBuf[(Index)i] = __adsr_01_trigger_number;
                                __adsr_01_lastTriggerVal = currentTriggerVal;
                            }
                        
                            if ((bool)(bangMute)) {
                                this->getEngine()->scheduleClockEventWithValue(
                                    this,
                                    -1468824490,
                                    this->sampsToMs((SampleIndex)(this->vs)) + this->_currentTime,
                                    0
                                );;
                            }
                        
                            this->adsr_01_lastTriggerVal = __adsr_01_lastTriggerVal;
                            this->adsr_01_phase = __adsr_01_phase;
                            this->adsr_01_startingpoint = __adsr_01_startingpoint;
                            this->adsr_01_outval = __adsr_01_outval;
                            this->adsr_01_amplitude = __adsr_01_amplitude;
                            this->adsr_01_time = __adsr_01_time;
                        }
                        
                        void scale_tilde_05_perform(
                            const Sample * x,
                            number lowin,
                            number hiin,
                            number lowout,
                            number highout,
                            number pow,
                            SampleValue * out1,
                            Index n
                        ) {
                            RNBO_UNUSED(highout);
                            RNBO_UNUSED(lowout);
                            RNBO_UNUSED(hiin);
                            RNBO_UNUSED(lowin);
                            auto inscale = this->safediv(1., 1 - 0);
                            number outdiff = 1 - 0;
                            Index i;
                        
                            for (i = 0; i < n; i++) {
                                number value = (x[(Index)i] - 0) * inscale;
                        
                                if (pow != 1) {
                                    if (value > 0)
                                        value = this->safepow(value, pow);
                                    else
                                        value = -this->safepow(-value, pow);
                                }
                        
                                value = value * outdiff + 0;
                                out1[(Index)i] = value;
                            }
                        }
                        
                        void stackprotect_perform(Index n) {
                            RNBO_UNUSED(n);
                            auto __stackprotect_count = this->stackprotect_count;
                            __stackprotect_count = 0;
                            this->stackprotect_count = __stackprotect_count;
                        }
                        
                        void numberobj_06_value_setter(number v) {
                            number localvalue = v;
                        
                            if (this->numberobj_06_currentFormat != 6) {
                                localvalue = trunc(localvalue);
                            }
                        
                            this->numberobj_06_value = localvalue;
                        }
                        
                        void numberobj_07_value_setter(number v) {
                            number localvalue = v;
                        
                            if (this->numberobj_07_currentFormat != 6) {
                                localvalue = trunc(localvalue);
                            }
                        
                            this->numberobj_07_value = localvalue;
                        }
                        
                        void message_02_init() {
                            this->message_02_set_set({0});
                        }
                        
                        void message_03_init() {
                            this->message_03_set_set({1});
                        }
                        
                        void adsr_01_dspsetup(bool force) {
                            if ((bool)(this->adsr_01_setupDone) && (bool)(!(bool)(force)))
                                return;
                        
                            this->adsr_01_mspersamp = (number)1000 / this->sr;
                            this->adsr_01_setupDone = true;
                        }
                        
                        void numberobj_06_init() {
                            this->numberobj_06_currentFormat = 6;
                        
                            this->getEngine()->sendNumMessage(
                                TAG("setup"),
                                TAG("drifter/dropout[1]/p_obj-50/number_obj-18"),
                                1,
                                this->_currentTime
                            );
                        }
                        
                        void numberobj_06_getPresetValue(PatcherStateInterface& preset) {
                            preset["value"] = this->numberobj_06_value;
                        }
                        
                        void numberobj_06_setPresetValue(PatcherStateInterface& preset) {
                            if ((bool)(stateIsEmpty(preset)))
                                return;
                        
                            this->numberobj_06_value_set(preset["value"]);
                        }
                        
                        void numberobj_07_init() {
                            this->numberobj_07_currentFormat = 6;
                        
                            this->getEngine()->sendNumMessage(
                                TAG("setup"),
                                TAG("drifter/dropout[1]/p_obj-50/number_obj-13"),
                                1,
                                this->_currentTime
                            );
                        }
                        
                        void numberobj_07_getPresetValue(PatcherStateInterface& preset) {
                            preset["value"] = this->numberobj_07_value;
                        }
                        
                        void numberobj_07_setPresetValue(PatcherStateInterface& preset) {
                            if ((bool)(stateIsEmpty(preset)))
                                return;
                        
                            this->numberobj_07_value_set(preset["value"]);
                        }
                        
                        bool stackprotect_check() {
                            this->stackprotect_count++;
                        
                            if (this->stackprotect_count > 128) {
                                console->log("STACK OVERFLOW DETECTED - stopped processing branch !");
                                return true;
                            }
                        
                            return false;
                        }
                        
                        void updateTime(MillisecondTime time) {
                            this->_currentTime = time;
                            this->sampleOffsetIntoNextAudioBuffer = (SampleIndex)(rnbo_fround(this->msToSamps(time - this->getEngine()->getCurrentTime(), this->sr)));
                        
                            if (this->sampleOffsetIntoNextAudioBuffer >= (SampleIndex)(this->vs))
                                this->sampleOffsetIntoNextAudioBuffer = (SampleIndex)(this->vs) - 1;
                        
                            if (this->sampleOffsetIntoNextAudioBuffer < 0)
                                this->sampleOffsetIntoNextAudioBuffer = 0;
                        }
                        
                        void assign_defaults()
                        {
                            delay_01_time = 300;
                            delay_01_delayall = 1;
                            scale_tilde_05_x = 0;
                            scale_tilde_05_lowin = 0;
                            scale_tilde_05_hiin = 1;
                            scale_tilde_05_lowout = 0;
                            scale_tilde_05_highout = 1;
                            scale_tilde_05_pow = 2.5;
                            adsr_01_trigger_number = 0;
                            adsr_01_attack = 0;
                            adsr_01_decay = 0;
                            adsr_01_sustain = 0;
                            adsr_01_release = 0;
                            adsr_01_legato = 0;
                            adsr_01_maxsustain = -1;
                            numberobj_06_value = 0;
                            numberobj_06_value_setter(numberobj_06_value);
                            numberobj_07_value = 0;
                            numberobj_07_value_setter(numberobj_07_value);
                            _currentTime = 0;
                            audioProcessSampleCount = 0;
                            sampleOffsetIntoNextAudioBuffer = 0;
                            zeroBuffer = nullptr;
                            dummyBuffer = nullptr;
                            signals[0] = nullptr;
                            didAllocateSignals = 0;
                            vs = 0;
                            maxvs = 0;
                            sr = 44100;
                            invsr = 0.00002267573696;
                            adsr_01_phase = 3;
                            adsr_01_mspersamp = 0;
                            adsr_01_time = 0;
                            adsr_01_lastTriggerVal = 0;
                            adsr_01_amplitude = 0;
                            adsr_01_outval = 0;
                            adsr_01_startingpoint = 0;
                            adsr_01_triggerBuf = nullptr;
                            adsr_01_triggerValueBuf = nullptr;
                            adsr_01_setupDone = false;
                            numberobj_06_currentFormat = 6;
                            numberobj_06_lastValue = 0;
                            numberobj_07_currentFormat = 6;
                            numberobj_07_lastValue = 0;
                            stackprotect_count = 0;
                            _voiceIndex = 0;
                            _noteNumber = 0;
                            isMuted = 1;
                            parameterOffset = 0;
                        }
                        
                        // member variables
                        
                            number delay_01_time;
                            number delay_01_delayall;
                            list message_02_set;
                            list message_03_set;
                            number scale_tilde_05_x;
                            number scale_tilde_05_lowin;
                            number scale_tilde_05_hiin;
                            number scale_tilde_05_lowout;
                            number scale_tilde_05_highout;
                            number scale_tilde_05_pow;
                            number adsr_01_trigger_number;
                            number adsr_01_attack;
                            number adsr_01_decay;
                            number adsr_01_sustain;
                            number adsr_01_release;
                            number adsr_01_legato;
                            number adsr_01_maxsustain;
                            number numberobj_06_value;
                            number numberobj_07_value;
                            MillisecondTime _currentTime;
                            UInt64 audioProcessSampleCount;
                            SampleIndex sampleOffsetIntoNextAudioBuffer;
                            signal zeroBuffer;
                            signal dummyBuffer;
                            SampleValue * signals[1];
                            bool didAllocateSignals;
                            Index vs;
                            Index maxvs;
                            number sr;
                            number invsr;
                            Int adsr_01_phase;
                            number adsr_01_mspersamp;
                            number adsr_01_time;
                            number adsr_01_lastTriggerVal;
                            number adsr_01_amplitude;
                            number adsr_01_outval;
                            number adsr_01_startingpoint;
                            signal adsr_01_triggerBuf;
                            signal adsr_01_triggerValueBuf;
                            bool adsr_01_setupDone;
                            Int numberobj_06_currentFormat;
                            number numberobj_06_lastValue;
                            Int numberobj_07_currentFormat;
                            number numberobj_07_lastValue;
                            number stackprotect_count;
                            Index _voiceIndex;
                            Int _noteNumber;
                            Index isMuted;
                            ParameterIndex parameterOffset;
                        
            };
            
            class RNBOSubpatcher_637 : public PatcherInterfaceImpl {
                        
                        friend class RNBOSubpatcher_651;
                        friend class LoFiDrifter;
                        
                        public:
                        
                        RNBOSubpatcher_637()
                        {
                        }
                        
                        ~RNBOSubpatcher_637()
                        {
                        }
                        
                        virtual RNBOSubpatcher_651* getPatcher() const {
                            return static_cast<RNBOSubpatcher_651 *>(_parentPatcher);
                        }
                        
                        LoFiDrifter* getTopLevelPatcher() {
                            return this->getPatcher()->getTopLevelPatcher();
                        }
                        
                        void cancelClockEvents()
                        {
                        }
                        
                        Index voice() {
                            return this->_voiceIndex;
                        }
                        
                        number random(number low, number high) {
                            number range = high - low;
                            return globalrandom() * range + low;
                        }
                        
                        inline number safediv(number num, number denom) {
                            return (denom == 0.0 ? 0.0 : num / denom);
                        }
                        
                        number safepow(number base, number exponent) {
                            return fixnan(rnbo_pow(base, exponent));
                        }
                        
                        number scale(
                            number x,
                            number lowin,
                            number hiin,
                            number lowout,
                            number highout,
                            number pow
                        ) {
                            auto inscale = this->safediv(1., hiin - lowin);
                            number outdiff = highout - lowout;
                            number value = (x - lowin) * inscale;
                        
                            if (pow != 1) {
                                if (value > 0)
                                    value = this->safepow(value, pow);
                                else
                                    value = -this->safepow(-value, pow);
                            }
                        
                            value = value * outdiff + lowout;
                            return value;
                        }
                        
                        Index getNumMidiInputPorts() const {
                            return 0;
                        }
                        
                        void processMidiEvent(MillisecondTime , int , ConstByteArray , Index ) {}
                        
                        Index getNumMidiOutputPorts() const {
                            return 0;
                        }
                        
                        void process(
                            const SampleValue * const* inputs,
                            Index numInputs,
                            SampleValue * const* outputs,
                            Index numOutputs,
                            Index n
                        ) {
                            RNBO_UNUSED(numOutputs);
                            RNBO_UNUSED(outputs);
                            RNBO_UNUSED(numInputs);
                            RNBO_UNUSED(inputs);
                            this->vs = n;
                            this->updateTime(this->getEngine()->getCurrentTime());
                            this->stackprotect_perform(n);
                            this->audioProcessSampleCount += this->vs;
                        }
                        
                        void prepareToProcess(number sampleRate, Index maxBlockSize, bool force) {
                            if (this->maxvs < maxBlockSize || !this->didAllocateSignals) {
                                this->zeroBuffer = resizeSignal(this->zeroBuffer, this->maxvs, maxBlockSize);
                                this->dummyBuffer = resizeSignal(this->dummyBuffer, this->maxvs, maxBlockSize);
                                this->didAllocateSignals = true;
                            }
                        
                            const bool sampleRateChanged = sampleRate != this->sr;
                            const bool maxvsChanged = maxBlockSize != this->maxvs;
                            const bool forceDSPSetup = sampleRateChanged || maxvsChanged || force;
                        
                            if (sampleRateChanged || maxvsChanged) {
                                this->vs = maxBlockSize;
                                this->maxvs = maxBlockSize;
                                this->sr = sampleRate;
                                this->invsr = 1 / sampleRate;
                            }
                        
                            RNBO_UNUSED(forceDSPSetup);
                        
                            if (sampleRateChanged)
                                this->onSampleRateChanged(sampleRate);
                        }
                        
                        void setProbingTarget(MessageTag id) {
                            switch (id) {
                            default:
                                {
                                this->setProbingIndex(-1);
                                break;
                                }
                            }
                        }
                        
                        void setProbingIndex(ProbingIndex ) {}
                        
                        Index getProbingChannels(MessageTag outletId) const {
                            RNBO_UNUSED(outletId);
                            return 0;
                        }
                        
                        Index getIsMuted()  {
                            return this->isMuted;
                        }
                        
                        void setIsMuted(Index v)  {
                            this->isMuted = v;
                        }
                        
                        void onSampleRateChanged(double ) {}
                        
                        Index getPatcherSerial() const {
                            return 0;
                        }
                        
                        void getState(PatcherStateInterface& ) {}
                        
                        void setState() {}
                        
                        void getPreset(PatcherStateInterface& ) {}
                        
                        void setParameterValue(ParameterIndex , ParameterValue , MillisecondTime ) {}
                        
                        void processParameterEvent(ParameterIndex index, ParameterValue value, MillisecondTime time) {
                            this->setParameterValue(index, value, time);
                        }
                        
                        void processParameterBangEvent(ParameterIndex index, MillisecondTime time) {
                            this->setParameterValue(index, this->getParameterValue(index), time);
                        }
                        
                        void processNormalizedParameterEvent(ParameterIndex index, ParameterValue value, MillisecondTime time) {
                            this->setParameterValueNormalized(index, value, time);
                        }
                        
                        ParameterValue getParameterValue(ParameterIndex index)  {
                            switch (index) {
                            default:
                                {
                                return 0;
                                }
                            }
                        }
                        
                        ParameterIndex getNumSignalInParameters() const {
                            return 0;
                        }
                        
                        ParameterIndex getNumSignalOutParameters() const {
                            return 0;
                        }
                        
                        ParameterIndex getNumParameters() const {
                            return 0;
                        }
                        
                        ConstCharPointer getParameterName(ParameterIndex index) const {
                            switch (index) {
                            default:
                                {
                                return "bogus";
                                }
                            }
                        }
                        
                        ConstCharPointer getParameterId(ParameterIndex index) const {
                            switch (index) {
                            default:
                                {
                                return "bogus";
                                }
                            }
                        }
                        
                        void getParameterInfo(ParameterIndex , ParameterInfo * ) const {}
                        
                        void sendParameter(ParameterIndex index, bool ignoreValue) {
                            this->getPatcher()->sendParameter(index + this->parameterOffset, ignoreValue);
                        }
                        
                        void setParameterOffset(ParameterIndex offset) {
                            this->parameterOffset = offset;
                        }
                        
                        ParameterValue applyStepsToNormalizedParameterValue(ParameterValue normalizedValue, int steps) const {
                            if (steps == 1) {
                                if (normalizedValue > 0) {
                                    normalizedValue = 1.;
                                }
                            } else {
                                ParameterValue oneStep = (number)1. / (steps - 1);
                                ParameterValue numberOfSteps = rnbo_fround(normalizedValue / oneStep * 1 / (number)1) * (number)1;
                                normalizedValue = numberOfSteps * oneStep;
                            }
                        
                            return normalizedValue;
                        }
                        
                        ParameterValue convertToNormalizedParameterValue(ParameterIndex index, ParameterValue value) const {
                            switch (index) {
                            default:
                                {
                                return value;
                                }
                            }
                        }
                        
                        ParameterValue convertFromNormalizedParameterValue(ParameterIndex index, ParameterValue value) const {
                            value = (value < 0 ? 0 : (value > 1 ? 1 : value));
                        
                            switch (index) {
                            default:
                                {
                                return value;
                                }
                            }
                        }
                        
                        ParameterValue constrainParameterValue(ParameterIndex index, ParameterValue value) const {
                            switch (index) {
                            default:
                                {
                                return value;
                                }
                            }
                        }
                        
                        void scheduleParamInit(ParameterIndex index, Index order) {
                            this->getPatcher()->scheduleParamInit(index + this->parameterOffset, order);
                        }
                        
                        void processClockEvent(MillisecondTime , ClockId , bool , ParameterValue ) {}
                        
                        void processOutletAtCurrentTime(EngineLink* , OutletIndex , ParameterValue ) {}
                        
                        void processOutletEvent(
                            EngineLink* sender,
                            OutletIndex index,
                            ParameterValue value,
                            MillisecondTime time
                        ) {
                            this->updateTime(time);
                            this->processOutletAtCurrentTime(sender, index, value);
                        }
                        
                        void processNumMessage(MessageTag , MessageTag , MillisecondTime , number ) {}
                        
                        void processListMessage(MessageTag , MessageTag , MillisecondTime , const list& ) {}
                        
                        void processBangMessage(MessageTag , MessageTag , MillisecondTime ) {}
                        
                        MessageTagInfo resolveTag(MessageTag tag) const {
                            switch (tag) {
                        
                            }
                        
                            return nullptr;
                        }
                        
                        DataRef* getDataRef(DataRefIndex index)  {
                            switch (index) {
                            default:
                                {
                                return nullptr;
                                }
                            }
                        }
                        
                        DataRefIndex getNumDataRefs() const {
                            return 0;
                        }
                        
                        void fillDataRef(DataRefIndex , DataRef& ) {}
                        
                        void processDataViewUpdate(DataRefIndex , MillisecondTime ) {}
                        
                        void initialize() {
                            this->assign_defaults();
                            this->setState();
                        }
                        
                        protected:
                        
                        void eventinlet_16_out1_bang_bang() {
                            this->trigger_29_input_bang_bang();
                        }
                        
                        void eventinlet_16_out1_number_set(number v) {
                            this->trigger_29_input_number_set(v);
                        }
                        
                        number msToSamps(MillisecondTime ms, number sampleRate) {
                            return ms * sampleRate * 0.001;
                        }
                        
                        MillisecondTime sampsToMs(SampleIndex samps) {
                            return samps * (this->invsr * 1000);
                        }
                        
                        Index getMaxBlockSize() const {
                            return this->maxvs;
                        }
                        
                        number getSampleRate() const {
                            return this->sr;
                        }
                        
                        bool hasFixedVectorSize() const {
                            return false;
                        }
                        
                        Index getNumInputChannels() const {
                            return 0;
                        }
                        
                        Index getNumOutputChannels() const {
                            return 0;
                        }
                        
                        void initializeObjects() {
                            this->random_02_nz_init();
                        }
                        
                        void sendOutlet(OutletIndex index, ParameterValue value) {
                            this->getEngine()->sendOutlet(this, index, value);
                        }
                        
                        void startup() {}
                        
                        void allocateDataRefs() {}
                        
                        void unjoin_02_extra_set(const list& ) {}
                        
                        void scale_06_outhigh_set(number v) {
                            this->scale_06_outhigh = v;
                        }
                        
                        void unjoin_02_out2_set(const list& v) {
                            {
                                number converted = (v->length > 0 ? v[0] : 0);
                                this->scale_06_outhigh_set(converted);
                            }
                        }
                        
                        void scale_06_outlow_set(number v) {
                            this->scale_06_outlow = v;
                        }
                        
                        void unjoin_02_out1_set(const list& v) {
                            {
                                number converted = (v->length > 0 ? v[0] : 0);
                                this->scale_06_outlow_set(converted);
                            }
                        }
                        
                        void unjoin_02_input_set(const list& v) {
                            if (v->length > 2) {
                                list tmp = {};
                        
                                for (number i = 2; i < v->length; i++) {
                                    tmp->push(v[(Index)i]);
                                }
                        
                                this->unjoin_02_extra_set(tmp);
                            }
                        
                            if (v->length > 1) {
                                list tmp = {};
                        
                                for (Index i = 1; i < 2 && i < v->length; i++) {
                                    tmp->push(v[(Index)i]);
                                }
                        
                                this->unjoin_02_out2_set(tmp);
                            }
                        
                            if (v->length > 0) {
                                list tmp = {};
                        
                                for (Index i = 0; i < 1 && i < v->length; i++) {
                                    tmp->push(v[(Index)i]);
                                }
                        
                                this->unjoin_02_out1_set(tmp);
                            }
                        }
                        
                        void trigger_29_out2_set(const list& v) {
                            this->unjoin_02_input_set(v);
                        }
                        
                        void eventoutlet_03_in1_list_set(const list& v) {
                            this->getPatcher()->updateTime(this->_currentTime);
                            this->getPatcher()->p_03_out1_list_set((list)v);
                        }
                        
                        void scale_06_out_set(const list& v) {
                            this->scale_06_out = jsCreateListCopy(v);
                            this->eventoutlet_03_in1_list_set(v);
                        }
                        
                        void scale_06_input_set(const list& v) {
                            this->scale_06_input = jsCreateListCopy(v);
                            list tmp = {};
                        
                            for (Index i = 0; i < v->length; i++) {
                                tmp->push(this->scale(
                                    v[(Index)i],
                                    this->scale_06_inlow,
                                    this->scale_06_inhigh,
                                    this->scale_06_outlow,
                                    this->scale_06_outhigh,
                                    this->scale_06_power
                                ));
                            }
                        
                            this->scale_06_out_set(tmp);
                        }
                        
                        void random_02_result_set(number v) {
                            {
                                list converted = {v};
                                this->scale_06_input_set(converted);
                            }
                        }
                        
                        void random_02_trigger_bang() {
                            this->random_02_result_set(rnbo_abs(this->random_02_nz_next()) * this->random_02_limit);
                        }
                        
                        void trigger_29_out1_bang() {
                            this->random_02_trigger_bang();
                        }
                        
                        void trigger_29_input_list_set(const list& v) {
                            this->trigger_29_out2_set(v);
                            this->trigger_29_out1_bang();
                        }
                        
                        void eventinlet_16_out1_list_set(const list& v) {
                            this->trigger_29_input_list_set(v);
                        }
                        
                        void trigger_29_input_bang_bang() {
                            list l_2 = list();
                            this->trigger_29_out2_set(l_2);
                            this->trigger_29_out1_bang();
                        }
                        
                        void trigger_29_input_number_set(number v) {
                            list l_2 = list(0);
                            l_2[0] = v;
                            this->trigger_29_out2_set(l_2);
                            this->trigger_29_out1_bang();
                        }
                        
                        void stackprotect_perform(Index n) {
                            RNBO_UNUSED(n);
                            auto __stackprotect_count = this->stackprotect_count;
                            __stackprotect_count = 0;
                            this->stackprotect_count = __stackprotect_count;
                        }
                        
                        void random_02_limit_setter(number v) {
                            if (v >= 0)
                                this->random_02_limit = v;
                        }
                        
                        void random_02_nz_reset() {
                            xoshiro_reset(
                                systemticks() + this->voice() + this->random(0, 10000),
                                this->random_02_nz_state
                            );
                        }
                        
                        void random_02_nz_init() {
                            this->random_02_nz_reset();
                        }
                        
                        void random_02_nz_seed(number v) {
                            xoshiro_reset(v, this->random_02_nz_state);
                        }
                        
                        number random_02_nz_next() {
                            return xoshiro_next(this->random_02_nz_state);
                        }
                        
                        bool stackprotect_check() {
                            this->stackprotect_count++;
                        
                            if (this->stackprotect_count > 128) {
                                console->log("STACK OVERFLOW DETECTED - stopped processing branch !");
                                return true;
                            }
                        
                            return false;
                        }
                        
                        void updateTime(MillisecondTime time) {
                            this->_currentTime = time;
                            this->sampleOffsetIntoNextAudioBuffer = (SampleIndex)(rnbo_fround(this->msToSamps(time - this->getEngine()->getCurrentTime(), this->sr)));
                        
                            if (this->sampleOffsetIntoNextAudioBuffer >= (SampleIndex)(this->vs))
                                this->sampleOffsetIntoNextAudioBuffer = (SampleIndex)(this->vs) - 1;
                        
                            if (this->sampleOffsetIntoNextAudioBuffer < 0)
                                this->sampleOffsetIntoNextAudioBuffer = 0;
                        }
                        
                        void assign_defaults()
                        {
                            random_02_limit = 1;
                            random_02_limit_setter(random_02_limit);
                            random_02_seed = 0;
                            scale_06_inlow = 0;
                            scale_06_inhigh = 1;
                            scale_06_outlow = 0;
                            scale_06_outhigh = 1;
                            scale_06_power = 1;
                            _currentTime = 0;
                            audioProcessSampleCount = 0;
                            sampleOffsetIntoNextAudioBuffer = 0;
                            zeroBuffer = nullptr;
                            dummyBuffer = nullptr;
                            didAllocateSignals = 0;
                            vs = 0;
                            maxvs = 0;
                            sr = 44100;
                            invsr = 0.00002267573696;
                            stackprotect_count = 0;
                            _voiceIndex = 0;
                            _noteNumber = 0;
                            isMuted = 1;
                            parameterOffset = 0;
                        }
                        
                        // member variables
                        
                            number random_02_limit;
                            number random_02_seed;
                            list scale_06_input;
                            number scale_06_inlow;
                            number scale_06_inhigh;
                            number scale_06_outlow;
                            number scale_06_outhigh;
                            number scale_06_power;
                            list scale_06_out;
                            MillisecondTime _currentTime;
                            UInt64 audioProcessSampleCount;
                            SampleIndex sampleOffsetIntoNextAudioBuffer;
                            signal zeroBuffer;
                            signal dummyBuffer;
                            bool didAllocateSignals;
                            Index vs;
                            Index maxvs;
                            number sr;
                            number invsr;
                            UInt random_02_nz_state[4] = { };
                            number stackprotect_count;
                            Index _voiceIndex;
                            Int _noteNumber;
                            Index isMuted;
                            ParameterIndex parameterOffset;
                        
            };
            
            class RNBOSubpatcher_638 : public PatcherInterfaceImpl {
                        
                        friend class RNBOSubpatcher_651;
                        friend class LoFiDrifter;
                        
                        public:
                        
                        RNBOSubpatcher_638()
                        {
                        }
                        
                        ~RNBOSubpatcher_638()
                        {
                        }
                        
                        virtual RNBOSubpatcher_651* getPatcher() const {
                            return static_cast<RNBOSubpatcher_651 *>(_parentPatcher);
                        }
                        
                        LoFiDrifter* getTopLevelPatcher() {
                            return this->getPatcher()->getTopLevelPatcher();
                        }
                        
                        void cancelClockEvents()
                        {
                        }
                        
                        Index voice() {
                            return this->_voiceIndex;
                        }
                        
                        number random(number low, number high) {
                            number range = high - low;
                            return globalrandom() * range + low;
                        }
                        
                        inline number safediv(number num, number denom) {
                            return (denom == 0.0 ? 0.0 : num / denom);
                        }
                        
                        number safepow(number base, number exponent) {
                            return fixnan(rnbo_pow(base, exponent));
                        }
                        
                        number scale(
                            number x,
                            number lowin,
                            number hiin,
                            number lowout,
                            number highout,
                            number pow
                        ) {
                            auto inscale = this->safediv(1., hiin - lowin);
                            number outdiff = highout - lowout;
                            number value = (x - lowin) * inscale;
                        
                            if (pow != 1) {
                                if (value > 0)
                                    value = this->safepow(value, pow);
                                else
                                    value = -this->safepow(-value, pow);
                            }
                        
                            value = value * outdiff + lowout;
                            return value;
                        }
                        
                        Index getNumMidiInputPorts() const {
                            return 0;
                        }
                        
                        void processMidiEvent(MillisecondTime , int , ConstByteArray , Index ) {}
                        
                        Index getNumMidiOutputPorts() const {
                            return 0;
                        }
                        
                        void process(
                            const SampleValue * const* inputs,
                            Index numInputs,
                            SampleValue * const* outputs,
                            Index numOutputs,
                            Index n
                        ) {
                            RNBO_UNUSED(numOutputs);
                            RNBO_UNUSED(outputs);
                            RNBO_UNUSED(numInputs);
                            RNBO_UNUSED(inputs);
                            this->vs = n;
                            this->updateTime(this->getEngine()->getCurrentTime());
                            this->stackprotect_perform(n);
                            this->audioProcessSampleCount += this->vs;
                        }
                        
                        void prepareToProcess(number sampleRate, Index maxBlockSize, bool force) {
                            if (this->maxvs < maxBlockSize || !this->didAllocateSignals) {
                                this->zeroBuffer = resizeSignal(this->zeroBuffer, this->maxvs, maxBlockSize);
                                this->dummyBuffer = resizeSignal(this->dummyBuffer, this->maxvs, maxBlockSize);
                                this->didAllocateSignals = true;
                            }
                        
                            const bool sampleRateChanged = sampleRate != this->sr;
                            const bool maxvsChanged = maxBlockSize != this->maxvs;
                            const bool forceDSPSetup = sampleRateChanged || maxvsChanged || force;
                        
                            if (sampleRateChanged || maxvsChanged) {
                                this->vs = maxBlockSize;
                                this->maxvs = maxBlockSize;
                                this->sr = sampleRate;
                                this->invsr = 1 / sampleRate;
                            }
                        
                            RNBO_UNUSED(forceDSPSetup);
                        
                            if (sampleRateChanged)
                                this->onSampleRateChanged(sampleRate);
                        }
                        
                        void setProbingTarget(MessageTag id) {
                            switch (id) {
                            default:
                                {
                                this->setProbingIndex(-1);
                                break;
                                }
                            }
                        }
                        
                        void setProbingIndex(ProbingIndex ) {}
                        
                        Index getProbingChannels(MessageTag outletId) const {
                            RNBO_UNUSED(outletId);
                            return 0;
                        }
                        
                        Index getIsMuted()  {
                            return this->isMuted;
                        }
                        
                        void setIsMuted(Index v)  {
                            this->isMuted = v;
                        }
                        
                        void onSampleRateChanged(double ) {}
                        
                        Index getPatcherSerial() const {
                            return 0;
                        }
                        
                        void getState(PatcherStateInterface& ) {}
                        
                        void setState() {}
                        
                        void getPreset(PatcherStateInterface& ) {}
                        
                        void setParameterValue(ParameterIndex , ParameterValue , MillisecondTime ) {}
                        
                        void processParameterEvent(ParameterIndex index, ParameterValue value, MillisecondTime time) {
                            this->setParameterValue(index, value, time);
                        }
                        
                        void processParameterBangEvent(ParameterIndex index, MillisecondTime time) {
                            this->setParameterValue(index, this->getParameterValue(index), time);
                        }
                        
                        void processNormalizedParameterEvent(ParameterIndex index, ParameterValue value, MillisecondTime time) {
                            this->setParameterValueNormalized(index, value, time);
                        }
                        
                        ParameterValue getParameterValue(ParameterIndex index)  {
                            switch (index) {
                            default:
                                {
                                return 0;
                                }
                            }
                        }
                        
                        ParameterIndex getNumSignalInParameters() const {
                            return 0;
                        }
                        
                        ParameterIndex getNumSignalOutParameters() const {
                            return 0;
                        }
                        
                        ParameterIndex getNumParameters() const {
                            return 0;
                        }
                        
                        ConstCharPointer getParameterName(ParameterIndex index) const {
                            switch (index) {
                            default:
                                {
                                return "bogus";
                                }
                            }
                        }
                        
                        ConstCharPointer getParameterId(ParameterIndex index) const {
                            switch (index) {
                            default:
                                {
                                return "bogus";
                                }
                            }
                        }
                        
                        void getParameterInfo(ParameterIndex , ParameterInfo * ) const {}
                        
                        void sendParameter(ParameterIndex index, bool ignoreValue) {
                            this->getPatcher()->sendParameter(index + this->parameterOffset, ignoreValue);
                        }
                        
                        void setParameterOffset(ParameterIndex offset) {
                            this->parameterOffset = offset;
                        }
                        
                        ParameterValue applyStepsToNormalizedParameterValue(ParameterValue normalizedValue, int steps) const {
                            if (steps == 1) {
                                if (normalizedValue > 0) {
                                    normalizedValue = 1.;
                                }
                            } else {
                                ParameterValue oneStep = (number)1. / (steps - 1);
                                ParameterValue numberOfSteps = rnbo_fround(normalizedValue / oneStep * 1 / (number)1) * (number)1;
                                normalizedValue = numberOfSteps * oneStep;
                            }
                        
                            return normalizedValue;
                        }
                        
                        ParameterValue convertToNormalizedParameterValue(ParameterIndex index, ParameterValue value) const {
                            switch (index) {
                            default:
                                {
                                return value;
                                }
                            }
                        }
                        
                        ParameterValue convertFromNormalizedParameterValue(ParameterIndex index, ParameterValue value) const {
                            value = (value < 0 ? 0 : (value > 1 ? 1 : value));
                        
                            switch (index) {
                            default:
                                {
                                return value;
                                }
                            }
                        }
                        
                        ParameterValue constrainParameterValue(ParameterIndex index, ParameterValue value) const {
                            switch (index) {
                            default:
                                {
                                return value;
                                }
                            }
                        }
                        
                        void scheduleParamInit(ParameterIndex index, Index order) {
                            this->getPatcher()->scheduleParamInit(index + this->parameterOffset, order);
                        }
                        
                        void processClockEvent(MillisecondTime , ClockId , bool , ParameterValue ) {}
                        
                        void processOutletAtCurrentTime(EngineLink* , OutletIndex , ParameterValue ) {}
                        
                        void processOutletEvent(
                            EngineLink* sender,
                            OutletIndex index,
                            ParameterValue value,
                            MillisecondTime time
                        ) {
                            this->updateTime(time);
                            this->processOutletAtCurrentTime(sender, index, value);
                        }
                        
                        void processNumMessage(MessageTag , MessageTag , MillisecondTime , number ) {}
                        
                        void processListMessage(MessageTag , MessageTag , MillisecondTime , const list& ) {}
                        
                        void processBangMessage(MessageTag , MessageTag , MillisecondTime ) {}
                        
                        MessageTagInfo resolveTag(MessageTag tag) const {
                            switch (tag) {
                        
                            }
                        
                            return nullptr;
                        }
                        
                        DataRef* getDataRef(DataRefIndex index)  {
                            switch (index) {
                            default:
                                {
                                return nullptr;
                                }
                            }
                        }
                        
                        DataRefIndex getNumDataRefs() const {
                            return 0;
                        }
                        
                        void fillDataRef(DataRefIndex , DataRef& ) {}
                        
                        void processDataViewUpdate(DataRefIndex , MillisecondTime ) {}
                        
                        void initialize() {
                            this->assign_defaults();
                            this->setState();
                        }
                        
                        protected:
                        
                        void eventinlet_17_out1_bang_bang() {
                            this->trigger_30_input_bang_bang();
                        }
                        
                        void eventinlet_17_out1_number_set(number v) {
                            this->trigger_30_input_number_set(v);
                        }
                        
                        number msToSamps(MillisecondTime ms, number sampleRate) {
                            return ms * sampleRate * 0.001;
                        }
                        
                        MillisecondTime sampsToMs(SampleIndex samps) {
                            return samps * (this->invsr * 1000);
                        }
                        
                        Index getMaxBlockSize() const {
                            return this->maxvs;
                        }
                        
                        number getSampleRate() const {
                            return this->sr;
                        }
                        
                        bool hasFixedVectorSize() const {
                            return false;
                        }
                        
                        Index getNumInputChannels() const {
                            return 0;
                        }
                        
                        Index getNumOutputChannels() const {
                            return 0;
                        }
                        
                        void initializeObjects() {
                            this->random_03_nz_init();
                        }
                        
                        void sendOutlet(OutletIndex index, ParameterValue value) {
                            this->getEngine()->sendOutlet(this, index, value);
                        }
                        
                        void startup() {}
                        
                        void allocateDataRefs() {}
                        
                        void unjoin_03_extra_set(const list& ) {}
                        
                        void scale_07_outhigh_set(number v) {
                            this->scale_07_outhigh = v;
                        }
                        
                        void unjoin_03_out2_set(const list& v) {
                            {
                                number converted = (v->length > 0 ? v[0] : 0);
                                this->scale_07_outhigh_set(converted);
                            }
                        }
                        
                        void scale_07_outlow_set(number v) {
                            this->scale_07_outlow = v;
                        }
                        
                        void unjoin_03_out1_set(const list& v) {
                            {
                                number converted = (v->length > 0 ? v[0] : 0);
                                this->scale_07_outlow_set(converted);
                            }
                        }
                        
                        void unjoin_03_input_set(const list& v) {
                            if (v->length > 2) {
                                list tmp = {};
                        
                                for (number i = 2; i < v->length; i++) {
                                    tmp->push(v[(Index)i]);
                                }
                        
                                this->unjoin_03_extra_set(tmp);
                            }
                        
                            if (v->length > 1) {
                                list tmp = {};
                        
                                for (Index i = 1; i < 2 && i < v->length; i++) {
                                    tmp->push(v[(Index)i]);
                                }
                        
                                this->unjoin_03_out2_set(tmp);
                            }
                        
                            if (v->length > 0) {
                                list tmp = {};
                        
                                for (Index i = 0; i < 1 && i < v->length; i++) {
                                    tmp->push(v[(Index)i]);
                                }
                        
                                this->unjoin_03_out1_set(tmp);
                            }
                        }
                        
                        void trigger_30_out2_set(const list& v) {
                            this->unjoin_03_input_set(v);
                        }
                        
                        void eventoutlet_04_in1_list_set(const list& v) {
                            this->getPatcher()->updateTime(this->_currentTime);
                            this->getPatcher()->p_04_out1_list_set((list)v);
                        }
                        
                        void scale_07_out_set(const list& v) {
                            this->scale_07_out = jsCreateListCopy(v);
                            this->eventoutlet_04_in1_list_set(v);
                        }
                        
                        void scale_07_input_set(const list& v) {
                            this->scale_07_input = jsCreateListCopy(v);
                            list tmp = {};
                        
                            for (Index i = 0; i < v->length; i++) {
                                tmp->push(this->scale(
                                    v[(Index)i],
                                    this->scale_07_inlow,
                                    this->scale_07_inhigh,
                                    this->scale_07_outlow,
                                    this->scale_07_outhigh,
                                    this->scale_07_power
                                ));
                            }
                        
                            this->scale_07_out_set(tmp);
                        }
                        
                        void random_03_result_set(number v) {
                            {
                                list converted = {v};
                                this->scale_07_input_set(converted);
                            }
                        }
                        
                        void random_03_trigger_bang() {
                            this->random_03_result_set(rnbo_abs(this->random_03_nz_next()) * this->random_03_limit);
                        }
                        
                        void trigger_30_out1_bang() {
                            this->random_03_trigger_bang();
                        }
                        
                        void trigger_30_input_list_set(const list& v) {
                            this->trigger_30_out2_set(v);
                            this->trigger_30_out1_bang();
                        }
                        
                        void eventinlet_17_out1_list_set(const list& v) {
                            this->trigger_30_input_list_set(v);
                        }
                        
                        void trigger_30_input_bang_bang() {
                            list l_2 = list();
                            this->trigger_30_out2_set(l_2);
                            this->trigger_30_out1_bang();
                        }
                        
                        void trigger_30_input_number_set(number v) {
                            list l_2 = list(0);
                            l_2[0] = v;
                            this->trigger_30_out2_set(l_2);
                            this->trigger_30_out1_bang();
                        }
                        
                        void stackprotect_perform(Index n) {
                            RNBO_UNUSED(n);
                            auto __stackprotect_count = this->stackprotect_count;
                            __stackprotect_count = 0;
                            this->stackprotect_count = __stackprotect_count;
                        }
                        
                        void random_03_limit_setter(number v) {
                            if (v >= 0)
                                this->random_03_limit = v;
                        }
                        
                        void random_03_nz_reset() {
                            xoshiro_reset(
                                systemticks() + this->voice() + this->random(0, 10000),
                                this->random_03_nz_state
                            );
                        }
                        
                        void random_03_nz_init() {
                            this->random_03_nz_reset();
                        }
                        
                        void random_03_nz_seed(number v) {
                            xoshiro_reset(v, this->random_03_nz_state);
                        }
                        
                        number random_03_nz_next() {
                            return xoshiro_next(this->random_03_nz_state);
                        }
                        
                        bool stackprotect_check() {
                            this->stackprotect_count++;
                        
                            if (this->stackprotect_count > 128) {
                                console->log("STACK OVERFLOW DETECTED - stopped processing branch !");
                                return true;
                            }
                        
                            return false;
                        }
                        
                        void updateTime(MillisecondTime time) {
                            this->_currentTime = time;
                            this->sampleOffsetIntoNextAudioBuffer = (SampleIndex)(rnbo_fround(this->msToSamps(time - this->getEngine()->getCurrentTime(), this->sr)));
                        
                            if (this->sampleOffsetIntoNextAudioBuffer >= (SampleIndex)(this->vs))
                                this->sampleOffsetIntoNextAudioBuffer = (SampleIndex)(this->vs) - 1;
                        
                            if (this->sampleOffsetIntoNextAudioBuffer < 0)
                                this->sampleOffsetIntoNextAudioBuffer = 0;
                        }
                        
                        void assign_defaults()
                        {
                            random_03_limit = 1;
                            random_03_limit_setter(random_03_limit);
                            random_03_seed = 0;
                            scale_07_inlow = 0;
                            scale_07_inhigh = 1;
                            scale_07_outlow = 0;
                            scale_07_outhigh = 1;
                            scale_07_power = 1;
                            _currentTime = 0;
                            audioProcessSampleCount = 0;
                            sampleOffsetIntoNextAudioBuffer = 0;
                            zeroBuffer = nullptr;
                            dummyBuffer = nullptr;
                            didAllocateSignals = 0;
                            vs = 0;
                            maxvs = 0;
                            sr = 44100;
                            invsr = 0.00002267573696;
                            stackprotect_count = 0;
                            _voiceIndex = 0;
                            _noteNumber = 0;
                            isMuted = 1;
                            parameterOffset = 0;
                        }
                        
                        // member variables
                        
                            number random_03_limit;
                            number random_03_seed;
                            list scale_07_input;
                            number scale_07_inlow;
                            number scale_07_inhigh;
                            number scale_07_outlow;
                            number scale_07_outhigh;
                            number scale_07_power;
                            list scale_07_out;
                            MillisecondTime _currentTime;
                            UInt64 audioProcessSampleCount;
                            SampleIndex sampleOffsetIntoNextAudioBuffer;
                            signal zeroBuffer;
                            signal dummyBuffer;
                            bool didAllocateSignals;
                            Index vs;
                            Index maxvs;
                            number sr;
                            number invsr;
                            UInt random_03_nz_state[4] = { };
                            number stackprotect_count;
                            Index _voiceIndex;
                            Int _noteNumber;
                            Index isMuted;
                            ParameterIndex parameterOffset;
                        
            };
            
            class RNBOSubpatcher_639 : public PatcherInterfaceImpl {
                        
                        friend class RNBOSubpatcher_651;
                        friend class LoFiDrifter;
                        
                        public:
                        
                        RNBOSubpatcher_639()
                        {
                        }
                        
                        ~RNBOSubpatcher_639()
                        {
                        }
                        
                        virtual RNBOSubpatcher_651* getPatcher() const {
                            return static_cast<RNBOSubpatcher_651 *>(_parentPatcher);
                        }
                        
                        LoFiDrifter* getTopLevelPatcher() {
                            return this->getPatcher()->getTopLevelPatcher();
                        }
                        
                        void cancelClockEvents()
                        {
                        }
                        
                        Index voice() {
                            return this->_voiceIndex;
                        }
                        
                        number random(number low, number high) {
                            number range = high - low;
                            return globalrandom() * range + low;
                        }
                        
                        inline number safediv(number num, number denom) {
                            return (denom == 0.0 ? 0.0 : num / denom);
                        }
                        
                        number safepow(number base, number exponent) {
                            return fixnan(rnbo_pow(base, exponent));
                        }
                        
                        number scale(
                            number x,
                            number lowin,
                            number hiin,
                            number lowout,
                            number highout,
                            number pow
                        ) {
                            auto inscale = this->safediv(1., hiin - lowin);
                            number outdiff = highout - lowout;
                            number value = (x - lowin) * inscale;
                        
                            if (pow != 1) {
                                if (value > 0)
                                    value = this->safepow(value, pow);
                                else
                                    value = -this->safepow(-value, pow);
                            }
                        
                            value = value * outdiff + lowout;
                            return value;
                        }
                        
                        Index getNumMidiInputPorts() const {
                            return 0;
                        }
                        
                        void processMidiEvent(MillisecondTime , int , ConstByteArray , Index ) {}
                        
                        Index getNumMidiOutputPorts() const {
                            return 0;
                        }
                        
                        void process(
                            const SampleValue * const* inputs,
                            Index numInputs,
                            SampleValue * const* outputs,
                            Index numOutputs,
                            Index n
                        ) {
                            RNBO_UNUSED(numOutputs);
                            RNBO_UNUSED(outputs);
                            RNBO_UNUSED(numInputs);
                            RNBO_UNUSED(inputs);
                            this->vs = n;
                            this->updateTime(this->getEngine()->getCurrentTime());
                            this->stackprotect_perform(n);
                            this->audioProcessSampleCount += this->vs;
                        }
                        
                        void prepareToProcess(number sampleRate, Index maxBlockSize, bool force) {
                            if (this->maxvs < maxBlockSize || !this->didAllocateSignals) {
                                this->zeroBuffer = resizeSignal(this->zeroBuffer, this->maxvs, maxBlockSize);
                                this->dummyBuffer = resizeSignal(this->dummyBuffer, this->maxvs, maxBlockSize);
                                this->didAllocateSignals = true;
                            }
                        
                            const bool sampleRateChanged = sampleRate != this->sr;
                            const bool maxvsChanged = maxBlockSize != this->maxvs;
                            const bool forceDSPSetup = sampleRateChanged || maxvsChanged || force;
                        
                            if (sampleRateChanged || maxvsChanged) {
                                this->vs = maxBlockSize;
                                this->maxvs = maxBlockSize;
                                this->sr = sampleRate;
                                this->invsr = 1 / sampleRate;
                            }
                        
                            RNBO_UNUSED(forceDSPSetup);
                        
                            if (sampleRateChanged)
                                this->onSampleRateChanged(sampleRate);
                        }
                        
                        void setProbingTarget(MessageTag id) {
                            switch (id) {
                            default:
                                {
                                this->setProbingIndex(-1);
                                break;
                                }
                            }
                        }
                        
                        void setProbingIndex(ProbingIndex ) {}
                        
                        Index getProbingChannels(MessageTag outletId) const {
                            RNBO_UNUSED(outletId);
                            return 0;
                        }
                        
                        Index getIsMuted()  {
                            return this->isMuted;
                        }
                        
                        void setIsMuted(Index v)  {
                            this->isMuted = v;
                        }
                        
                        void onSampleRateChanged(double ) {}
                        
                        Index getPatcherSerial() const {
                            return 0;
                        }
                        
                        void getState(PatcherStateInterface& ) {}
                        
                        void setState() {}
                        
                        void getPreset(PatcherStateInterface& ) {}
                        
                        void setParameterValue(ParameterIndex , ParameterValue , MillisecondTime ) {}
                        
                        void processParameterEvent(ParameterIndex index, ParameterValue value, MillisecondTime time) {
                            this->setParameterValue(index, value, time);
                        }
                        
                        void processParameterBangEvent(ParameterIndex index, MillisecondTime time) {
                            this->setParameterValue(index, this->getParameterValue(index), time);
                        }
                        
                        void processNormalizedParameterEvent(ParameterIndex index, ParameterValue value, MillisecondTime time) {
                            this->setParameterValueNormalized(index, value, time);
                        }
                        
                        ParameterValue getParameterValue(ParameterIndex index)  {
                            switch (index) {
                            default:
                                {
                                return 0;
                                }
                            }
                        }
                        
                        ParameterIndex getNumSignalInParameters() const {
                            return 0;
                        }
                        
                        ParameterIndex getNumSignalOutParameters() const {
                            return 0;
                        }
                        
                        ParameterIndex getNumParameters() const {
                            return 0;
                        }
                        
                        ConstCharPointer getParameterName(ParameterIndex index) const {
                            switch (index) {
                            default:
                                {
                                return "bogus";
                                }
                            }
                        }
                        
                        ConstCharPointer getParameterId(ParameterIndex index) const {
                            switch (index) {
                            default:
                                {
                                return "bogus";
                                }
                            }
                        }
                        
                        void getParameterInfo(ParameterIndex , ParameterInfo * ) const {}
                        
                        void sendParameter(ParameterIndex index, bool ignoreValue) {
                            this->getPatcher()->sendParameter(index + this->parameterOffset, ignoreValue);
                        }
                        
                        void setParameterOffset(ParameterIndex offset) {
                            this->parameterOffset = offset;
                        }
                        
                        ParameterValue applyStepsToNormalizedParameterValue(ParameterValue normalizedValue, int steps) const {
                            if (steps == 1) {
                                if (normalizedValue > 0) {
                                    normalizedValue = 1.;
                                }
                            } else {
                                ParameterValue oneStep = (number)1. / (steps - 1);
                                ParameterValue numberOfSteps = rnbo_fround(normalizedValue / oneStep * 1 / (number)1) * (number)1;
                                normalizedValue = numberOfSteps * oneStep;
                            }
                        
                            return normalizedValue;
                        }
                        
                        ParameterValue convertToNormalizedParameterValue(ParameterIndex index, ParameterValue value) const {
                            switch (index) {
                            default:
                                {
                                return value;
                                }
                            }
                        }
                        
                        ParameterValue convertFromNormalizedParameterValue(ParameterIndex index, ParameterValue value) const {
                            value = (value < 0 ? 0 : (value > 1 ? 1 : value));
                        
                            switch (index) {
                            default:
                                {
                                return value;
                                }
                            }
                        }
                        
                        ParameterValue constrainParameterValue(ParameterIndex index, ParameterValue value) const {
                            switch (index) {
                            default:
                                {
                                return value;
                                }
                            }
                        }
                        
                        void scheduleParamInit(ParameterIndex index, Index order) {
                            this->getPatcher()->scheduleParamInit(index + this->parameterOffset, order);
                        }
                        
                        void processClockEvent(MillisecondTime , ClockId , bool , ParameterValue ) {}
                        
                        void processOutletAtCurrentTime(EngineLink* , OutletIndex , ParameterValue ) {}
                        
                        void processOutletEvent(
                            EngineLink* sender,
                            OutletIndex index,
                            ParameterValue value,
                            MillisecondTime time
                        ) {
                            this->updateTime(time);
                            this->processOutletAtCurrentTime(sender, index, value);
                        }
                        
                        void processNumMessage(MessageTag , MessageTag , MillisecondTime , number ) {}
                        
                        void processListMessage(MessageTag , MessageTag , MillisecondTime , const list& ) {}
                        
                        void processBangMessage(MessageTag , MessageTag , MillisecondTime ) {}
                        
                        MessageTagInfo resolveTag(MessageTag tag) const {
                            switch (tag) {
                        
                            }
                        
                            return nullptr;
                        }
                        
                        DataRef* getDataRef(DataRefIndex index)  {
                            switch (index) {
                            default:
                                {
                                return nullptr;
                                }
                            }
                        }
                        
                        DataRefIndex getNumDataRefs() const {
                            return 0;
                        }
                        
                        void fillDataRef(DataRefIndex , DataRef& ) {}
                        
                        void processDataViewUpdate(DataRefIndex , MillisecondTime ) {}
                        
                        void initialize() {
                            this->assign_defaults();
                            this->setState();
                        }
                        
                        protected:
                        
                        void eventinlet_18_out1_bang_bang() {
                            this->trigger_31_input_bang_bang();
                        }
                        
                        void eventinlet_18_out1_number_set(number v) {
                            this->trigger_31_input_number_set(v);
                        }
                        
                        number msToSamps(MillisecondTime ms, number sampleRate) {
                            return ms * sampleRate * 0.001;
                        }
                        
                        MillisecondTime sampsToMs(SampleIndex samps) {
                            return samps * (this->invsr * 1000);
                        }
                        
                        Index getMaxBlockSize() const {
                            return this->maxvs;
                        }
                        
                        number getSampleRate() const {
                            return this->sr;
                        }
                        
                        bool hasFixedVectorSize() const {
                            return false;
                        }
                        
                        Index getNumInputChannels() const {
                            return 0;
                        }
                        
                        Index getNumOutputChannels() const {
                            return 0;
                        }
                        
                        void initializeObjects() {
                            this->random_04_nz_init();
                        }
                        
                        void sendOutlet(OutletIndex index, ParameterValue value) {
                            this->getEngine()->sendOutlet(this, index, value);
                        }
                        
                        void startup() {}
                        
                        void allocateDataRefs() {}
                        
                        void unjoin_04_extra_set(const list& ) {}
                        
                        void scale_08_outhigh_set(number v) {
                            this->scale_08_outhigh = v;
                        }
                        
                        void unjoin_04_out2_set(const list& v) {
                            {
                                number converted = (v->length > 0 ? v[0] : 0);
                                this->scale_08_outhigh_set(converted);
                            }
                        }
                        
                        void scale_08_outlow_set(number v) {
                            this->scale_08_outlow = v;
                        }
                        
                        void unjoin_04_out1_set(const list& v) {
                            {
                                number converted = (v->length > 0 ? v[0] : 0);
                                this->scale_08_outlow_set(converted);
                            }
                        }
                        
                        void unjoin_04_input_set(const list& v) {
                            if (v->length > 2) {
                                list tmp = {};
                        
                                for (number i = 2; i < v->length; i++) {
                                    tmp->push(v[(Index)i]);
                                }
                        
                                this->unjoin_04_extra_set(tmp);
                            }
                        
                            if (v->length > 1) {
                                list tmp = {};
                        
                                for (Index i = 1; i < 2 && i < v->length; i++) {
                                    tmp->push(v[(Index)i]);
                                }
                        
                                this->unjoin_04_out2_set(tmp);
                            }
                        
                            if (v->length > 0) {
                                list tmp = {};
                        
                                for (Index i = 0; i < 1 && i < v->length; i++) {
                                    tmp->push(v[(Index)i]);
                                }
                        
                                this->unjoin_04_out1_set(tmp);
                            }
                        }
                        
                        void trigger_31_out2_set(const list& v) {
                            this->unjoin_04_input_set(v);
                        }
                        
                        void eventoutlet_05_in1_list_set(const list& v) {
                            this->getPatcher()->updateTime(this->_currentTime);
                            this->getPatcher()->p_05_out1_list_set((list)v);
                        }
                        
                        void scale_08_out_set(const list& v) {
                            this->scale_08_out = jsCreateListCopy(v);
                            this->eventoutlet_05_in1_list_set(v);
                        }
                        
                        void scale_08_input_set(const list& v) {
                            this->scale_08_input = jsCreateListCopy(v);
                            list tmp = {};
                        
                            for (Index i = 0; i < v->length; i++) {
                                tmp->push(this->scale(
                                    v[(Index)i],
                                    this->scale_08_inlow,
                                    this->scale_08_inhigh,
                                    this->scale_08_outlow,
                                    this->scale_08_outhigh,
                                    this->scale_08_power
                                ));
                            }
                        
                            this->scale_08_out_set(tmp);
                        }
                        
                        void random_04_result_set(number v) {
                            {
                                list converted = {v};
                                this->scale_08_input_set(converted);
                            }
                        }
                        
                        void random_04_trigger_bang() {
                            this->random_04_result_set(rnbo_abs(this->random_04_nz_next()) * this->random_04_limit);
                        }
                        
                        void trigger_31_out1_bang() {
                            this->random_04_trigger_bang();
                        }
                        
                        void trigger_31_input_list_set(const list& v) {
                            this->trigger_31_out2_set(v);
                            this->trigger_31_out1_bang();
                        }
                        
                        void eventinlet_18_out1_list_set(const list& v) {
                            this->trigger_31_input_list_set(v);
                        }
                        
                        void trigger_31_input_bang_bang() {
                            list l_2 = list();
                            this->trigger_31_out2_set(l_2);
                            this->trigger_31_out1_bang();
                        }
                        
                        void trigger_31_input_number_set(number v) {
                            list l_2 = list(0);
                            l_2[0] = v;
                            this->trigger_31_out2_set(l_2);
                            this->trigger_31_out1_bang();
                        }
                        
                        void stackprotect_perform(Index n) {
                            RNBO_UNUSED(n);
                            auto __stackprotect_count = this->stackprotect_count;
                            __stackprotect_count = 0;
                            this->stackprotect_count = __stackprotect_count;
                        }
                        
                        void random_04_limit_setter(number v) {
                            if (v >= 0)
                                this->random_04_limit = v;
                        }
                        
                        void random_04_nz_reset() {
                            xoshiro_reset(
                                systemticks() + this->voice() + this->random(0, 10000),
                                this->random_04_nz_state
                            );
                        }
                        
                        void random_04_nz_init() {
                            this->random_04_nz_reset();
                        }
                        
                        void random_04_nz_seed(number v) {
                            xoshiro_reset(v, this->random_04_nz_state);
                        }
                        
                        number random_04_nz_next() {
                            return xoshiro_next(this->random_04_nz_state);
                        }
                        
                        bool stackprotect_check() {
                            this->stackprotect_count++;
                        
                            if (this->stackprotect_count > 128) {
                                console->log("STACK OVERFLOW DETECTED - stopped processing branch !");
                                return true;
                            }
                        
                            return false;
                        }
                        
                        void updateTime(MillisecondTime time) {
                            this->_currentTime = time;
                            this->sampleOffsetIntoNextAudioBuffer = (SampleIndex)(rnbo_fround(this->msToSamps(time - this->getEngine()->getCurrentTime(), this->sr)));
                        
                            if (this->sampleOffsetIntoNextAudioBuffer >= (SampleIndex)(this->vs))
                                this->sampleOffsetIntoNextAudioBuffer = (SampleIndex)(this->vs) - 1;
                        
                            if (this->sampleOffsetIntoNextAudioBuffer < 0)
                                this->sampleOffsetIntoNextAudioBuffer = 0;
                        }
                        
                        void assign_defaults()
                        {
                            random_04_limit = 1;
                            random_04_limit_setter(random_04_limit);
                            random_04_seed = 0;
                            scale_08_inlow = 0;
                            scale_08_inhigh = 1;
                            scale_08_outlow = 0;
                            scale_08_outhigh = 1;
                            scale_08_power = 1;
                            _currentTime = 0;
                            audioProcessSampleCount = 0;
                            sampleOffsetIntoNextAudioBuffer = 0;
                            zeroBuffer = nullptr;
                            dummyBuffer = nullptr;
                            didAllocateSignals = 0;
                            vs = 0;
                            maxvs = 0;
                            sr = 44100;
                            invsr = 0.00002267573696;
                            stackprotect_count = 0;
                            _voiceIndex = 0;
                            _noteNumber = 0;
                            isMuted = 1;
                            parameterOffset = 0;
                        }
                        
                        // member variables
                        
                            number random_04_limit;
                            number random_04_seed;
                            list scale_08_input;
                            number scale_08_inlow;
                            number scale_08_inhigh;
                            number scale_08_outlow;
                            number scale_08_outhigh;
                            number scale_08_power;
                            list scale_08_out;
                            MillisecondTime _currentTime;
                            UInt64 audioProcessSampleCount;
                            SampleIndex sampleOffsetIntoNextAudioBuffer;
                            signal zeroBuffer;
                            signal dummyBuffer;
                            bool didAllocateSignals;
                            Index vs;
                            Index maxvs;
                            number sr;
                            number invsr;
                            UInt random_04_nz_state[4] = { };
                            number stackprotect_count;
                            Index _voiceIndex;
                            Int _noteNumber;
                            Index isMuted;
                            ParameterIndex parameterOffset;
                        
            };
            
            RNBOSubpatcher_651()
            {
            }
            
            ~RNBOSubpatcher_651()
            {
                delete this->p_01;
                delete this->p_02;
                delete this->p_03;
                delete this->p_04;
                delete this->p_05;
            }
            
            virtual RNBOSubpatcher_655* getPatcher() const {
                return static_cast<RNBOSubpatcher_655 *>(_parentPatcher);
            }
            
            LoFiDrifter* getTopLevelPatcher() {
                return this->getPatcher()->getTopLevelPatcher();
            }
            
            void cancelClockEvents()
            {
                getEngine()->flushClockEvents(this, 892732297, false);
                getEngine()->flushClockEvents(this, 1935387534, false);
            }
            
            inline number safediv(number num, number denom) {
                return (denom == 0.0 ? 0.0 : num / denom);
            }
            
            number maximum(number x, number y) {
                return (x < y ? y : x);
            }
            
            MillisecondTime currenttime() {
                return this->_currentTime;
            }
            
            number safepow(number base, number exponent) {
                return fixnan(rnbo_pow(base, exponent));
            }
            
            number scale(
                number x,
                number lowin,
                number hiin,
                number lowout,
                number highout,
                number pow
            ) {
                auto inscale = this->safediv(1., hiin - lowin);
                number outdiff = highout - lowout;
                number value = (x - lowin) * inscale;
            
                if (pow != 1) {
                    if (value > 0)
                        value = this->safepow(value, pow);
                    else
                        value = -this->safepow(-value, pow);
                }
            
                value = value * outdiff + lowout;
                return value;
            }
            
            Index voice() {
                return this->_voiceIndex;
            }
            
            number random(number low, number high) {
                number range = high - low;
                return globalrandom() * range + low;
            }
            
            Index getNumMidiInputPorts() const {
                return 0;
            }
            
            void processMidiEvent(MillisecondTime , int , ConstByteArray , Index ) {}
            
            Index getNumMidiOutputPorts() const {
                return 0;
            }
            
            void process(
                const SampleValue * const* inputs,
                Index numInputs,
                SampleValue * const* outputs,
                Index numOutputs,
                Index n
            ) {
                RNBO_UNUSED(numInputs);
                RNBO_UNUSED(inputs);
                this->vs = n;
                this->updateTime(this->getEngine()->getCurrentTime());
                SampleValue * out1 = (numOutputs >= 1 && outputs[0] ? outputs[0] : this->dummyBuffer);
                this->p_01_perform(n);
                this->p_02_perform(this->signals[0], n);
            
                this->slide_tilde_03_perform(
                    this->signals[0],
                    this->slide_tilde_03_up,
                    this->slide_tilde_03_down,
                    this->signals[1],
                    n
                );
            
                this->dspexpr_22_perform(this->signals[1], this->dspexpr_22_in2, this->signals[0], n);
                this->dspexpr_21_perform(this->signals[0], this->dspexpr_21_in2, this->dspexpr_21_in3, out1, n);
                this->p_03_perform(n);
                this->p_04_perform(n);
                this->p_05_perform(n);
                this->stackprotect_perform(n);
                this->audioProcessSampleCount += this->vs;
            }
            
            void prepareToProcess(number sampleRate, Index maxBlockSize, bool force) {
                if (this->maxvs < maxBlockSize || !this->didAllocateSignals) {
                    Index i;
            
                    for (i = 0; i < 2; i++) {
                        this->signals[i] = resizeSignal(this->signals[i], this->maxvs, maxBlockSize);
                    }
            
                    this->zeroBuffer = resizeSignal(this->zeroBuffer, this->maxvs, maxBlockSize);
                    this->dummyBuffer = resizeSignal(this->dummyBuffer, this->maxvs, maxBlockSize);
                    this->didAllocateSignals = true;
                }
            
                const bool sampleRateChanged = sampleRate != this->sr;
                const bool maxvsChanged = maxBlockSize != this->maxvs;
                const bool forceDSPSetup = sampleRateChanged || maxvsChanged || force;
            
                if (sampleRateChanged || maxvsChanged) {
                    this->vs = maxBlockSize;
                    this->maxvs = maxBlockSize;
                    this->sr = sampleRate;
                    this->invsr = 1 / sampleRate;
                }
            
                RNBO_UNUSED(forceDSPSetup);
                this->p_01->prepareToProcess(sampleRate, maxBlockSize, force);
                this->p_02->prepareToProcess(sampleRate, maxBlockSize, force);
                this->p_03->prepareToProcess(sampleRate, maxBlockSize, force);
                this->p_04->prepareToProcess(sampleRate, maxBlockSize, force);
                this->p_05->prepareToProcess(sampleRate, maxBlockSize, force);
            
                if (sampleRateChanged)
                    this->onSampleRateChanged(sampleRate);
            }
            
            void setProbingTarget(MessageTag id) {
                switch (id) {
                default:
                    {
                    this->setProbingIndex(-1);
                    break;
                    }
                }
            }
            
            void setProbingIndex(ProbingIndex ) {}
            
            Index getProbingChannels(MessageTag outletId) const {
                RNBO_UNUSED(outletId);
                return 0;
            }
            
            Index getIsMuted()  {
                return this->isMuted;
            }
            
            void setIsMuted(Index v)  {
                this->isMuted = v;
            }
            
            void onSampleRateChanged(double ) {}
            
            void processTempoEvent(MillisecondTime time, Tempo tempo) {
                this->updateTime(time);
                this->p_01->processTempoEvent(time, tempo);
                this->p_02->processTempoEvent(time, tempo);
                this->p_03->processTempoEvent(time, tempo);
                this->p_04->processTempoEvent(time, tempo);
                this->p_05->processTempoEvent(time, tempo);
            }
            
            void processTransportEvent(MillisecondTime time, TransportState state) {
                this->updateTime(time);
                this->p_01->processTransportEvent(time, state);
                this->p_02->processTransportEvent(time, state);
                this->p_03->processTransportEvent(time, state);
                this->p_04->processTransportEvent(time, state);
                this->p_05->processTransportEvent(time, state);
                this->metro_01_onTransportChanged(state);
            }
            
            void processBeatTimeEvent(MillisecondTime time, BeatTime beattime) {
                this->updateTime(time);
                this->p_01->processBeatTimeEvent(time, beattime);
                this->p_02->processBeatTimeEvent(time, beattime);
                this->p_03->processBeatTimeEvent(time, beattime);
                this->p_04->processBeatTimeEvent(time, beattime);
                this->p_05->processBeatTimeEvent(time, beattime);
                this->metro_01_onBeatTimeChanged(beattime);
            }
            
            void processTimeSignatureEvent(MillisecondTime time, int numerator, int denominator) {
                this->updateTime(time);
                this->p_01->processTimeSignatureEvent(time, numerator, denominator);
                this->p_02->processTimeSignatureEvent(time, numerator, denominator);
                this->p_03->processTimeSignatureEvent(time, numerator, denominator);
                this->p_04->processTimeSignatureEvent(time, numerator, denominator);
                this->p_05->processTimeSignatureEvent(time, numerator, denominator);
            }
            
            void processBBUEvent(MillisecondTime time, number bars, number beats, number units) {
                this->updateTime(time);
                this->p_01->processBBUEvent(time, bars, beats, units);
                this->p_02->processBBUEvent(time, bars, beats, units);
                this->p_03->processBBUEvent(time, bars, beats, units);
                this->p_04->processBBUEvent(time, bars, beats, units);
                this->p_05->processBBUEvent(time, bars, beats, units);
            }
            
            Index getPatcherSerial() const {
                return 0;
            }
            
            void getState(PatcherStateInterface& ) {}
            
            void setState() {
                this->p_01 = new RNBOSubpatcher_635();
                this->p_01->setEngineAndPatcher(this->getEngine(), this);
                this->p_01->initialize();
                this->p_01->setParameterOffset(this->getParameterOffset(this->p_01));
                this->p_02 = new RNBOSubpatcher_636();
                this->p_02->setEngineAndPatcher(this->getEngine(), this);
                this->p_02->initialize();
                this->p_02->setParameterOffset(this->getParameterOffset(this->p_02));
                this->p_03 = new RNBOSubpatcher_637();
                this->p_03->setEngineAndPatcher(this->getEngine(), this);
                this->p_03->initialize();
                this->p_03->setParameterOffset(this->getParameterOffset(this->p_03));
                this->p_04 = new RNBOSubpatcher_638();
                this->p_04->setEngineAndPatcher(this->getEngine(), this);
                this->p_04->initialize();
                this->p_04->setParameterOffset(this->getParameterOffset(this->p_04));
                this->p_05 = new RNBOSubpatcher_639();
                this->p_05->setEngineAndPatcher(this->getEngine(), this);
                this->p_05->initialize();
                this->p_05->setParameterOffset(this->getParameterOffset(this->p_05));
            }
            
            void getPreset(PatcherStateInterface& preset) {
                this->p_01->getPreset(getSubState(getSubState(preset, "__sps"), "randomrange"));
                this->p_02->getPreset(getSubState(getSubState(preset, "__sps"), "p_obj-50"));
                this->p_03->getPreset(getSubState(getSubState(preset, "__sps"), "randomrange[2]"));
                this->p_04->getPreset(getSubState(getSubState(preset, "__sps"), "randomrange[3]"));
                this->p_05->getPreset(getSubState(getSubState(preset, "__sps"), "randomrange[1]"));
            }
            
            void setParameterValue(ParameterIndex index, ParameterValue v, MillisecondTime time) {
                RNBO_UNUSED(v);
                this->updateTime(time);
            
                switch (index) {
                default:
                    {
                    index -= 0;
            
                    if (index < this->p_01->getNumParameters())
                        this->p_01->setParameterValue(index, v, time);
            
                    index -= this->p_01->getNumParameters();
            
                    if (index < this->p_02->getNumParameters())
                        this->p_02->setParameterValue(index, v, time);
            
                    index -= this->p_02->getNumParameters();
            
                    if (index < this->p_03->getNumParameters())
                        this->p_03->setParameterValue(index, v, time);
            
                    index -= this->p_03->getNumParameters();
            
                    if (index < this->p_04->getNumParameters())
                        this->p_04->setParameterValue(index, v, time);
            
                    index -= this->p_04->getNumParameters();
            
                    if (index < this->p_05->getNumParameters())
                        this->p_05->setParameterValue(index, v, time);
            
                    break;
                    }
                }
            }
            
            void processParameterEvent(ParameterIndex index, ParameterValue value, MillisecondTime time) {
                this->setParameterValue(index, value, time);
            }
            
            void processParameterBangEvent(ParameterIndex index, MillisecondTime time) {
                this->setParameterValue(index, this->getParameterValue(index), time);
            }
            
            void processNormalizedParameterEvent(ParameterIndex index, ParameterValue value, MillisecondTime time) {
                this->setParameterValueNormalized(index, value, time);
            }
            
            ParameterValue getParameterValue(ParameterIndex index)  {
                switch (index) {
                default:
                    {
                    index -= 0;
            
                    if (index < this->p_01->getNumParameters())
                        return this->p_01->getParameterValue(index);
            
                    index -= this->p_01->getNumParameters();
            
                    if (index < this->p_02->getNumParameters())
                        return this->p_02->getParameterValue(index);
            
                    index -= this->p_02->getNumParameters();
            
                    if (index < this->p_03->getNumParameters())
                        return this->p_03->getParameterValue(index);
            
                    index -= this->p_03->getNumParameters();
            
                    if (index < this->p_04->getNumParameters())
                        return this->p_04->getParameterValue(index);
            
                    index -= this->p_04->getNumParameters();
            
                    if (index < this->p_05->getNumParameters())
                        return this->p_05->getParameterValue(index);
            
                    return 0;
                    }
                }
            }
            
            ParameterIndex getNumSignalInParameters() const {
                return 0;
            }
            
            ParameterIndex getNumSignalOutParameters() const {
                return 0;
            }
            
            ParameterIndex getNumParameters() const {
                return 0 + this->p_01->getNumParameters() + this->p_02->getNumParameters() + this->p_03->getNumParameters() + this->p_04->getNumParameters() + this->p_05->getNumParameters();
            }
            
            ConstCharPointer getParameterName(ParameterIndex index) const {
                switch (index) {
                default:
                    {
                    index -= 0;
            
                    if (index < this->p_01->getNumParameters())
                        return this->p_01->getParameterName(index);
            
                    index -= this->p_01->getNumParameters();
            
                    if (index < this->p_02->getNumParameters())
                        return this->p_02->getParameterName(index);
            
                    index -= this->p_02->getNumParameters();
            
                    if (index < this->p_03->getNumParameters())
                        return this->p_03->getParameterName(index);
            
                    index -= this->p_03->getNumParameters();
            
                    if (index < this->p_04->getNumParameters())
                        return this->p_04->getParameterName(index);
            
                    index -= this->p_04->getNumParameters();
            
                    if (index < this->p_05->getNumParameters())
                        return this->p_05->getParameterName(index);
            
                    return "bogus";
                    }
                }
            }
            
            ConstCharPointer getParameterId(ParameterIndex index) const {
                switch (index) {
                default:
                    {
                    index -= 0;
            
                    if (index < this->p_01->getNumParameters())
                        return this->p_01->getParameterId(index);
            
                    index -= this->p_01->getNumParameters();
            
                    if (index < this->p_02->getNumParameters())
                        return this->p_02->getParameterId(index);
            
                    index -= this->p_02->getNumParameters();
            
                    if (index < this->p_03->getNumParameters())
                        return this->p_03->getParameterId(index);
            
                    index -= this->p_03->getNumParameters();
            
                    if (index < this->p_04->getNumParameters())
                        return this->p_04->getParameterId(index);
            
                    index -= this->p_04->getNumParameters();
            
                    if (index < this->p_05->getNumParameters())
                        return this->p_05->getParameterId(index);
            
                    return "bogus";
                    }
                }
            }
            
            void getParameterInfo(ParameterIndex index, ParameterInfo * info) const {
                {
                    switch (index) {
                    default:
                        {
                        index -= 0;
            
                        if (index < this->p_01->getNumParameters())
                            this->p_01->getParameterInfo(index, info);
            
                        index -= this->p_01->getNumParameters();
            
                        if (index < this->p_02->getNumParameters())
                            this->p_02->getParameterInfo(index, info);
            
                        index -= this->p_02->getNumParameters();
            
                        if (index < this->p_03->getNumParameters())
                            this->p_03->getParameterInfo(index, info);
            
                        index -= this->p_03->getNumParameters();
            
                        if (index < this->p_04->getNumParameters())
                            this->p_04->getParameterInfo(index, info);
            
                        index -= this->p_04->getNumParameters();
            
                        if (index < this->p_05->getNumParameters())
                            this->p_05->getParameterInfo(index, info);
            
                        break;
                        }
                    }
                }
            }
            
            void sendParameter(ParameterIndex index, bool ignoreValue) {
                this->getPatcher()->sendParameter(index + this->parameterOffset, ignoreValue);
            }
            
            ParameterIndex getParameterOffset(BaseInterface* subpatcher) const {
                if (subpatcher == this->p_01)
                    return 0;
            
                if (subpatcher == this->p_02)
                    return 0 + this->p_01->getNumParameters();
            
                if (subpatcher == this->p_03)
                    return 0 + this->p_01->getNumParameters() + this->p_02->getNumParameters();
            
                if (subpatcher == this->p_04)
                    return 0 + this->p_01->getNumParameters() + this->p_02->getNumParameters() + this->p_03->getNumParameters();
            
                if (subpatcher == this->p_05)
                    return 0 + this->p_01->getNumParameters() + this->p_02->getNumParameters() + this->p_03->getNumParameters() + this->p_04->getNumParameters();
            
                return 0;
            }
            
            void setParameterOffset(ParameterIndex offset) {
                this->parameterOffset = offset;
            }
            
            ParameterValue applyStepsToNormalizedParameterValue(ParameterValue normalizedValue, int steps) const {
                if (steps == 1) {
                    if (normalizedValue > 0) {
                        normalizedValue = 1.;
                    }
                } else {
                    ParameterValue oneStep = (number)1. / (steps - 1);
                    ParameterValue numberOfSteps = rnbo_fround(normalizedValue / oneStep * 1 / (number)1) * (number)1;
                    normalizedValue = numberOfSteps * oneStep;
                }
            
                return normalizedValue;
            }
            
            ParameterValue convertToNormalizedParameterValue(ParameterIndex index, ParameterValue value) const {
                switch (index) {
                default:
                    {
                    index -= 0;
            
                    if (index < this->p_01->getNumParameters())
                        return this->p_01->convertToNormalizedParameterValue(index, value);
            
                    index -= this->p_01->getNumParameters();
            
                    if (index < this->p_02->getNumParameters())
                        return this->p_02->convertToNormalizedParameterValue(index, value);
            
                    index -= this->p_02->getNumParameters();
            
                    if (index < this->p_03->getNumParameters())
                        return this->p_03->convertToNormalizedParameterValue(index, value);
            
                    index -= this->p_03->getNumParameters();
            
                    if (index < this->p_04->getNumParameters())
                        return this->p_04->convertToNormalizedParameterValue(index, value);
            
                    index -= this->p_04->getNumParameters();
            
                    if (index < this->p_05->getNumParameters())
                        return this->p_05->convertToNormalizedParameterValue(index, value);
            
                    return value;
                    }
                }
            }
            
            ParameterValue convertFromNormalizedParameterValue(ParameterIndex index, ParameterValue value) const {
                value = (value < 0 ? 0 : (value > 1 ? 1 : value));
            
                switch (index) {
                default:
                    {
                    index -= 0;
            
                    if (index < this->p_01->getNumParameters())
                        return this->p_01->convertFromNormalizedParameterValue(index, value);
            
                    index -= this->p_01->getNumParameters();
            
                    if (index < this->p_02->getNumParameters())
                        return this->p_02->convertFromNormalizedParameterValue(index, value);
            
                    index -= this->p_02->getNumParameters();
            
                    if (index < this->p_03->getNumParameters())
                        return this->p_03->convertFromNormalizedParameterValue(index, value);
            
                    index -= this->p_03->getNumParameters();
            
                    if (index < this->p_04->getNumParameters())
                        return this->p_04->convertFromNormalizedParameterValue(index, value);
            
                    index -= this->p_04->getNumParameters();
            
                    if (index < this->p_05->getNumParameters())
                        return this->p_05->convertFromNormalizedParameterValue(index, value);
            
                    return value;
                    }
                }
            }
            
            ParameterValue constrainParameterValue(ParameterIndex index, ParameterValue value) const {
                switch (index) {
                default:
                    {
                    index -= 0;
            
                    if (index < this->p_01->getNumParameters())
                        return this->p_01->constrainParameterValue(index, value);
            
                    index -= this->p_01->getNumParameters();
            
                    if (index < this->p_02->getNumParameters())
                        return this->p_02->constrainParameterValue(index, value);
            
                    index -= this->p_02->getNumParameters();
            
                    if (index < this->p_03->getNumParameters())
                        return this->p_03->constrainParameterValue(index, value);
            
                    index -= this->p_03->getNumParameters();
            
                    if (index < this->p_04->getNumParameters())
                        return this->p_04->constrainParameterValue(index, value);
            
                    index -= this->p_04->getNumParameters();
            
                    if (index < this->p_05->getNumParameters())
                        return this->p_05->constrainParameterValue(index, value);
            
                    return value;
                    }
                }
            }
            
            void scheduleParamInit(ParameterIndex index, Index order) {
                this->getPatcher()->scheduleParamInit(index + this->parameterOffset, order);
            }
            
            void processClockEvent(MillisecondTime time, ClockId index, bool hasValue, ParameterValue value) {
                RNBO_UNUSED(value);
                RNBO_UNUSED(hasValue);
                this->updateTime(time);
            
                switch (index) {
                case 892732297:
                    {
                    this->loadmess_04_startupbang_bang();
                    break;
                    }
                case 1935387534:
                    {
                    this->metro_01_tick_bang();
                    break;
                    }
                }
            }
            
            void processOutletAtCurrentTime(EngineLink* , OutletIndex , ParameterValue ) {}
            
            void processOutletEvent(
                EngineLink* sender,
                OutletIndex index,
                ParameterValue value,
                MillisecondTime time
            ) {
                this->updateTime(time);
                this->processOutletAtCurrentTime(sender, index, value);
            }
            
            void processNumMessage(MessageTag tag, MessageTag objectId, MillisecondTime time, number payload) {
                this->updateTime(time);
            
                switch (tag) {
                case TAG("listin"):
                    {
                    if (TAG("drifter/dropout[1]/message_obj-97") == objectId)
                        this->message_04_listin_number_set(payload);
            
                    if (TAG("drifter/dropout[1]/message_obj-99") == objectId)
                        this->message_05_listin_number_set(payload);
            
                    if (TAG("drifter/dropout[1]/message_obj-98") == objectId)
                        this->message_06_listin_number_set(payload);
            
                    if (TAG("drifter/dropout[1]/message_obj-94") == objectId)
                        this->message_07_listin_number_set(payload);
            
                    if (TAG("drifter/dropout[1]/message_obj-61") == objectId)
                        this->message_08_listin_number_set(payload);
            
                    if (TAG("drifter/dropout[1]/message_obj-63") == objectId)
                        this->message_09_listin_number_set(payload);
            
                    if (TAG("drifter/dropout[1]/message_obj-62") == objectId)
                        this->message_10_listin_number_set(payload);
            
                    if (TAG("drifter/dropout[1]/message_obj-64") == objectId)
                        this->message_11_listin_number_set(payload);
            
                    if (TAG("drifter/dropout[1]/message_obj-33") == objectId)
                        this->message_12_listin_number_set(payload);
            
                    if (TAG("drifter/dropout[1]/message_obj-24") == objectId)
                        this->message_13_listin_number_set(payload);
            
                    if (TAG("drifter/dropout[1]/message_obj-19") == objectId)
                        this->message_14_listin_number_set(payload);
            
                    if (TAG("drifter/dropout[1]/message_obj-80") == objectId)
                        this->message_15_listin_number_set(payload);
            
                    if (TAG("drifter/dropout[1]/message_obj-65") == objectId)
                        this->message_16_listin_number_set(payload);
            
                    if (TAG("drifter/dropout[1]/message_obj-82") == objectId)
                        this->message_17_listin_number_set(payload);
            
                    if (TAG("drifter/dropout[1]/message_obj-81") == objectId)
                        this->message_18_listin_number_set(payload);
            
                    if (TAG("drifter/dropout[1]/message_obj-77") == objectId)
                        this->message_19_listin_number_set(payload);
            
                    break;
                    }
                }
            
                this->p_01->processNumMessage(tag, objectId, time, payload);
                this->p_02->processNumMessage(tag, objectId, time, payload);
                this->p_03->processNumMessage(tag, objectId, time, payload);
                this->p_04->processNumMessage(tag, objectId, time, payload);
                this->p_05->processNumMessage(tag, objectId, time, payload);
            }
            
            void processListMessage(
                MessageTag tag,
                MessageTag objectId,
                MillisecondTime time,
                const list& payload
            ) {
                this->updateTime(time);
            
                switch (tag) {
                case TAG("listin"):
                    {
                    if (TAG("drifter/dropout[1]/message_obj-97") == objectId)
                        this->message_04_listin_list_set(payload);
            
                    if (TAG("drifter/dropout[1]/message_obj-99") == objectId)
                        this->message_05_listin_list_set(payload);
            
                    if (TAG("drifter/dropout[1]/message_obj-98") == objectId)
                        this->message_06_listin_list_set(payload);
            
                    if (TAG("drifter/dropout[1]/message_obj-94") == objectId)
                        this->message_07_listin_list_set(payload);
            
                    if (TAG("drifter/dropout[1]/message_obj-61") == objectId)
                        this->message_08_listin_list_set(payload);
            
                    if (TAG("drifter/dropout[1]/message_obj-63") == objectId)
                        this->message_09_listin_list_set(payload);
            
                    if (TAG("drifter/dropout[1]/message_obj-62") == objectId)
                        this->message_10_listin_list_set(payload);
            
                    if (TAG("drifter/dropout[1]/message_obj-64") == objectId)
                        this->message_11_listin_list_set(payload);
            
                    if (TAG("drifter/dropout[1]/message_obj-33") == objectId)
                        this->message_12_listin_list_set(payload);
            
                    if (TAG("drifter/dropout[1]/message_obj-24") == objectId)
                        this->message_13_listin_list_set(payload);
            
                    if (TAG("drifter/dropout[1]/message_obj-19") == objectId)
                        this->message_14_listin_list_set(payload);
            
                    if (TAG("drifter/dropout[1]/message_obj-80") == objectId)
                        this->message_15_listin_list_set(payload);
            
                    if (TAG("drifter/dropout[1]/message_obj-65") == objectId)
                        this->message_16_listin_list_set(payload);
            
                    if (TAG("drifter/dropout[1]/message_obj-82") == objectId)
                        this->message_17_listin_list_set(payload);
            
                    if (TAG("drifter/dropout[1]/message_obj-81") == objectId)
                        this->message_18_listin_list_set(payload);
            
                    if (TAG("drifter/dropout[1]/message_obj-77") == objectId)
                        this->message_19_listin_list_set(payload);
            
                    break;
                    }
                }
            
                this->p_01->processListMessage(tag, objectId, time, payload);
                this->p_02->processListMessage(tag, objectId, time, payload);
                this->p_03->processListMessage(tag, objectId, time, payload);
                this->p_04->processListMessage(tag, objectId, time, payload);
                this->p_05->processListMessage(tag, objectId, time, payload);
            }
            
            void processBangMessage(MessageTag tag, MessageTag objectId, MillisecondTime time) {
                this->updateTime(time);
            
                switch (tag) {
                case TAG("listin"):
                    {
                    if (TAG("drifter/dropout[1]/message_obj-97") == objectId)
                        this->message_04_listin_bang_bang();
            
                    if (TAG("drifter/dropout[1]/message_obj-99") == objectId)
                        this->message_05_listin_bang_bang();
            
                    if (TAG("drifter/dropout[1]/message_obj-98") == objectId)
                        this->message_06_listin_bang_bang();
            
                    if (TAG("drifter/dropout[1]/message_obj-94") == objectId)
                        this->message_07_listin_bang_bang();
            
                    if (TAG("drifter/dropout[1]/message_obj-61") == objectId)
                        this->message_08_listin_bang_bang();
            
                    if (TAG("drifter/dropout[1]/message_obj-63") == objectId)
                        this->message_09_listin_bang_bang();
            
                    if (TAG("drifter/dropout[1]/message_obj-62") == objectId)
                        this->message_10_listin_bang_bang();
            
                    if (TAG("drifter/dropout[1]/message_obj-64") == objectId)
                        this->message_11_listin_bang_bang();
            
                    if (TAG("drifter/dropout[1]/message_obj-33") == objectId)
                        this->message_12_listin_bang_bang();
            
                    if (TAG("drifter/dropout[1]/message_obj-24") == objectId)
                        this->message_13_listin_bang_bang();
            
                    if (TAG("drifter/dropout[1]/message_obj-19") == objectId)
                        this->message_14_listin_bang_bang();
            
                    if (TAG("drifter/dropout[1]/message_obj-80") == objectId)
                        this->message_15_listin_bang_bang();
            
                    if (TAG("drifter/dropout[1]/message_obj-65") == objectId)
                        this->message_16_listin_bang_bang();
            
                    if (TAG("drifter/dropout[1]/message_obj-82") == objectId)
                        this->message_17_listin_bang_bang();
            
                    if (TAG("drifter/dropout[1]/message_obj-81") == objectId)
                        this->message_18_listin_bang_bang();
            
                    if (TAG("drifter/dropout[1]/message_obj-77") == objectId)
                        this->message_19_listin_bang_bang();
            
                    break;
                    }
                case TAG("startupbang"):
                    {
                    if (TAG("drifter/dropout[1]/loadmess_obj-5") == objectId)
                        this->loadmess_04_startupbang_bang();
            
                    break;
                    }
                }
            
                this->p_01->processBangMessage(tag, objectId, time);
                this->p_02->processBangMessage(tag, objectId, time);
                this->p_03->processBangMessage(tag, objectId, time);
                this->p_04->processBangMessage(tag, objectId, time);
                this->p_05->processBangMessage(tag, objectId, time);
            }
            
            MessageTagInfo resolveTag(MessageTag tag) const {
                switch (tag) {
                case TAG("listout"):
                    {
                    return "listout";
                    }
                case TAG("drifter/dropout[1]/message_obj-97"):
                    {
                    return "drifter/dropout[1]/message_obj-97";
                    }
                case TAG("drifter/dropout[1]/message_obj-99"):
                    {
                    return "drifter/dropout[1]/message_obj-99";
                    }
                case TAG("drifter/dropout[1]/message_obj-98"):
                    {
                    return "drifter/dropout[1]/message_obj-98";
                    }
                case TAG("drifter/dropout[1]/message_obj-94"):
                    {
                    return "drifter/dropout[1]/message_obj-94";
                    }
                case TAG("drifter/dropout[1]/message_obj-61"):
                    {
                    return "drifter/dropout[1]/message_obj-61";
                    }
                case TAG("drifter/dropout[1]/message_obj-63"):
                    {
                    return "drifter/dropout[1]/message_obj-63";
                    }
                case TAG("drifter/dropout[1]/message_obj-62"):
                    {
                    return "drifter/dropout[1]/message_obj-62";
                    }
                case TAG("drifter/dropout[1]/message_obj-64"):
                    {
                    return "drifter/dropout[1]/message_obj-64";
                    }
                case TAG("drifter/dropout[1]/message_obj-33"):
                    {
                    return "drifter/dropout[1]/message_obj-33";
                    }
                case TAG("drifter/dropout[1]/message_obj-24"):
                    {
                    return "drifter/dropout[1]/message_obj-24";
                    }
                case TAG("drifter/dropout[1]/message_obj-19"):
                    {
                    return "drifter/dropout[1]/message_obj-19";
                    }
                case TAG("drifter/dropout[1]/message_obj-80"):
                    {
                    return "drifter/dropout[1]/message_obj-80";
                    }
                case TAG("drifter/dropout[1]/message_obj-65"):
                    {
                    return "drifter/dropout[1]/message_obj-65";
                    }
                case TAG("drifter/dropout[1]/message_obj-82"):
                    {
                    return "drifter/dropout[1]/message_obj-82";
                    }
                case TAG("drifter/dropout[1]/message_obj-81"):
                    {
                    return "drifter/dropout[1]/message_obj-81";
                    }
                case TAG("drifter/dropout[1]/message_obj-77"):
                    {
                    return "drifter/dropout[1]/message_obj-77";
                    }
                case TAG("listin"):
                    {
                    return "listin";
                    }
                case TAG("startupbang"):
                    {
                    return "startupbang";
                    }
                case TAG("drifter/dropout[1]/loadmess_obj-5"):
                    {
                    return "drifter/dropout[1]/loadmess_obj-5";
                    }
                }
            
                auto subpatchResult_0 = this->p_01->resolveTag(tag);
            
                if (subpatchResult_0)
                    return subpatchResult_0;
            
                auto subpatchResult_1 = this->p_02->resolveTag(tag);
            
                if (subpatchResult_1)
                    return subpatchResult_1;
            
                auto subpatchResult_2 = this->p_03->resolveTag(tag);
            
                if (subpatchResult_2)
                    return subpatchResult_2;
            
                auto subpatchResult_3 = this->p_04->resolveTag(tag);
            
                if (subpatchResult_3)
                    return subpatchResult_3;
            
                auto subpatchResult_4 = this->p_05->resolveTag(tag);
            
                if (subpatchResult_4)
                    return subpatchResult_4;
            
                return nullptr;
            }
            
            DataRef* getDataRef(DataRefIndex index)  {
                switch (index) {
                default:
                    {
                    return nullptr;
                    }
                }
            }
            
            DataRefIndex getNumDataRefs() const {
                return 0;
            }
            
            void fillDataRef(DataRefIndex , DataRef& ) {}
            
            void processDataViewUpdate(DataRefIndex index, MillisecondTime time) {
                this->p_01->processDataViewUpdate(index, time);
                this->p_02->processDataViewUpdate(index, time);
                this->p_03->processDataViewUpdate(index, time);
                this->p_04->processDataViewUpdate(index, time);
                this->p_05->processDataViewUpdate(index, time);
            }
            
            void initialize() {
                this->assign_defaults();
                this->setState();
            }
            
            protected:
            
            void message_04_listin_list_set(const list& v) {
                this->message_04_set_set(v);
            }
            
            void message_04_listin_number_set(number v) {
                this->message_04_set_set(v);
            }
            
            void message_04_listin_bang_bang() {
                this->message_04_trigger_bang();
            }
            
            void message_05_listin_list_set(const list& v) {
                this->message_05_set_set(v);
            }
            
            void message_05_listin_number_set(number v) {
                this->message_05_set_set(v);
            }
            
            void message_05_listin_bang_bang() {
                this->message_05_trigger_bang();
            }
            
            void message_06_listin_list_set(const list& v) {
                this->message_06_set_set(v);
            }
            
            void message_06_listin_number_set(number v) {
                this->message_06_set_set(v);
            }
            
            void message_06_listin_bang_bang() {
                this->message_06_trigger_bang();
            }
            
            void message_07_listin_list_set(const list& v) {
                this->message_07_set_set(v);
            }
            
            void message_07_listin_number_set(number v) {
                this->message_07_set_set(v);
            }
            
            void message_07_listin_bang_bang() {
                this->message_07_trigger_bang();
            }
            
            void loadmess_04_startupbang_bang() {
                this->loadmess_04_message_bang();
            }
            
            void metro_01_tick_bang() {
                this->metro_01_tickout_bang();
                this->getEngine()->flushClockEvents(this, 1935387534, false);;
            
                if ((bool)(this->metro_01_on)) {
                    this->metro_01_last = this->currenttime();
            
                    {
                        this->metro_01_next = this->metro_01_last + this->metro_01_interval;
                        this->getEngine()->scheduleClockEvent(this, 1935387534, this->metro_01_interval + this->_currentTime);;
                    }
                }
            }
            
            void message_08_listin_list_set(const list& v) {
                this->message_08_set_set(v);
            }
            
            void message_08_listin_number_set(number v) {
                this->message_08_set_set(v);
            }
            
            void message_08_listin_bang_bang() {
                this->message_08_trigger_bang();
            }
            
            void message_09_listin_list_set(const list& v) {
                this->message_09_set_set(v);
            }
            
            void message_09_listin_number_set(number v) {
                this->message_09_set_set(v);
            }
            
            void message_09_listin_bang_bang() {
                this->message_09_trigger_bang();
            }
            
            void eventinlet_19_out1_bang_bang() {
                this->expr_01_in1_bang();
                this->select_03_input_bang_bang();
            }
            
            void message_10_listin_list_set(const list& v) {
                this->message_10_set_set(v);
            }
            
            void message_10_listin_number_set(number v) {
                this->message_10_set_set(v);
            }
            
            void message_10_listin_bang_bang() {
                this->message_10_trigger_bang();
            }
            
            void message_11_listin_list_set(const list& v) {
                this->message_11_set_set(v);
            }
            
            void message_11_listin_number_set(number v) {
                this->message_11_set_set(v);
            }
            
            void message_11_listin_bang_bang() {
                this->message_11_trigger_bang();
            }
            
            void message_12_listin_list_set(const list& v) {
                this->message_12_set_set(v);
            }
            
            void message_12_listin_number_set(number v) {
                this->message_12_set_set(v);
            }
            
            void message_12_listin_bang_bang() {
                this->message_12_trigger_bang();
            }
            
            void message_13_listin_list_set(const list& v) {
                this->message_13_set_set(v);
            }
            
            void message_13_listin_number_set(number v) {
                this->message_13_set_set(v);
            }
            
            void message_13_listin_bang_bang() {
                this->message_13_trigger_bang();
            }
            
            void message_14_listin_list_set(const list& v) {
                this->message_14_set_set(v);
            }
            
            void message_14_listin_number_set(number v) {
                this->message_14_set_set(v);
            }
            
            void message_14_listin_bang_bang() {
                this->message_14_trigger_bang();
            }
            
            void message_15_listin_list_set(const list& v) {
                this->message_15_set_set(v);
            }
            
            void message_15_listin_number_set(number v) {
                this->message_15_set_set(v);
            }
            
            void message_15_listin_bang_bang() {
                this->message_15_trigger_bang();
            }
            
            void message_16_listin_list_set(const list& v) {
                this->message_16_set_set(v);
            }
            
            void message_16_listin_number_set(number v) {
                this->message_16_set_set(v);
            }
            
            void message_16_listin_bang_bang() {
                this->message_16_trigger_bang();
            }
            
            void message_17_listin_list_set(const list& v) {
                this->message_17_set_set(v);
            }
            
            void message_17_listin_number_set(number v) {
                this->message_17_set_set(v);
            }
            
            void message_17_listin_bang_bang() {
                this->message_17_trigger_bang();
            }
            
            void message_18_listin_list_set(const list& v) {
                this->message_18_set_set(v);
            }
            
            void message_18_listin_number_set(number v) {
                this->message_18_set_set(v);
            }
            
            void message_18_listin_bang_bang() {
                this->message_18_trigger_bang();
            }
            
            void message_19_listin_list_set(const list& v) {
                this->message_19_set_set(v);
            }
            
            void message_19_listin_number_set(number v) {
                this->message_19_set_set(v);
            }
            
            void message_19_listin_bang_bang() {
                this->message_19_trigger_bang();
            }
            
            number msToSamps(MillisecondTime ms, number sampleRate) {
                return ms * sampleRate * 0.001;
            }
            
            MillisecondTime sampsToMs(SampleIndex samps) {
                return samps * (this->invsr * 1000);
            }
            
            Index getMaxBlockSize() const {
                return this->maxvs;
            }
            
            number getSampleRate() const {
                return this->sr;
            }
            
            bool hasFixedVectorSize() const {
                return false;
            }
            
            Index getNumInputChannels() const {
                return 0;
            }
            
            Index getNumOutputChannels() const {
                return 1;
            }
            
            void initializeObjects() {
                this->message_04_init();
                this->message_05_init();
                this->message_06_init();
                this->message_07_init();
                this->random_05_nz_init();
                this->message_08_init();
                this->message_09_init();
                this->message_10_init();
                this->message_11_init();
                this->message_12_init();
                this->message_13_init();
                this->message_14_init();
                this->message_15_init();
                this->message_16_init();
                this->message_17_init();
                this->message_18_init();
                this->message_19_init();
                this->p_01->initializeObjects();
                this->p_02->initializeObjects();
                this->p_03->initializeObjects();
                this->p_04->initializeObjects();
                this->p_05->initializeObjects();
            }
            
            void sendOutlet(OutletIndex index, ParameterValue value) {
                this->getEngine()->sendOutlet(this, index, value);
            }
            
            void startup() {
                this->updateTime(this->getEngine()->getCurrentTime());
                this->p_01->startup();
                this->p_02->startup();
                this->p_03->startup();
                this->p_04->startup();
                this->p_05->startup();
                this->getEngine()->scheduleClockEvent(this, 892732297, 0 + this->_currentTime);;
            
                if ((bool)(this->metro_01_on))
                    this->metro_01_on_set(1);
            }
            
            void allocateDataRefs() {
                this->p_01->allocateDataRefs();
                this->p_02->allocateDataRefs();
                this->p_03->allocateDataRefs();
                this->p_04->allocateDataRefs();
                this->p_05->allocateDataRefs();
            }
            
            void gate_04_onoff_set(number v) {
                this->gate_04_onoff = v;
            }
            
            void gate_03_onoff_set(number v) {
                this->gate_03_onoff = v;
            }
            
            void gate_02_onoff_set(number v) {
                this->gate_02_onoff = v;
            }
            
            void gate_01_onoff_set(number v) {
                this->gate_01_onoff = v;
            }
            
            void expr_01_out1_set(number v) {
                this->expr_01_out1 = v;
                this->gate_04_onoff_set(this->expr_01_out1);
                this->gate_03_onoff_set(this->expr_01_out1);
                this->gate_02_onoff_set(this->expr_01_out1);
                this->gate_01_onoff_set(this->expr_01_out1);
            }
            
            void expr_01_in1_set(number in1) {
                this->expr_01_in1 = in1;
                this->expr_01_out1_set(this->expr_01_in1 + this->expr_01_in2);//#map:drifter/dropout[1]/+_obj-51:1
            }
            
            void p_02_in4_number_set(number v) {
                this->p_02->updateTime(this->_currentTime);
                this->p_02->eventinlet_14_out1_number_set(v);
            }
            
            void trigger_41_out1_set(number v) {
                this->p_02_in4_number_set(v);
            }
            
            void trigger_41_input_bang_bang() {
                this->trigger_41_out1_set(41);
            }
            
            void scale_09_outhigh_set(number v) {
                this->scale_09_outhigh = v;
            }
            
            void trigger_36_out1_set(number v) {
                this->scale_09_outhigh_set(v);
            }
            
            void trigger_36_input_bang_bang() {
                this->trigger_36_out1_set(5000);
            }
            
            void scale_09_outlow_set(number v) {
                this->scale_09_outlow = v;
            }
            
            void trigger_33_out1_set(number v) {
                this->scale_09_outlow_set(v);
            }
            
            void trigger_33_input_bang_bang() {
                this->trigger_33_out1_set(1500);
            }
            
            void select_03_match1_bang() {
                this->trigger_41_input_bang_bang();
                this->trigger_36_input_bang_bang();
                this->trigger_33_input_bang_bang();
            }
            
            void trigger_42_out1_set(number v) {
                this->p_02_in4_number_set(v);
            }
            
            void trigger_42_input_bang_bang() {
                this->trigger_42_out1_set(20);
            }
            
            void trigger_38_out1_set(number v) {
                this->scale_09_outhigh_set(v);
            }
            
            void trigger_38_input_bang_bang() {
                this->trigger_38_out1_set(2500);
            }
            
            void trigger_34_out1_set(number v) {
                this->scale_09_outlow_set(v);
            }
            
            void trigger_34_input_bang_bang() {
                this->trigger_34_out1_set(5);
            }
            
            void select_03_match2_bang() {
                this->trigger_42_input_bang_bang();
                this->trigger_38_input_bang_bang();
                this->trigger_34_input_bang_bang();
            }
            
            void trigger_43_out1_set(number v) {
                this->p_02_in4_number_set(v);
            }
            
            void trigger_43_input_bang_bang() {
                this->trigger_43_out1_set(55);
            }
            
            void trigger_39_out1_set(number v) {
                this->scale_09_outhigh_set(v);
            }
            
            void trigger_39_input_bang_bang() {
                this->trigger_39_out1_set(5000);
            }
            
            void trigger_35_out1_set(number v) {
                this->scale_09_outlow_set(v);
            }
            
            void trigger_35_input_bang_bang() {
                this->trigger_35_out1_set(700);
            }
            
            void select_03_match3_bang() {
                this->trigger_43_input_bang_bang();
                this->trigger_39_input_bang_bang();
                this->trigger_35_input_bang_bang();
            }
            
            void trigger_44_out1_set(number v) {
                this->p_02_in4_number_set(v);
            }
            
            void trigger_44_input_bang_bang() {
                this->trigger_44_out1_set(250);
            }
            
            void trigger_40_out1_set(number v) {
                this->scale_09_outhigh_set(v);
            }
            
            void trigger_40_input_bang_bang() {
                this->trigger_40_out1_set(9000);
            }
            
            void trigger_37_out1_set(number v) {
                this->scale_09_outlow_set(v);
            }
            
            void trigger_37_input_bang_bang() {
                this->trigger_37_out1_set(1500);
            }
            
            void select_03_match4_bang() {
                this->trigger_44_input_bang_bang();
                this->trigger_40_input_bang_bang();
                this->trigger_37_input_bang_bang();
            }
            
            void select_03_match5_bang() {}
            
            void select_03_match6_bang() {}
            
            void select_03_match7_bang() {}
            
            void select_03_match8_bang() {}
            
            void select_03_match9_bang() {}
            
            void select_03_match10_bang() {}
            
            void select_03_match11_bang() {}
            
            void select_03_nomatch_number_set(number ) {}
            
            void select_03_input_number_set(number v) {
                if (v == this->select_03_test1)
                    this->select_03_match1_bang();
                else if (v == this->select_03_test2)
                    this->select_03_match2_bang();
                else if (v == this->select_03_test3)
                    this->select_03_match3_bang();
                else if (v == this->select_03_test4)
                    this->select_03_match4_bang();
                else if (v == this->select_03_test5)
                    this->select_03_match5_bang();
                else if (v == this->select_03_test6)
                    this->select_03_match6_bang();
                else if (v == this->select_03_test7)
                    this->select_03_match7_bang();
                else if (v == this->select_03_test8)
                    this->select_03_match8_bang();
                else if (v == this->select_03_test9)
                    this->select_03_match9_bang();
                else if (v == this->select_03_test10)
                    this->select_03_match10_bang();
                else if (v == this->select_03_test11)
                    this->select_03_match11_bang();
                else
                    this->select_03_nomatch_number_set(v);
            }
            
            void eventinlet_19_out1_number_set(number v) {
                this->expr_01_in1_set(v);
                this->select_03_input_number_set(v);
            }
            
            void expr_01_in2_set(number v) {
                this->expr_01_in2 = v;
            }
            
            void eventinlet_19_out1_list_set(const list& v) {
                {
                    if (v->length > 1)
                        this->expr_01_in2_set(v[1]);
            
                    number converted = (v->length > 0 ? v[0] : 0);
                    this->expr_01_in1_set(converted);
                }
            
                {
                    number converted = (v->length > 0 ? v[0] : 0);
                    this->select_03_input_number_set(converted);
                }
            }
            
            void message_04_set_set(const list& v) {
                this->message_04_set = jsCreateListCopy(v);
            
                this->getEngine()->sendListMessage(
                    TAG("listout"),
                    TAG("drifter/dropout[1]/message_obj-97"),
                    v,
                    this->_currentTime
                );
            }
            
            void p_02_in1_list_set(const list& v) {
                this->p_02->updateTime(this->_currentTime);
                this->p_02->eventinlet_12_out1_list_set(v);
            }
            
            void p_01_out1_list_set(const list& v) {
                this->p_02_in1_list_set(v);
            }
            
            void p_01_in1_list_set(const list& v) {
                this->p_01->updateTime(this->_currentTime);
                this->p_01->eventinlet_11_out1_list_set(v);
            }
            
            void message_04_out_set(const list& v) {
                this->p_01_in1_list_set(v);
            }
            
            void message_04_trigger_bang() {
                this->message_04_out_set(this->message_04_set);
            }
            
            void message_05_set_set(const list& v) {
                this->message_05_set = jsCreateListCopy(v);
            
                this->getEngine()->sendListMessage(
                    TAG("listout"),
                    TAG("drifter/dropout[1]/message_obj-99"),
                    v,
                    this->_currentTime
                );
            }
            
            void message_05_out_set(const list& v) {
                this->p_01_in1_list_set(v);
            }
            
            void message_05_trigger_bang() {
                this->message_05_out_set(this->message_05_set);
            }
            
            void message_06_set_set(const list& v) {
                this->message_06_set = jsCreateListCopy(v);
            
                this->getEngine()->sendListMessage(
                    TAG("listout"),
                    TAG("drifter/dropout[1]/message_obj-98"),
                    v,
                    this->_currentTime
                );
            }
            
            void message_06_out_set(const list& v) {
                this->p_01_in1_list_set(v);
            }
            
            void message_06_trigger_bang() {
                this->message_06_out_set(this->message_06_set);
            }
            
            void message_07_set_set(const list& v) {
                this->message_07_set = jsCreateListCopy(v);
            
                this->getEngine()->sendListMessage(
                    TAG("listout"),
                    TAG("drifter/dropout[1]/message_obj-94"),
                    v,
                    this->_currentTime
                );
            }
            
            void message_07_out_set(const list& v) {
                this->p_01_in1_list_set(v);
            }
            
            void message_07_trigger_bang() {
                this->message_07_out_set(this->message_07_set);
            }
            
            void metro_01_on_set(number v) {
                this->metro_01_on = v;
                this->getEngine()->flushClockEvents(this, 1935387534, false);;
            
                if ((bool)(v)) {
                    {
                        this->getEngine()->scheduleClockEvent(this, 1935387534, 0 + this->_currentTime);;
                    }
                }
            }
            
            void metro_01_interval_set(number v) {
                this->metro_01_interval_setter(v);
                v = this->metro_01_interval;
            }
            
            void loadmess_04_message_bang() {
                list v = this->loadmess_04_message;
            
                {
                    if (v->length > 1)
                        this->metro_01_interval_set(v[1]);
            
                    number converted = (v->length > 0 ? v[0] : 0);
                    this->metro_01_on_set(converted);
                }
            }
            
            void p_02_in4_list_set(const list& v) {
                this->p_02->updateTime(this->_currentTime);
                this->p_02->eventinlet_14_out1_list_set(v);
            }
            
            void p_05_out1_list_set(const list& v) {
                this->p_02_in4_list_set(v);
            }
            
            void p_05_in1_list_set(const list& v) {
                this->p_05->updateTime(this->_currentTime);
                this->p_05->eventinlet_18_out1_list_set(v);
            }
            
            void message_15_out_set(const list& v) {
                this->p_05_in1_list_set(v);
            }
            
            void message_15_trigger_bang() {
                this->message_15_out_set(this->message_15_set);
            }
            
            void gate_04_out1_bang_bang() {
                this->message_15_trigger_bang();
            }
            
            void message_17_out_set(const list& v) {
                this->p_05_in1_list_set(v);
            }
            
            void message_17_trigger_bang() {
                this->message_17_out_set(this->message_17_set);
            }
            
            void gate_04_out2_bang_bang() {
                this->message_17_trigger_bang();
            }
            
            void message_18_out_set(const list& v) {
                this->p_05_in1_list_set(v);
            }
            
            void message_18_trigger_bang() {
                this->message_18_out_set(this->message_18_set);
            }
            
            void gate_04_out3_bang_bang() {
                this->message_18_trigger_bang();
            }
            
            void message_19_out_set(const list& v) {
                this->p_05_in1_list_set(v);
            }
            
            void message_19_trigger_bang() {
                this->message_19_out_set(this->message_19_set);
            }
            
            void gate_04_out4_bang_bang() {
                this->message_19_trigger_bang();
            }
            
            void gate_04_input_bang_bang() {
                if (this->gate_04_onoff == 1)
                    this->gate_04_out1_bang_bang();
                else if (this->gate_04_onoff == 2)
                    this->gate_04_out2_bang_bang();
                else if (this->gate_04_onoff == 3)
                    this->gate_04_out3_bang_bang();
                else if (this->gate_04_onoff == 4)
                    this->gate_04_out4_bang_bang();
            }
            
            void p_02_in3_list_set(const list& v) {
                this->p_02->updateTime(this->_currentTime);
                this->p_02->eventinlet_15_out1_list_set(v);
            }
            
            void p_04_out1_list_set(const list& v) {
                this->p_02_in3_list_set(v);
            }
            
            void p_04_in1_list_set(const list& v) {
                this->p_04->updateTime(this->_currentTime);
                this->p_04->eventinlet_17_out1_list_set(v);
            }
            
            void message_12_out_set(const list& v) {
                this->p_04_in1_list_set(v);
            }
            
            void message_12_trigger_bang() {
                this->message_12_out_set(this->message_12_set);
            }
            
            void gate_03_out1_bang_bang() {
                this->message_12_trigger_bang();
            }
            
            void message_13_out_set(const list& v) {
                this->p_04_in1_list_set(v);
            }
            
            void message_13_trigger_bang() {
                this->message_13_out_set(this->message_13_set);
            }
            
            void gate_03_out2_bang_bang() {
                this->message_13_trigger_bang();
            }
            
            void message_14_out_set(const list& v) {
                this->p_04_in1_list_set(v);
            }
            
            void message_14_trigger_bang() {
                this->message_14_out_set(this->message_14_set);
            }
            
            void gate_03_out3_bang_bang() {
                this->message_14_trigger_bang();
            }
            
            void message_16_out_set(const list& v) {
                this->p_04_in1_list_set(v);
            }
            
            void message_16_trigger_bang() {
                this->message_16_out_set(this->message_16_set);
            }
            
            void gate_03_out4_bang_bang() {
                this->message_16_trigger_bang();
            }
            
            void gate_03_input_bang_bang() {
                if (this->gate_03_onoff == 1)
                    this->gate_03_out1_bang_bang();
                else if (this->gate_03_onoff == 2)
                    this->gate_03_out2_bang_bang();
                else if (this->gate_03_onoff == 3)
                    this->gate_03_out3_bang_bang();
                else if (this->gate_03_onoff == 4)
                    this->gate_03_out4_bang_bang();
            }
            
            void slide_tilde_03_down_set(number v) {
                this->slide_tilde_03_down = v;
            }
            
            void slide_tilde_03_up_set(number v) {
                this->slide_tilde_03_up = v;
            }
            
            void mstosamps_03_out1_set(number v) {
                this->slide_tilde_03_down_set(v);
                this->slide_tilde_03_up_set(v);
            }
            
            void mstosamps_03_ms_set(number ms) {
                this->mstosamps_03_ms = ms;
            
                {
                    this->mstosamps_03_out1_set(ms * this->sr * 0.001);
                    return;
                }
            }
            
            void p_03_out1_list_set(const list& v) {
                {
                    number converted = (v->length > 0 ? v[0] : 0);
                    this->mstosamps_03_ms_set(converted);
                }
            }
            
            void p_03_in1_list_set(const list& v) {
                this->p_03->updateTime(this->_currentTime);
                this->p_03->eventinlet_16_out1_list_set(v);
            }
            
            void message_08_out_set(const list& v) {
                this->p_03_in1_list_set(v);
            }
            
            void message_08_trigger_bang() {
                this->message_08_out_set(this->message_08_set);
            }
            
            void gate_02_out1_bang_bang() {
                this->message_08_trigger_bang();
            }
            
            void message_09_out_set(const list& v) {
                this->p_03_in1_list_set(v);
            }
            
            void message_09_trigger_bang() {
                this->message_09_out_set(this->message_09_set);
            }
            
            void gate_02_out2_bang_bang() {
                this->message_09_trigger_bang();
            }
            
            void message_11_out_set(const list& v) {
                this->p_03_in1_list_set(v);
            }
            
            void message_11_trigger_bang() {
                this->message_11_out_set(this->message_11_set);
            }
            
            void message_10_out_set(const list& v) {
                this->p_03_in1_list_set(v);
            }
            
            void message_10_trigger_bang() {
                this->message_10_out_set(this->message_10_set);
            }
            
            void gate_02_out3_bang_bang() {
                this->message_11_trigger_bang();
                this->message_10_trigger_bang();
            }
            
            void gate_02_input_bang_bang() {
                if (this->gate_02_onoff == 1)
                    this->gate_02_out1_bang_bang();
                else if (this->gate_02_onoff == 2)
                    this->gate_02_out2_bang_bang();
                else if (this->gate_02_onoff == 3)
                    this->gate_02_out3_bang_bang();
            }
            
            void gate_01_out1_bang_bang() {
                this->message_04_trigger_bang();
            }
            
            void gate_01_out2_bang_bang() {
                this->message_05_trigger_bang();
            }
            
            void gate_01_out3_bang_bang() {
                this->message_07_trigger_bang();
                this->message_06_trigger_bang();
            }
            
            void gate_01_input_bang_bang() {
                if (this->gate_01_onoff == 1)
                    this->gate_01_out1_bang_bang();
                else if (this->gate_01_onoff == 2)
                    this->gate_01_out2_bang_bang();
                else if (this->gate_01_onoff == 3)
                    this->gate_01_out3_bang_bang();
            }
            
            void trigger_32_out3_bang() {
                this->gate_04_input_bang_bang();
                this->gate_03_input_bang_bang();
                this->gate_02_input_bang_bang();
                this->gate_01_input_bang_bang();
            }
            
            void scale_09_out_set(const list& v) {
                this->scale_09_out = jsCreateListCopy(v);
            
                {
                    number converted = (v->length > 0 ? v[0] : 0);
                    this->metro_01_interval_set(converted);
                }
            }
            
            void scale_09_input_set(const list& v) {
                this->scale_09_input = jsCreateListCopy(v);
                list tmp = {};
            
                for (Index i = 0; i < v->length; i++) {
                    tmp->push(this->scale(
                        v[(Index)i],
                        this->scale_09_inlow,
                        this->scale_09_inhigh,
                        this->scale_09_outlow,
                        this->scale_09_outhigh,
                        this->scale_09_power
                    ));
                }
            
                this->scale_09_out_set(tmp);
            }
            
            void random_05_result_set(number v) {
                {
                    list converted = {v};
                    this->scale_09_input_set(converted);
                }
            }
            
            void random_05_trigger_bang() {
                this->random_05_result_set(rnbo_abs(this->random_05_nz_next()) * this->random_05_limit);
            }
            
            void trigger_32_out2_bang() {
                this->random_05_trigger_bang();
            }
            
            void p_02_in2_bang_bang() {
                this->p_02->updateTime(this->_currentTime);
                this->p_02->eventinlet_13_out1_bang_bang();
            }
            
            void trigger_32_out1_bang() {
                this->p_02_in2_bang_bang();
            }
            
            void trigger_32_input_bang_bang() {
                this->trigger_32_out3_bang();
                this->trigger_32_out2_bang();
                this->trigger_32_out1_bang();
            }
            
            void metro_01_tickout_bang() {
                this->trigger_32_input_bang_bang();
            }
            
            void message_08_set_set(const list& v) {
                this->message_08_set = jsCreateListCopy(v);
            
                this->getEngine()->sendListMessage(
                    TAG("listout"),
                    TAG("drifter/dropout[1]/message_obj-61"),
                    v,
                    this->_currentTime
                );
            }
            
            void message_09_set_set(const list& v) {
                this->message_09_set = jsCreateListCopy(v);
            
                this->getEngine()->sendListMessage(
                    TAG("listout"),
                    TAG("drifter/dropout[1]/message_obj-63"),
                    v,
                    this->_currentTime
                );
            }
            
            void expr_01_in1_bang() {
                this->expr_01_out1_set(this->expr_01_in1 + this->expr_01_in2);//#map:drifter/dropout[1]/+_obj-51:1
            }
            
            void select_03_nomatch_bang_bang() {}
            
            void select_03_input_bang_bang() {
                this->select_03_nomatch_bang_bang();
            }
            
            void message_10_set_set(const list& v) {
                this->message_10_set = jsCreateListCopy(v);
            
                this->getEngine()->sendListMessage(
                    TAG("listout"),
                    TAG("drifter/dropout[1]/message_obj-62"),
                    v,
                    this->_currentTime
                );
            }
            
            void message_11_set_set(const list& v) {
                this->message_11_set = jsCreateListCopy(v);
            
                this->getEngine()->sendListMessage(
                    TAG("listout"),
                    TAG("drifter/dropout[1]/message_obj-64"),
                    v,
                    this->_currentTime
                );
            }
            
            void message_12_set_set(const list& v) {
                this->message_12_set = jsCreateListCopy(v);
            
                this->getEngine()->sendListMessage(
                    TAG("listout"),
                    TAG("drifter/dropout[1]/message_obj-33"),
                    v,
                    this->_currentTime
                );
            }
            
            void message_13_set_set(const list& v) {
                this->message_13_set = jsCreateListCopy(v);
            
                this->getEngine()->sendListMessage(
                    TAG("listout"),
                    TAG("drifter/dropout[1]/message_obj-24"),
                    v,
                    this->_currentTime
                );
            }
            
            void message_14_set_set(const list& v) {
                this->message_14_set = jsCreateListCopy(v);
            
                this->getEngine()->sendListMessage(
                    TAG("listout"),
                    TAG("drifter/dropout[1]/message_obj-19"),
                    v,
                    this->_currentTime
                );
            }
            
            void message_15_set_set(const list& v) {
                this->message_15_set = jsCreateListCopy(v);
            
                this->getEngine()->sendListMessage(
                    TAG("listout"),
                    TAG("drifter/dropout[1]/message_obj-80"),
                    v,
                    this->_currentTime
                );
            }
            
            void message_16_set_set(const list& v) {
                this->message_16_set = jsCreateListCopy(v);
            
                this->getEngine()->sendListMessage(
                    TAG("listout"),
                    TAG("drifter/dropout[1]/message_obj-65"),
                    v,
                    this->_currentTime
                );
            }
            
            void message_17_set_set(const list& v) {
                this->message_17_set = jsCreateListCopy(v);
            
                this->getEngine()->sendListMessage(
                    TAG("listout"),
                    TAG("drifter/dropout[1]/message_obj-82"),
                    v,
                    this->_currentTime
                );
            }
            
            void message_18_set_set(const list& v) {
                this->message_18_set = jsCreateListCopy(v);
            
                this->getEngine()->sendListMessage(
                    TAG("listout"),
                    TAG("drifter/dropout[1]/message_obj-81"),
                    v,
                    this->_currentTime
                );
            }
            
            void message_19_set_set(const list& v) {
                this->message_19_set = jsCreateListCopy(v);
            
                this->getEngine()->sendListMessage(
                    TAG("listout"),
                    TAG("drifter/dropout[1]/message_obj-77"),
                    v,
                    this->_currentTime
                );
            }
            
            void p_01_perform(Index n) {
                // subpatcher: randomrange
                this->p_01->process(nullptr, 0, nullptr, 0, n);
            }
            
            void p_02_perform(SampleValue * out1, Index n) {
                SampleArray<1> outs = {out1};
                this->p_02->process(nullptr, 0, outs, 1, n);
            }
            
            void slide_tilde_03_perform(const Sample * x, number up, number down, SampleValue * out1, Index n) {
                auto __slide_tilde_03_prev = this->slide_tilde_03_prev;
                auto iup = this->safediv(1., this->maximum(1., rnbo_abs(up)));
                auto idown = this->safediv(1., this->maximum(1., rnbo_abs(down)));
                Index i;
            
                for (i = 0; i < n; i++) {
                    number temp = x[(Index)i] - __slide_tilde_03_prev;
                    __slide_tilde_03_prev = __slide_tilde_03_prev + ((x[(Index)i] > __slide_tilde_03_prev ? iup : idown)) * temp;
                    out1[(Index)i] = __slide_tilde_03_prev;
                }
            
                this->slide_tilde_03_prev = __slide_tilde_03_prev;
            }
            
            void dspexpr_22_perform(const Sample * in1, number in2, SampleValue * out1, Index n) {
                RNBO_UNUSED(in2);
                Index i;
            
                for (i = 0; i < n; i++) {
                    out1[(Index)i] = 1 - in1[(Index)i];//#map:_###_obj_###_:1
                }
            }
            
            void dspexpr_21_perform(const Sample * in1, number in2, number in3, SampleValue * out1, Index n) {
                RNBO_UNUSED(in3);
                RNBO_UNUSED(in2);
                Index i;
            
                for (i = 0; i < n; i++) {
                    out1[(Index)i] = (in1[(Index)i] > 1 ? 1 : (in1[(Index)i] < 0 ? 0 : in1[(Index)i]));//#map:_###_obj_###_:1
                }
            }
            
            void p_03_perform(Index n) {
                // subpatcher: randomrange
                this->p_03->process(nullptr, 0, nullptr, 0, n);
            }
            
            void p_04_perform(Index n) {
                // subpatcher: randomrange
                this->p_04->process(nullptr, 0, nullptr, 0, n);
            }
            
            void p_05_perform(Index n) {
                // subpatcher: randomrange
                this->p_05->process(nullptr, 0, nullptr, 0, n);
            }
            
            void stackprotect_perform(Index n) {
                RNBO_UNUSED(n);
                auto __stackprotect_count = this->stackprotect_count;
                __stackprotect_count = 0;
                this->stackprotect_count = __stackprotect_count;
            }
            
            void metro_01_interval_setter(number v) {
                this->metro_01_interval = (v > 0 ? v : 0);
            }
            
            void random_05_limit_setter(number v) {
                if (v >= 0)
                    this->random_05_limit = v;
            }
            
            void message_04_init() {
                this->message_04_set_set({5, 350});
            }
            
            void message_05_init() {
                this->message_05_set_set({1, 80});
            }
            
            void message_06_init() {
                this->message_06_set_set({80, 120});
            }
            
            void message_07_init() {
                this->message_07_set_set({350, 650});
            }
            
            void metro_01_onTransportChanged(number ) {}
            
            void metro_01_onBeatTimeChanged(number ) {}
            
            void random_05_nz_reset() {
                xoshiro_reset(
                    systemticks() + this->voice() + this->random(0, 10000),
                    this->random_05_nz_state
                );
            }
            
            void random_05_nz_init() {
                this->random_05_nz_reset();
            }
            
            void random_05_nz_seed(number v) {
                xoshiro_reset(v, this->random_05_nz_state);
            }
            
            number random_05_nz_next() {
                return xoshiro_next(this->random_05_nz_state);
            }
            
            void message_08_init() {
                this->message_08_set_set({1, 5});
            }
            
            void message_09_init() {
                this->message_09_set_set({1, 20});
            }
            
            void message_10_init() {
                this->message_10_set_set({15, 100});
            }
            
            void message_11_init() {
                this->message_11_set_set({1, 500});
            }
            
            void message_12_init() {
                this->message_12_set_set({0.01, 0.1});
            }
            
            void message_13_init() {
                this->message_13_set_set({0.001, 0.3});
            }
            
            void message_14_init() {
                this->message_14_set_set({0.2, 0.6});
            }
            
            void message_15_init() {
                this->message_15_set_set({35, 52});
            }
            
            void message_16_init() {
                this->message_16_set_set({0.01, 0.6});
            }
            
            void message_17_init() {
                this->message_17_set_set({1, 25});
            }
            
            void message_18_init() {
                this->message_18_set_set({55, 350});
            }
            
            void message_19_init() {
                this->message_19_set_set({200, 500});
            }
            
            bool stackprotect_check() {
                this->stackprotect_count++;
            
                if (this->stackprotect_count > 128) {
                    console->log("STACK OVERFLOW DETECTED - stopped processing branch !");
                    return true;
                }
            
                return false;
            }
            
            void updateTime(MillisecondTime time) {
                this->_currentTime = time;
                this->sampleOffsetIntoNextAudioBuffer = (SampleIndex)(rnbo_fround(this->msToSamps(time - this->getEngine()->getCurrentTime(), this->sr)));
            
                if (this->sampleOffsetIntoNextAudioBuffer >= (SampleIndex)(this->vs))
                    this->sampleOffsetIntoNextAudioBuffer = (SampleIndex)(this->vs) - 1;
            
                if (this->sampleOffsetIntoNextAudioBuffer < 0)
                    this->sampleOffsetIntoNextAudioBuffer = 0;
            }
            
            void assign_defaults()
            {
                p_01_target = 0;
                gate_01_onoff = 0;
                gate_01_out1_number = 0;
                gate_01_out2_number = 0;
                gate_01_out3_number = 0;
                dspexpr_21_in1 = 0;
                dspexpr_21_in2 = 0;
                dspexpr_21_in3 = 1;
                loadmess_04_message = { 1 };
                p_02_target = 0;
                dspexpr_22_in1 = 0;
                dspexpr_22_in2 = 1;
                slide_tilde_03_x = 0;
                slide_tilde_03_up = 0;
                slide_tilde_03_down = 0;
                metro_01_on = 0;
                metro_01_interval = 1000;
                metro_01_interval_setter(metro_01_interval);
                scale_09_inlow = 0;
                scale_09_inhigh = 1000;
                scale_09_outlow = 10;
                scale_09_outhigh = 500;
                scale_09_power = 1;
                random_05_limit = 1000;
                random_05_limit_setter(random_05_limit);
                random_05_seed = 0;
                mstosamps_03_ms = 0;
                gate_02_onoff = 0;
                gate_02_out1_number = 0;
                gate_02_out2_number = 0;
                gate_02_out3_number = 0;
                p_03_target = 0;
                select_03_test1 = 0;
                select_03_test2 = 1;
                select_03_test3 = 2;
                select_03_test4 = 3;
                select_03_test5 = 4;
                select_03_test6 = 5;
                select_03_test7 = 6;
                select_03_test8 = 7;
                select_03_test9 = 8;
                select_03_test10 = 9;
                select_03_test11 = 10;
                expr_01_in1 = 0;
                expr_01_in2 = 1;
                expr_01_out1 = 0;
                gate_03_onoff = 0;
                gate_03_out1_number = 0;
                gate_03_out2_number = 0;
                gate_03_out3_number = 0;
                gate_03_out4_number = 0;
                p_04_target = 0;
                gate_04_onoff = 0;
                gate_04_out1_number = 0;
                gate_04_out2_number = 0;
                gate_04_out3_number = 0;
                gate_04_out4_number = 0;
                p_05_target = 0;
                _currentTime = 0;
                audioProcessSampleCount = 0;
                sampleOffsetIntoNextAudioBuffer = 0;
                zeroBuffer = nullptr;
                dummyBuffer = nullptr;
                signals[0] = nullptr;
                signals[1] = nullptr;
                didAllocateSignals = 0;
                vs = 0;
                maxvs = 0;
                sr = 44100;
                invsr = 0.00002267573696;
                slide_tilde_03_prev = 0;
                metro_01_last = -1;
                metro_01_next = -1;
                stackprotect_count = 0;
                _voiceIndex = 0;
                _noteNumber = 0;
                isMuted = 1;
                parameterOffset = 0;
            }
            
            // member variables
            
                number p_01_target;
                number gate_01_onoff;
                number gate_01_out1_number;
                list gate_01_out1_list;
                number gate_01_out2_number;
                list gate_01_out2_list;
                number gate_01_out3_number;
                list gate_01_out3_list;
                list message_04_set;
                list message_05_set;
                list message_06_set;
                list message_07_set;
                number dspexpr_21_in1;
                number dspexpr_21_in2;
                number dspexpr_21_in3;
                list loadmess_04_message;
                number p_02_target;
                number dspexpr_22_in1;
                number dspexpr_22_in2;
                number slide_tilde_03_x;
                number slide_tilde_03_up;
                number slide_tilde_03_down;
                number metro_01_on;
                number metro_01_interval;
                list scale_09_input;
                number scale_09_inlow;
                number scale_09_inhigh;
                number scale_09_outlow;
                number scale_09_outhigh;
                number scale_09_power;
                list scale_09_out;
                number random_05_limit;
                number random_05_seed;
                number mstosamps_03_ms;
                number gate_02_onoff;
                number gate_02_out1_number;
                list gate_02_out1_list;
                number gate_02_out2_number;
                list gate_02_out2_list;
                number gate_02_out3_number;
                list gate_02_out3_list;
                number p_03_target;
                list message_08_set;
                list message_09_set;
                number select_03_test1;
                number select_03_test2;
                number select_03_test3;
                number select_03_test4;
                number select_03_test5;
                number select_03_test6;
                number select_03_test7;
                number select_03_test8;
                number select_03_test9;
                number select_03_test10;
                number select_03_test11;
                list message_10_set;
                list message_11_set;
                number expr_01_in1;
                number expr_01_in2;
                number expr_01_out1;
                number gate_03_onoff;
                number gate_03_out1_number;
                list gate_03_out1_list;
                number gate_03_out2_number;
                list gate_03_out2_list;
                number gate_03_out3_number;
                list gate_03_out3_list;
                number gate_03_out4_number;
                list gate_03_out4_list;
                number p_04_target;
                list message_12_set;
                list message_13_set;
                list message_14_set;
                number gate_04_onoff;
                number gate_04_out1_number;
                list gate_04_out1_list;
                number gate_04_out2_number;
                list gate_04_out2_list;
                number gate_04_out3_number;
                list gate_04_out3_list;
                number gate_04_out4_number;
                list gate_04_out4_list;
                number p_05_target;
                list message_15_set;
                list message_16_set;
                list message_17_set;
                list message_18_set;
                list message_19_set;
                MillisecondTime _currentTime;
                UInt64 audioProcessSampleCount;
                SampleIndex sampleOffsetIntoNextAudioBuffer;
                signal zeroBuffer;
                signal dummyBuffer;
                SampleValue * signals[2];
                bool didAllocateSignals;
                Index vs;
                Index maxvs;
                number sr;
                number invsr;
                number slide_tilde_03_prev;
                MillisecondTime metro_01_last;
                MillisecondTime metro_01_next;
                UInt random_05_nz_state[4] = { };
                number stackprotect_count;
                Index _voiceIndex;
                Int _noteNumber;
                Index isMuted;
                ParameterIndex parameterOffset;
                RNBOSubpatcher_635* p_01;
                RNBOSubpatcher_636* p_02;
                RNBOSubpatcher_637* p_03;
                RNBOSubpatcher_638* p_04;
                RNBOSubpatcher_639* p_05;
            
    };
    
    class RNBOSubpatcher_652 : public PatcherInterfaceImpl {
            
            friend class RNBOSubpatcher_655;
            friend class LoFiDrifter;
            
            public:
            
            RNBOSubpatcher_652()
            {
            }
            
            ~RNBOSubpatcher_652()
            {
            }
            
            virtual RNBOSubpatcher_655* getPatcher() const {
                return static_cast<RNBOSubpatcher_655 *>(_parentPatcher);
            }
            
            LoFiDrifter* getTopLevelPatcher() {
                return this->getPatcher()->getTopLevelPatcher();
            }
            
            void cancelClockEvents()
            {
                getEngine()->flushClockEvents(this, 892732297, false);
                getEngine()->flushClockEvents(this, 29237386, false);
            }
            
            inline number safediv(number num, number denom) {
                return (denom == 0.0 ? 0.0 : num / denom);
            }
            
            number safepow(number base, number exponent) {
                return fixnan(rnbo_pow(base, exponent));
            }
            
            Index voice() {
                return this->_voiceIndex;
            }
            
            number random(number low, number high) {
                number range = high - low;
                return globalrandom() * range + low;
            }
            
            number maximum(number x, number y) {
                return (x < y ? y : x);
            }
            
            number samplerate() const {
                return this->sr;
            }
            
            Index getNumMidiInputPorts() const {
                return 0;
            }
            
            void processMidiEvent(MillisecondTime , int , ConstByteArray , Index ) {}
            
            Index getNumMidiOutputPorts() const {
                return 0;
            }
            
            void process(
                const SampleValue * const* inputs,
                Index numInputs,
                SampleValue * const* outputs,
                Index numOutputs,
                Index n
            ) {
                RNBO_UNUSED(numInputs);
                RNBO_UNUSED(inputs);
                this->vs = n;
                this->updateTime(this->getEngine()->getCurrentTime());
                SampleValue * out1 = (numOutputs >= 1 && outputs[0] ? outputs[0] : this->dummyBuffer);
                this->noise_tilde_08_perform(this->signals[0], n);
                this->phasor_02_perform(this->phasor_02_freq, this->signals[1], n);
            
                this->sah_tilde_04_perform(
                    this->signals[0],
                    this->signals[1],
                    this->sah_tilde_04_thresh,
                    this->signals[2],
                    n
                );
            
                this->slide_tilde_04_perform(
                    this->signals[2],
                    this->slide_tilde_04_up,
                    this->slide_tilde_04_down,
                    this->signals[1],
                    n
                );
            
                this->scale_tilde_06_perform(
                    this->signals[1],
                    this->scale_tilde_06_lowin,
                    this->scale_tilde_06_hiin,
                    this->scale_tilde_06_lowout,
                    this->scale_tilde_06_highout,
                    this->scale_tilde_06_pow,
                    out1,
                    n
                );
            
                this->stackprotect_perform(n);
                this->audioProcessSampleCount += this->vs;
            }
            
            void prepareToProcess(number sampleRate, Index maxBlockSize, bool force) {
                if (this->maxvs < maxBlockSize || !this->didAllocateSignals) {
                    Index i;
            
                    for (i = 0; i < 3; i++) {
                        this->signals[i] = resizeSignal(this->signals[i], this->maxvs, maxBlockSize);
                    }
            
                    this->phasor_02_sigbuf = resizeSignal(this->phasor_02_sigbuf, this->maxvs, maxBlockSize);
                    this->zeroBuffer = resizeSignal(this->zeroBuffer, this->maxvs, maxBlockSize);
                    this->dummyBuffer = resizeSignal(this->dummyBuffer, this->maxvs, maxBlockSize);
                    this->didAllocateSignals = true;
                }
            
                const bool sampleRateChanged = sampleRate != this->sr;
                const bool maxvsChanged = maxBlockSize != this->maxvs;
                const bool forceDSPSetup = sampleRateChanged || maxvsChanged || force;
            
                if (sampleRateChanged || maxvsChanged) {
                    this->vs = maxBlockSize;
                    this->maxvs = maxBlockSize;
                    this->sr = sampleRate;
                    this->invsr = 1 / sampleRate;
                }
            
                this->phasor_02_dspsetup(forceDSPSetup);
            
                if (sampleRateChanged)
                    this->onSampleRateChanged(sampleRate);
            }
            
            void setProbingTarget(MessageTag id) {
                switch (id) {
                default:
                    {
                    this->setProbingIndex(-1);
                    break;
                    }
                }
            }
            
            void setProbingIndex(ProbingIndex ) {}
            
            Index getProbingChannels(MessageTag outletId) const {
                RNBO_UNUSED(outletId);
                return 0;
            }
            
            Index getIsMuted()  {
                return this->isMuted;
            }
            
            void setIsMuted(Index v)  {
                this->isMuted = v;
            }
            
            void onSampleRateChanged(double ) {}
            
            Index getPatcherSerial() const {
                return 0;
            }
            
            void getState(PatcherStateInterface& ) {}
            
            void setState() {}
            
            void getPreset(PatcherStateInterface& ) {}
            
            void setParameterValue(ParameterIndex , ParameterValue , MillisecondTime ) {}
            
            void processParameterEvent(ParameterIndex index, ParameterValue value, MillisecondTime time) {
                this->setParameterValue(index, value, time);
            }
            
            void processParameterBangEvent(ParameterIndex index, MillisecondTime time) {
                this->setParameterValue(index, this->getParameterValue(index), time);
            }
            
            void processNormalizedParameterEvent(ParameterIndex index, ParameterValue value, MillisecondTime time) {
                this->setParameterValueNormalized(index, value, time);
            }
            
            ParameterValue getParameterValue(ParameterIndex index)  {
                switch (index) {
                default:
                    {
                    return 0;
                    }
                }
            }
            
            ParameterIndex getNumSignalInParameters() const {
                return 0;
            }
            
            ParameterIndex getNumSignalOutParameters() const {
                return 0;
            }
            
            ParameterIndex getNumParameters() const {
                return 0;
            }
            
            ConstCharPointer getParameterName(ParameterIndex index) const {
                switch (index) {
                default:
                    {
                    return "bogus";
                    }
                }
            }
            
            ConstCharPointer getParameterId(ParameterIndex index) const {
                switch (index) {
                default:
                    {
                    return "bogus";
                    }
                }
            }
            
            void getParameterInfo(ParameterIndex , ParameterInfo * ) const {}
            
            void sendParameter(ParameterIndex index, bool ignoreValue) {
                this->getPatcher()->sendParameter(index + this->parameterOffset, ignoreValue);
            }
            
            void setParameterOffset(ParameterIndex offset) {
                this->parameterOffset = offset;
            }
            
            ParameterValue applyStepsToNormalizedParameterValue(ParameterValue normalizedValue, int steps) const {
                if (steps == 1) {
                    if (normalizedValue > 0) {
                        normalizedValue = 1.;
                    }
                } else {
                    ParameterValue oneStep = (number)1. / (steps - 1);
                    ParameterValue numberOfSteps = rnbo_fround(normalizedValue / oneStep * 1 / (number)1) * (number)1;
                    normalizedValue = numberOfSteps * oneStep;
                }
            
                return normalizedValue;
            }
            
            ParameterValue convertToNormalizedParameterValue(ParameterIndex index, ParameterValue value) const {
                switch (index) {
                default:
                    {
                    return value;
                    }
                }
            }
            
            ParameterValue convertFromNormalizedParameterValue(ParameterIndex index, ParameterValue value) const {
                value = (value < 0 ? 0 : (value > 1 ? 1 : value));
            
                switch (index) {
                default:
                    {
                    return value;
                    }
                }
            }
            
            ParameterValue constrainParameterValue(ParameterIndex index, ParameterValue value) const {
                switch (index) {
                default:
                    {
                    return value;
                    }
                }
            }
            
            void scheduleParamInit(ParameterIndex index, Index order) {
                this->getPatcher()->scheduleParamInit(index + this->parameterOffset, order);
            }
            
            void processClockEvent(MillisecondTime time, ClockId index, bool hasValue, ParameterValue value) {
                RNBO_UNUSED(value);
                RNBO_UNUSED(hasValue);
                this->updateTime(time);
            
                switch (index) {
                case 892732297:
                    {
                    this->loadmess_05_startupbang_bang();
                    break;
                    }
                case 29237386:
                    {
                    this->loadmess_06_startupbang_bang();
                    break;
                    }
                }
            }
            
            void processOutletAtCurrentTime(EngineLink* , OutletIndex , ParameterValue ) {}
            
            void processOutletEvent(
                EngineLink* sender,
                OutletIndex index,
                ParameterValue value,
                MillisecondTime time
            ) {
                this->updateTime(time);
                this->processOutletAtCurrentTime(sender, index, value);
            }
            
            void processNumMessage(MessageTag , MessageTag , MillisecondTime , number ) {}
            
            void processListMessage(MessageTag , MessageTag , MillisecondTime , const list& ) {}
            
            void processBangMessage(MessageTag tag, MessageTag objectId, MillisecondTime time) {
                this->updateTime(time);
            
                switch (tag) {
                case TAG("startupbang"):
                    {
                    if (TAG("drifter/crackle[1]/loadmess_obj-3") == objectId)
                        this->loadmess_05_startupbang_bang();
            
                    if (TAG("drifter/crackle[1]/loadmess_obj-2") == objectId)
                        this->loadmess_06_startupbang_bang();
            
                    break;
                    }
                }
            }
            
            MessageTagInfo resolveTag(MessageTag tag) const {
                switch (tag) {
                case TAG("startupbang"):
                    {
                    return "startupbang";
                    }
                case TAG("drifter/crackle[1]/loadmess_obj-3"):
                    {
                    return "drifter/crackle[1]/loadmess_obj-3";
                    }
                case TAG("drifter/crackle[1]/loadmess_obj-2"):
                    {
                    return "drifter/crackle[1]/loadmess_obj-2";
                    }
                }
            
                return nullptr;
            }
            
            DataRef* getDataRef(DataRefIndex index)  {
                switch (index) {
                default:
                    {
                    return nullptr;
                    }
                }
            }
            
            DataRefIndex getNumDataRefs() const {
                return 0;
            }
            
            void fillDataRef(DataRefIndex , DataRef& ) {}
            
            void processDataViewUpdate(DataRefIndex , MillisecondTime ) {}
            
            void initialize() {
                this->assign_defaults();
                this->setState();
            }
            
            protected:
            
            void loadmess_05_startupbang_bang() {
                this->loadmess_05_message_bang();
            }
            
            void loadmess_06_startupbang_bang() {
                this->loadmess_06_message_bang();
            }
            
            void eventinlet_20_out1_bang_bang() {
                this->select_04_input_bang_bang();
            }
            
            void eventinlet_20_out1_list_set(const list& v) {
                {
                    number converted = (v->length > 0 ? v[0] : 0);
                    this->select_04_input_number_set(converted);
                }
            }
            
            number msToSamps(MillisecondTime ms, number sampleRate) {
                return ms * sampleRate * 0.001;
            }
            
            MillisecondTime sampsToMs(SampleIndex samps) {
                return samps * (this->invsr * 1000);
            }
            
            Index getMaxBlockSize() const {
                return this->maxvs;
            }
            
            number getSampleRate() const {
                return this->sr;
            }
            
            bool hasFixedVectorSize() const {
                return false;
            }
            
            Index getNumInputChannels() const {
                return 0;
            }
            
            Index getNumOutputChannels() const {
                return 1;
            }
            
            void initializeObjects() {
                this->noise_tilde_08_init();
            }
            
            void sendOutlet(OutletIndex index, ParameterValue value) {
                this->getEngine()->sendOutlet(this, index, value);
            }
            
            void startup() {
                this->updateTime(this->getEngine()->getCurrentTime());
                this->getEngine()->scheduleClockEvent(this, 892732297, 0 + this->_currentTime);;
                this->getEngine()->scheduleClockEvent(this, 29237386, 0 + this->_currentTime);;
            }
            
            void allocateDataRefs() {}
            
            void phasor_02_freq_set(number v) {
                this->phasor_02_freq = v;
            }
            
            void trigger_55_out1_set(number v) {
                this->phasor_02_freq_set(v);
            }
            
            void trigger_55_input_bang_bang() {
                this->trigger_55_out1_set(42);
            }
            
            void slide_tilde_04_down_set(number v) {
                this->slide_tilde_04_down = v;
            }
            
            void mstosamps_05_out1_set(number v) {
                this->slide_tilde_04_down_set(v);
            }
            
            void mstosamps_05_ms_set(number ms) {
                this->mstosamps_05_ms = ms;
            
                {
                    this->mstosamps_05_out1_set(ms * this->sr * 0.001);
                    return;
                }
            }
            
            void trigger_50_out1_set(number v) {
                this->mstosamps_05_ms_set(v);
            }
            
            void trigger_50_input_bang_bang() {
                this->trigger_50_out1_set(2.5);
            }
            
            void slide_tilde_04_up_set(number v) {
                this->slide_tilde_04_up = v;
            }
            
            void mstosamps_04_out1_set(number v) {
                this->slide_tilde_04_up_set(v);
            }
            
            void mstosamps_04_ms_set(number ms) {
                this->mstosamps_04_ms = ms;
            
                {
                    this->mstosamps_04_out1_set(ms * this->sr * 0.001);
                    return;
                }
            }
            
            void trigger_45_out1_set(number v) {
                this->mstosamps_04_ms_set(v);
            }
            
            void trigger_45_input_bang_bang() {
                this->trigger_45_out1_set(7.4);
            }
            
            void select_04_match1_bang() {
                this->trigger_55_input_bang_bang();
                this->trigger_50_input_bang_bang();
                this->trigger_45_input_bang_bang();
            }
            
            void trigger_56_out1_set(number v) {
                this->phasor_02_freq_set(v);
            }
            
            void trigger_56_input_bang_bang() {
                this->trigger_56_out1_set(22);
            }
            
            void trigger_51_out1_set(number v) {
                this->mstosamps_05_ms_set(v);
            }
            
            void trigger_51_input_bang_bang() {
                this->trigger_51_out1_set(9.1);
            }
            
            void trigger_46_out1_set(number v) {
                this->mstosamps_04_ms_set(v);
            }
            
            void trigger_46_input_bang_bang() {
                this->trigger_46_out1_set(18);
            }
            
            void select_04_match2_bang() {
                this->trigger_56_input_bang_bang();
                this->trigger_51_input_bang_bang();
                this->trigger_46_input_bang_bang();
            }
            
            void trigger_57_out1_set(number v) {
                this->phasor_02_freq_set(v);
            }
            
            void trigger_57_input_bang_bang() {
                this->trigger_57_out1_set(92);
            }
            
            void trigger_52_out1_set(number v) {
                this->mstosamps_05_ms_set(v);
            }
            
            void trigger_52_input_bang_bang() {
                this->trigger_52_out1_set(7);
            }
            
            void trigger_47_out1_set(number v) {
                this->mstosamps_04_ms_set(v);
            }
            
            void trigger_47_input_bang_bang() {
                this->trigger_47_out1_set(3);
            }
            
            void select_04_match3_bang() {
                this->trigger_57_input_bang_bang();
                this->trigger_52_input_bang_bang();
                this->trigger_47_input_bang_bang();
            }
            
            void trigger_58_out1_set(number v) {
                this->phasor_02_freq_set(v);
            }
            
            void trigger_58_input_bang_bang() {
                this->trigger_58_out1_set(14);
            }
            
            void trigger_53_out1_set(number v) {
                this->mstosamps_05_ms_set(v);
            }
            
            void trigger_53_input_bang_bang() {
                this->trigger_53_out1_set(12.7);
            }
            
            void trigger_48_out1_set(number v) {
                this->mstosamps_04_ms_set(v);
            }
            
            void trigger_48_input_bang_bang() {
                this->trigger_48_out1_set(26);
            }
            
            void select_04_match4_bang() {
                this->trigger_58_input_bang_bang();
                this->trigger_53_input_bang_bang();
                this->trigger_48_input_bang_bang();
            }
            
            void trigger_59_out1_set(number v) {
                this->phasor_02_freq_set(v);
            }
            
            void trigger_59_input_bang_bang() {
                this->trigger_59_out1_set(277);
            }
            
            void trigger_54_out1_set(number v) {
                this->mstosamps_05_ms_set(v);
            }
            
            void trigger_54_input_bang_bang() {
                this->trigger_54_out1_set(3.2);
            }
            
            void trigger_49_out1_set(number v) {
                this->mstosamps_04_ms_set(v);
            }
            
            void trigger_49_input_bang_bang() {
                this->trigger_49_out1_set(3);
            }
            
            void select_04_match5_bang() {
                this->trigger_59_input_bang_bang();
                this->trigger_54_input_bang_bang();
                this->trigger_49_input_bang_bang();
            }
            
            void select_04_match6_bang() {}
            
            void select_04_match7_bang() {}
            
            void select_04_match8_bang() {}
            
            void select_04_match9_bang() {}
            
            void select_04_nomatch_number_set(number ) {}
            
            void select_04_input_number_set(number v) {
                if (v == this->select_04_test1)
                    this->select_04_match1_bang();
                else if (v == this->select_04_test2)
                    this->select_04_match2_bang();
                else if (v == this->select_04_test3)
                    this->select_04_match3_bang();
                else if (v == this->select_04_test4)
                    this->select_04_match4_bang();
                else if (v == this->select_04_test5)
                    this->select_04_match5_bang();
                else if (v == this->select_04_test6)
                    this->select_04_match6_bang();
                else if (v == this->select_04_test7)
                    this->select_04_match7_bang();
                else if (v == this->select_04_test8)
                    this->select_04_match8_bang();
                else if (v == this->select_04_test9)
                    this->select_04_match9_bang();
                else
                    this->select_04_nomatch_number_set(v);
            }
            
            void eventinlet_20_out1_number_set(number v) {
                this->select_04_input_number_set(v);
            }
            
            void scale_tilde_06_lowout_set(number v) {
                this->scale_tilde_06_lowout = v;
            }
            
            void loadmess_05_message_bang() {
                list v = this->loadmess_05_message;
            
                {
                    number converted = (v->length > 0 ? v[0] : 0);
                    this->scale_tilde_06_lowout_set(converted);
                }
            }
            
            void scale_tilde_06_highout_set(number v) {
                this->scale_tilde_06_highout = v;
            }
            
            void loadmess_06_message_bang() {
                list v = this->loadmess_06_message;
            
                {
                    number converted = (v->length > 0 ? v[0] : 0);
                    this->scale_tilde_06_highout_set(converted);
                }
            }
            
            void select_04_nomatch_bang_bang() {}
            
            void select_04_input_bang_bang() {
                this->select_04_nomatch_bang_bang();
            }
            
            void noise_tilde_08_perform(SampleValue * out1, Index n) {
                auto __noise_tilde_08_state = this->noise_tilde_08_state;
                Index i;
            
                for (i = 0; i < n; i++) {
                    out1[(Index)i] = xoshiro_next(__noise_tilde_08_state);
                }
            }
            
            void phasor_02_perform(number freq, SampleValue * out, Index n) {
                for (Index i = 0; i < n; i++) {
                    out[(Index)i] = this->phasor_02_ph_next(freq, -1);
                    this->phasor_02_sigbuf[(Index)i] = -1;
                }
            }
            
            void sah_tilde_04_perform(
                const Sample * input,
                const Sample * trig,
                number thresh,
                SampleValue * out,
                Index n
            ) {
                RNBO_UNUSED(thresh);
            
                for (Index i = 0; i < n; i++) {
                    out[(Index)i] = this->sah_tilde_04_s_next(input[(Index)i], trig[(Index)i], 0.5);
                }
            }
            
            void slide_tilde_04_perform(const Sample * x, number up, number down, SampleValue * out1, Index n) {
                auto __slide_tilde_04_prev = this->slide_tilde_04_prev;
                auto iup = this->safediv(1., this->maximum(1., rnbo_abs(up)));
                auto idown = this->safediv(1., this->maximum(1., rnbo_abs(down)));
                Index i;
            
                for (i = 0; i < n; i++) {
                    number temp = x[(Index)i] - __slide_tilde_04_prev;
                    __slide_tilde_04_prev = __slide_tilde_04_prev + ((x[(Index)i] > __slide_tilde_04_prev ? iup : idown)) * temp;
                    out1[(Index)i] = __slide_tilde_04_prev;
                }
            
                this->slide_tilde_04_prev = __slide_tilde_04_prev;
            }
            
            void scale_tilde_06_perform(
                const Sample * x,
                number lowin,
                number hiin,
                number lowout,
                number highout,
                number pow,
                SampleValue * out1,
                Index n
            ) {
                RNBO_UNUSED(pow);
                RNBO_UNUSED(hiin);
                RNBO_UNUSED(lowin);
                auto inscale = this->safediv(1., 1 - -1);
                number outdiff = highout - lowout;
                Index i;
            
                for (i = 0; i < n; i++) {
                    number value = (x[(Index)i] - -1) * inscale;
                    value = value * outdiff + lowout;
                    out1[(Index)i] = value;
                }
            }
            
            void stackprotect_perform(Index n) {
                RNBO_UNUSED(n);
                auto __stackprotect_count = this->stackprotect_count;
                __stackprotect_count = 0;
                this->stackprotect_count = __stackprotect_count;
            }
            
            void noise_tilde_08_init() {
                this->noise_tilde_08_reset();
            }
            
            void noise_tilde_08_reset() {
                xoshiro_reset(
                    systemticks() + this->voice() + this->random(0, 10000),
                    this->noise_tilde_08_state
                );
            }
            
            number sah_tilde_04_s_next(number x, number trig, number thresh) {
                if (this->sah_tilde_04_s_prev <= thresh && trig > thresh)
                    this->sah_tilde_04_s_value = x;
            
                this->sah_tilde_04_s_prev = trig;
                return this->sah_tilde_04_s_value;
            }
            
            void sah_tilde_04_s_reset() {
                this->sah_tilde_04_s_prev = 0.;
                this->sah_tilde_04_s_value = 0.;
            }
            
            number phasor_02_ph_next(number freq, number reset) {
                RNBO_UNUSED(reset);
                number pincr = freq * this->phasor_02_ph_conv;
            
                if (this->phasor_02_ph_currentPhase < 0.)
                    this->phasor_02_ph_currentPhase = 1. + this->phasor_02_ph_currentPhase;
            
                if (this->phasor_02_ph_currentPhase > 1.)
                    this->phasor_02_ph_currentPhase = this->phasor_02_ph_currentPhase - 1.;
            
                number tmp = this->phasor_02_ph_currentPhase;
                this->phasor_02_ph_currentPhase += pincr;
                return tmp;
            }
            
            void phasor_02_ph_reset() {
                this->phasor_02_ph_currentPhase = 0;
            }
            
            void phasor_02_ph_dspsetup() {
                this->phasor_02_ph_conv = (number)1 / this->sr;
            }
            
            void phasor_02_dspsetup(bool force) {
                if ((bool)(this->phasor_02_setupDone) && (bool)(!(bool)(force)))
                    return;
            
                this->phasor_02_conv = (number)1 / this->samplerate();
                this->phasor_02_setupDone = true;
                this->phasor_02_ph_dspsetup();
            }
            
            bool stackprotect_check() {
                this->stackprotect_count++;
            
                if (this->stackprotect_count > 128) {
                    console->log("STACK OVERFLOW DETECTED - stopped processing branch !");
                    return true;
                }
            
                return false;
            }
            
            void updateTime(MillisecondTime time) {
                this->_currentTime = time;
                this->sampleOffsetIntoNextAudioBuffer = (SampleIndex)(rnbo_fround(this->msToSamps(time - this->getEngine()->getCurrentTime(), this->sr)));
            
                if (this->sampleOffsetIntoNextAudioBuffer >= (SampleIndex)(this->vs))
                    this->sampleOffsetIntoNextAudioBuffer = (SampleIndex)(this->vs) - 1;
            
                if (this->sampleOffsetIntoNextAudioBuffer < 0)
                    this->sampleOffsetIntoNextAudioBuffer = 0;
            }
            
            void assign_defaults()
            {
                scale_tilde_06_x = 0;
                scale_tilde_06_lowin = -1;
                scale_tilde_06_hiin = 1;
                scale_tilde_06_lowout = 0;
                scale_tilde_06_highout = 1;
                scale_tilde_06_pow = 1;
                loadmess_05_message = { 0.09 };
                loadmess_06_message = { 1.2 };
                slide_tilde_04_x = 0;
                slide_tilde_04_up = 5;
                slide_tilde_04_down = 5000;
                sah_tilde_04_input = 0;
                sah_tilde_04_trig = -1;
                sah_tilde_04_thresh = 0.5;
                select_04_test1 = 0;
                select_04_test2 = 1;
                select_04_test3 = 2;
                select_04_test4 = 3;
                select_04_test5 = 4;
                select_04_test6 = 5;
                select_04_test7 = 6;
                select_04_test8 = 7;
                select_04_test9 = 8;
                mstosamps_04_ms = 0;
                mstosamps_05_ms = 0;
                phasor_02_freq = 5;
                _currentTime = 0;
                audioProcessSampleCount = 0;
                sampleOffsetIntoNextAudioBuffer = 0;
                zeroBuffer = nullptr;
                dummyBuffer = nullptr;
                signals[0] = nullptr;
                signals[1] = nullptr;
                signals[2] = nullptr;
                didAllocateSignals = 0;
                vs = 0;
                maxvs = 0;
                sr = 44100;
                invsr = 0.00002267573696;
                slide_tilde_04_prev = 0;
                sah_tilde_04_s_prev = 0;
                sah_tilde_04_s_value = 0;
                phasor_02_sigbuf = nullptr;
                phasor_02_lastLockedPhase = 0;
                phasor_02_conv = 0;
                phasor_02_ph_currentPhase = 0;
                phasor_02_ph_conv = 0;
                phasor_02_setupDone = false;
                stackprotect_count = 0;
                _voiceIndex = 0;
                _noteNumber = 0;
                isMuted = 1;
                parameterOffset = 0;
            }
            
            // member variables
            
                number scale_tilde_06_x;
                number scale_tilde_06_lowin;
                number scale_tilde_06_hiin;
                number scale_tilde_06_lowout;
                number scale_tilde_06_highout;
                number scale_tilde_06_pow;
                list loadmess_05_message;
                list loadmess_06_message;
                number slide_tilde_04_x;
                number slide_tilde_04_up;
                number slide_tilde_04_down;
                number sah_tilde_04_input;
                number sah_tilde_04_trig;
                number sah_tilde_04_thresh;
                number select_04_test1;
                number select_04_test2;
                number select_04_test3;
                number select_04_test4;
                number select_04_test5;
                number select_04_test6;
                number select_04_test7;
                number select_04_test8;
                number select_04_test9;
                number mstosamps_04_ms;
                number mstosamps_05_ms;
                number phasor_02_freq;
                MillisecondTime _currentTime;
                UInt64 audioProcessSampleCount;
                SampleIndex sampleOffsetIntoNextAudioBuffer;
                signal zeroBuffer;
                signal dummyBuffer;
                SampleValue * signals[3];
                bool didAllocateSignals;
                Index vs;
                Index maxvs;
                number sr;
                number invsr;
                UInt noise_tilde_08_state[4] = { };
                number slide_tilde_04_prev;
                number sah_tilde_04_s_prev;
                number sah_tilde_04_s_value;
                signal phasor_02_sigbuf;
                number phasor_02_lastLockedPhase;
                number phasor_02_conv;
                number phasor_02_ph_currentPhase;
                number phasor_02_ph_conv;
                bool phasor_02_setupDone;
                number stackprotect_count;
                Index _voiceIndex;
                Int _noteNumber;
                Index isMuted;
                ParameterIndex parameterOffset;
            
    };
    
    class RNBOSubpatcher_653 : public PatcherInterfaceImpl {
            
            friend class RNBOSubpatcher_655;
            friend class LoFiDrifter;
            
            public:
            
            RNBOSubpatcher_653()
            {
            }
            
            ~RNBOSubpatcher_653()
            {
            }
            
            virtual RNBOSubpatcher_655* getPatcher() const {
                return static_cast<RNBOSubpatcher_655 *>(_parentPatcher);
            }
            
            LoFiDrifter* getTopLevelPatcher() {
                return this->getPatcher()->getTopLevelPatcher();
            }
            
            void cancelClockEvents()
            {
                getEngine()->flushClockEvents(this, -281953904, false);
            }
            
            SampleIndex currentsampletime() {
                return this->audioProcessSampleCount + this->sampleOffsetIntoNextAudioBuffer;
            }
            
            number mstosamps(MillisecondTime ms) {
                return ms * this->sr * 0.001;
            }
            
            Index getNumMidiInputPorts() const {
                return 0;
            }
            
            void processMidiEvent(MillisecondTime , int , ConstByteArray , Index ) {}
            
            Index getNumMidiOutputPorts() const {
                return 0;
            }
            
            void process(
                const SampleValue * const* inputs,
                Index numInputs,
                SampleValue * const* outputs,
                Index numOutputs,
                Index n
            ) {
                this->vs = n;
                this->updateTime(this->getEngine()->getCurrentTime());
                SampleValue * out1 = (numOutputs >= 1 && outputs[0] ? outputs[0] : this->dummyBuffer);
                const SampleValue * in1 = (numInputs >= 1 && inputs[0] ? inputs[0] : this->zeroBuffer);
                this->ip_05_perform(this->signals[0], n);
                this->dspexpr_25_perform(in1, this->dspexpr_25_in2, this->dspexpr_25_in3, this->signals[1], n);
                this->linetilde_08_perform(this->signals[2], n);
                this->dspexpr_23_perform(this->signals[0], this->signals[1], this->signals[2], this->signals[3], n);
                this->dspexpr_24_perform(this->signals[3], this->dspexpr_24_in2, this->dspexpr_24_in3, out1, n);
                this->stackprotect_perform(n);
                this->audioProcessSampleCount += this->vs;
            }
            
            void prepareToProcess(number sampleRate, Index maxBlockSize, bool force) {
                if (this->maxvs < maxBlockSize || !this->didAllocateSignals) {
                    Index i;
            
                    for (i = 0; i < 4; i++) {
                        this->signals[i] = resizeSignal(this->signals[i], this->maxvs, maxBlockSize);
                    }
            
                    this->ip_05_sigbuf = resizeSignal(this->ip_05_sigbuf, this->maxvs, maxBlockSize);
                    this->zeroBuffer = resizeSignal(this->zeroBuffer, this->maxvs, maxBlockSize);
                    this->dummyBuffer = resizeSignal(this->dummyBuffer, this->maxvs, maxBlockSize);
                    this->didAllocateSignals = true;
                }
            
                const bool sampleRateChanged = sampleRate != this->sr;
                const bool maxvsChanged = maxBlockSize != this->maxvs;
                const bool forceDSPSetup = sampleRateChanged || maxvsChanged || force;
            
                if (sampleRateChanged || maxvsChanged) {
                    this->vs = maxBlockSize;
                    this->maxvs = maxBlockSize;
                    this->sr = sampleRate;
                    this->invsr = 1 / sampleRate;
                }
            
                this->ip_05_dspsetup(forceDSPSetup);
            
                if (sampleRateChanged)
                    this->onSampleRateChanged(sampleRate);
            }
            
            void setProbingTarget(MessageTag id) {
                switch (id) {
                default:
                    {
                    this->setProbingIndex(-1);
                    break;
                    }
                }
            }
            
            void setProbingIndex(ProbingIndex ) {}
            
            Index getProbingChannels(MessageTag outletId) const {
                RNBO_UNUSED(outletId);
                return 0;
            }
            
            Index getIsMuted()  {
                return this->isMuted;
            }
            
            void setIsMuted(Index v)  {
                this->isMuted = v;
            }
            
            void onSampleRateChanged(double ) {}
            
            Index getPatcherSerial() const {
                return 0;
            }
            
            void getState(PatcherStateInterface& ) {}
            
            void setState() {}
            
            void getPreset(PatcherStateInterface& ) {}
            
            void setParameterValue(ParameterIndex , ParameterValue , MillisecondTime ) {}
            
            void processParameterEvent(ParameterIndex index, ParameterValue value, MillisecondTime time) {
                this->setParameterValue(index, value, time);
            }
            
            void processParameterBangEvent(ParameterIndex index, MillisecondTime time) {
                this->setParameterValue(index, this->getParameterValue(index), time);
            }
            
            void processNormalizedParameterEvent(ParameterIndex index, ParameterValue value, MillisecondTime time) {
                this->setParameterValueNormalized(index, value, time);
            }
            
            ParameterValue getParameterValue(ParameterIndex index)  {
                switch (index) {
                default:
                    {
                    return 0;
                    }
                }
            }
            
            ParameterIndex getNumSignalInParameters() const {
                return 0;
            }
            
            ParameterIndex getNumSignalOutParameters() const {
                return 0;
            }
            
            ParameterIndex getNumParameters() const {
                return 0;
            }
            
            ConstCharPointer getParameterName(ParameterIndex index) const {
                switch (index) {
                default:
                    {
                    return "bogus";
                    }
                }
            }
            
            ConstCharPointer getParameterId(ParameterIndex index) const {
                switch (index) {
                default:
                    {
                    return "bogus";
                    }
                }
            }
            
            void getParameterInfo(ParameterIndex , ParameterInfo * ) const {}
            
            void sendParameter(ParameterIndex index, bool ignoreValue) {
                this->getPatcher()->sendParameter(index + this->parameterOffset, ignoreValue);
            }
            
            void setParameterOffset(ParameterIndex offset) {
                this->parameterOffset = offset;
            }
            
            ParameterValue applyStepsToNormalizedParameterValue(ParameterValue normalizedValue, int steps) const {
                if (steps == 1) {
                    if (normalizedValue > 0) {
                        normalizedValue = 1.;
                    }
                } else {
                    ParameterValue oneStep = (number)1. / (steps - 1);
                    ParameterValue numberOfSteps = rnbo_fround(normalizedValue / oneStep * 1 / (number)1) * (number)1;
                    normalizedValue = numberOfSteps * oneStep;
                }
            
                return normalizedValue;
            }
            
            ParameterValue convertToNormalizedParameterValue(ParameterIndex index, ParameterValue value) const {
                switch (index) {
                default:
                    {
                    return value;
                    }
                }
            }
            
            ParameterValue convertFromNormalizedParameterValue(ParameterIndex index, ParameterValue value) const {
                value = (value < 0 ? 0 : (value > 1 ? 1 : value));
            
                switch (index) {
                default:
                    {
                    return value;
                    }
                }
            }
            
            ParameterValue constrainParameterValue(ParameterIndex index, ParameterValue value) const {
                switch (index) {
                default:
                    {
                    return value;
                    }
                }
            }
            
            void scheduleParamInit(ParameterIndex index, Index order) {
                this->getPatcher()->scheduleParamInit(index + this->parameterOffset, order);
            }
            
            void processClockEvent(MillisecondTime time, ClockId index, bool hasValue, ParameterValue value) {
                RNBO_UNUSED(value);
                RNBO_UNUSED(hasValue);
                this->updateTime(time);
            
                switch (index) {
                case -281953904:
                    {
                    this->linetilde_08_target_bang();
                    break;
                    }
                }
            }
            
            void processOutletAtCurrentTime(EngineLink* , OutletIndex , ParameterValue ) {}
            
            void processOutletEvent(
                EngineLink* sender,
                OutletIndex index,
                ParameterValue value,
                MillisecondTime time
            ) {
                this->updateTime(time);
                this->processOutletAtCurrentTime(sender, index, value);
            }
            
            void processNumMessage(MessageTag , MessageTag , MillisecondTime , number ) {}
            
            void processListMessage(MessageTag , MessageTag , MillisecondTime , const list& ) {}
            
            void processBangMessage(MessageTag , MessageTag , MillisecondTime ) {}
            
            MessageTagInfo resolveTag(MessageTag tag) const {
                switch (tag) {
            
                }
            
                return nullptr;
            }
            
            DataRef* getDataRef(DataRefIndex index)  {
                switch (index) {
                default:
                    {
                    return nullptr;
                    }
                }
            }
            
            DataRefIndex getNumDataRefs() const {
                return 0;
            }
            
            void fillDataRef(DataRefIndex , DataRef& ) {}
            
            void processDataViewUpdate(DataRefIndex , MillisecondTime ) {}
            
            void initialize() {
                this->assign_defaults();
                this->setState();
            }
            
            protected:
            
            void eventinlet_21_out1_bang_bang() {
                this->linetilde_08_segments_bang();
            }
            
            void eventinlet_21_out1_list_set(const list& v) {
                this->linetilde_08_segments_set(v);
            }
            
            void linetilde_08_target_bang() {}
            
            number msToSamps(MillisecondTime ms, number sampleRate) {
                return ms * sampleRate * 0.001;
            }
            
            MillisecondTime sampsToMs(SampleIndex samps) {
                return samps * (this->invsr * 1000);
            }
            
            Index getMaxBlockSize() const {
                return this->maxvs;
            }
            
            number getSampleRate() const {
                return this->sr;
            }
            
            bool hasFixedVectorSize() const {
                return false;
            }
            
            Index getNumInputChannels() const {
                return 1;
            }
            
            Index getNumOutputChannels() const {
                return 1;
            }
            
            void initializeObjects() {
                this->ip_05_init();
            }
            
            void sendOutlet(OutletIndex index, ParameterValue value) {
                this->getEngine()->sendOutlet(this, index, value);
            }
            
            void startup() {}
            
            void allocateDataRefs() {}
            
            void linetilde_08_time_set(number v) {
                this->linetilde_08_time = v;
            }
            
            void linetilde_08_segments_set(const list& v) {
                this->linetilde_08_segments = jsCreateListCopy(v);
            
                if ((bool)(v->length)) {
                    if (v->length == 1 && this->linetilde_08_time == 0) {
                        this->linetilde_08_activeRamps->length = 0;
                        this->linetilde_08_currentValue = v[0];
                    } else {
                        auto currentTime = this->currentsampletime();
                        number lastRampValue = this->linetilde_08_currentValue;
                        number rampEnd = currentTime - this->sampleOffsetIntoNextAudioBuffer;
            
                        for (Index i = 0; i < this->linetilde_08_activeRamps->length; i += 3) {
                            rampEnd = this->linetilde_08_activeRamps[(Index)(i + 2)];
            
                            if (rampEnd > currentTime) {
                                this->linetilde_08_activeRamps[(Index)(i + 2)] = currentTime;
                                number diff = rampEnd - currentTime;
                                number valueDiff = diff * this->linetilde_08_activeRamps[(Index)(i + 1)];
                                lastRampValue = this->linetilde_08_activeRamps[(Index)i] - valueDiff;
                                this->linetilde_08_activeRamps[(Index)i] = lastRampValue;
                                this->linetilde_08_activeRamps->length = i + 3;
                                rampEnd = currentTime;
                            } else {
                                lastRampValue = this->linetilde_08_activeRamps[(Index)i];
                            }
                        }
            
                        if (rampEnd < currentTime) {
                            this->linetilde_08_activeRamps->push(lastRampValue);
                            this->linetilde_08_activeRamps->push(0);
                            this->linetilde_08_activeRamps->push(currentTime);
                        }
            
                        number lastRampEnd = currentTime;
            
                        for (Index i = 0; i < v->length; i += 2) {
                            number destinationValue = v[(Index)i];
                            number inc = 0;
                            number rampTimeInSamples;
            
                            if (v->length > i + 1) {
                                rampTimeInSamples = this->mstosamps(v[(Index)(i + 1)]);
            
                                if ((bool)(this->linetilde_08_keepramp)) {
                                    this->linetilde_08_time_set(v[(Index)(i + 1)]);
                                }
                            } else {
                                rampTimeInSamples = this->mstosamps(this->linetilde_08_time);
                            }
            
                            if (rampTimeInSamples <= 0) {
                                rampTimeInSamples = 1;
                            }
            
                            inc = (destinationValue - lastRampValue) / rampTimeInSamples;
                            lastRampEnd += rampTimeInSamples;
                            this->linetilde_08_activeRamps->push(destinationValue);
                            this->linetilde_08_activeRamps->push(inc);
                            this->linetilde_08_activeRamps->push(lastRampEnd);
                            lastRampValue = destinationValue;
                        }
                    }
                }
            }
            
            void eventinlet_21_out1_number_set(number v) {
                {
                    list converted = {v};
                    this->linetilde_08_segments_set(converted);
                }
            }
            
            void linetilde_08_segments_bang() {
                list v = this->linetilde_08_segments;
            
                if ((bool)(v->length)) {
                    if (v->length == 1 && this->linetilde_08_time == 0) {
                        this->linetilde_08_activeRamps->length = 0;
                        this->linetilde_08_currentValue = v[0];
                    } else {
                        auto currentTime = this->currentsampletime();
                        number lastRampValue = this->linetilde_08_currentValue;
                        number rampEnd = currentTime - this->sampleOffsetIntoNextAudioBuffer;
            
                        for (Index i = 0; i < this->linetilde_08_activeRamps->length; i += 3) {
                            rampEnd = this->linetilde_08_activeRamps[(Index)(i + 2)];
            
                            if (rampEnd > currentTime) {
                                this->linetilde_08_activeRamps[(Index)(i + 2)] = currentTime;
                                number diff = rampEnd - currentTime;
                                number valueDiff = diff * this->linetilde_08_activeRamps[(Index)(i + 1)];
                                lastRampValue = this->linetilde_08_activeRamps[(Index)i] - valueDiff;
                                this->linetilde_08_activeRamps[(Index)i] = lastRampValue;
                                this->linetilde_08_activeRamps->length = i + 3;
                                rampEnd = currentTime;
                            } else {
                                lastRampValue = this->linetilde_08_activeRamps[(Index)i];
                            }
                        }
            
                        if (rampEnd < currentTime) {
                            this->linetilde_08_activeRamps->push(lastRampValue);
                            this->linetilde_08_activeRamps->push(0);
                            this->linetilde_08_activeRamps->push(currentTime);
                        }
            
                        number lastRampEnd = currentTime;
            
                        for (Index i = 0; i < v->length; i += 2) {
                            number destinationValue = v[(Index)i];
                            number inc = 0;
                            number rampTimeInSamples;
            
                            if (v->length > i + 1) {
                                rampTimeInSamples = this->mstosamps(v[(Index)(i + 1)]);
            
                                if ((bool)(this->linetilde_08_keepramp)) {
                                    this->linetilde_08_time_set(v[(Index)(i + 1)]);
                                }
                            } else {
                                rampTimeInSamples = this->mstosamps(this->linetilde_08_time);
                            }
            
                            if (rampTimeInSamples <= 0) {
                                rampTimeInSamples = 1;
                            }
            
                            inc = (destinationValue - lastRampValue) / rampTimeInSamples;
                            lastRampEnd += rampTimeInSamples;
                            this->linetilde_08_activeRamps->push(destinationValue);
                            this->linetilde_08_activeRamps->push(inc);
                            this->linetilde_08_activeRamps->push(lastRampEnd);
                            lastRampValue = destinationValue;
                        }
                    }
                }
            }
            
            void ip_05_perform(SampleValue * out, Index n) {
                auto __ip_05_lastValue = this->ip_05_lastValue;
                auto __ip_05_lastIndex = this->ip_05_lastIndex;
            
                for (Index i = 0; i < n; i++) {
                    out[(Index)i] = ((SampleIndex)(i) >= __ip_05_lastIndex ? __ip_05_lastValue : this->ip_05_sigbuf[(Index)i]);
                }
            
                __ip_05_lastIndex = 0;
                this->ip_05_lastIndex = __ip_05_lastIndex;
            }
            
            void dspexpr_25_perform(const Sample * in1, number in2, number in3, SampleValue * out1, Index n) {
                RNBO_UNUSED(in3);
                RNBO_UNUSED(in2);
                Index i;
            
                for (i = 0; i < n; i++) {
                    out1[(Index)i] = (in1[(Index)i] > 1.5 ? 1.5 : (in1[(Index)i] < 0 ? 0 : in1[(Index)i]));//#map:_###_obj_###_:1
                }
            }
            
            void linetilde_08_perform(SampleValue * out, Index n) {
                auto __linetilde_08_time = this->linetilde_08_time;
                auto __linetilde_08_keepramp = this->linetilde_08_keepramp;
                auto __linetilde_08_currentValue = this->linetilde_08_currentValue;
                Index i = 0;
            
                if ((bool)(this->linetilde_08_activeRamps->length)) {
                    while ((bool)(this->linetilde_08_activeRamps->length) && i < n) {
                        number destinationValue = this->linetilde_08_activeRamps[0];
                        number inc = this->linetilde_08_activeRamps[1];
                        number rampTimeInSamples = this->linetilde_08_activeRamps[2] - this->audioProcessSampleCount - i;
                        number val = __linetilde_08_currentValue;
            
                        while (rampTimeInSamples > 0 && i < n) {
                            out[(Index)i] = val;
                            val += inc;
                            i++;
                            rampTimeInSamples--;
                        }
            
                        if (rampTimeInSamples <= 0) {
                            val = destinationValue;
                            this->linetilde_08_activeRamps->splice(0, 3);
            
                            if ((bool)(!(bool)(this->linetilde_08_activeRamps->length))) {
                                this->getEngine()->scheduleClockEventWithValue(
                                    this,
                                    -281953904,
                                    this->sampsToMs((SampleIndex)(this->vs)) + this->_currentTime,
                                    0
                                );;
            
                                if ((bool)(!(bool)(__linetilde_08_keepramp))) {
                                    __linetilde_08_time = 0;
                                }
                            }
                        }
            
                        __linetilde_08_currentValue = val;
                    }
                }
            
                while (i < n) {
                    out[(Index)i] = __linetilde_08_currentValue;
                    i++;
                }
            
                this->linetilde_08_currentValue = __linetilde_08_currentValue;
                this->linetilde_08_time = __linetilde_08_time;
            }
            
            void dspexpr_23_perform(
                const Sample * in1,
                const Sample * in2,
                const Sample * in3,
                SampleValue * out1,
                Index n
            ) {
                Index i;
            
                for (i = 0; i < n; i++) {
                    out1[(Index)i] = in1[(Index)i] + in3[(Index)i] * (in2[(Index)i] - in1[(Index)i]);//#map:_###_obj_###_:1
                }
            }
            
            void dspexpr_24_perform(const Sample * in1, number in2, number in3, SampleValue * out1, Index n) {
                RNBO_UNUSED(in3);
                RNBO_UNUSED(in2);
                Index i;
            
                for (i = 0; i < n; i++) {
                    out1[(Index)i] = (in1[(Index)i] > 1.5 ? 1.5 : (in1[(Index)i] < 0 ? 0 : in1[(Index)i]));//#map:_###_obj_###_:1
                }
            }
            
            void stackprotect_perform(Index n) {
                RNBO_UNUSED(n);
                auto __stackprotect_count = this->stackprotect_count;
                __stackprotect_count = 0;
                this->stackprotect_count = __stackprotect_count;
            }
            
            void ip_05_init() {
                this->ip_05_lastValue = this->ip_05_value;
            }
            
            void ip_05_dspsetup(bool force) {
                if ((bool)(this->ip_05_setupDone) && (bool)(!(bool)(force)))
                    return;
            
                this->ip_05_lastIndex = 0;
                this->ip_05_setupDone = true;
            }
            
            bool stackprotect_check() {
                this->stackprotect_count++;
            
                if (this->stackprotect_count > 128) {
                    console->log("STACK OVERFLOW DETECTED - stopped processing branch !");
                    return true;
                }
            
                return false;
            }
            
            void updateTime(MillisecondTime time) {
                this->_currentTime = time;
                this->sampleOffsetIntoNextAudioBuffer = (SampleIndex)(rnbo_fround(this->msToSamps(time - this->getEngine()->getCurrentTime(), this->sr)));
            
                if (this->sampleOffsetIntoNextAudioBuffer >= (SampleIndex)(this->vs))
                    this->sampleOffsetIntoNextAudioBuffer = (SampleIndex)(this->vs) - 1;
            
                if (this->sampleOffsetIntoNextAudioBuffer < 0)
                    this->sampleOffsetIntoNextAudioBuffer = 0;
            }
            
            void assign_defaults()
            {
                ip_05_value = 1;
                ip_05_impulse = 0;
                dspexpr_23_in1 = 0;
                dspexpr_23_in2 = 0;
                dspexpr_23_in3 = 0;
                dspexpr_24_in1 = 0;
                dspexpr_24_in2 = 0;
                dspexpr_24_in3 = 1.5;
                dspexpr_25_in1 = 0;
                dspexpr_25_in2 = 0;
                dspexpr_25_in3 = 1.5;
                linetilde_08_time = 0;
                linetilde_08_keepramp = 0;
                _currentTime = 0;
                audioProcessSampleCount = 0;
                sampleOffsetIntoNextAudioBuffer = 0;
                zeroBuffer = nullptr;
                dummyBuffer = nullptr;
                signals[0] = nullptr;
                signals[1] = nullptr;
                signals[2] = nullptr;
                signals[3] = nullptr;
                didAllocateSignals = 0;
                vs = 0;
                maxvs = 0;
                sr = 44100;
                invsr = 0.00002267573696;
                ip_05_lastIndex = 0;
                ip_05_lastValue = 0;
                ip_05_resetCount = 0;
                ip_05_sigbuf = nullptr;
                ip_05_setupDone = false;
                linetilde_08_currentValue = 10;
                stackprotect_count = 0;
                _voiceIndex = 0;
                _noteNumber = 0;
                isMuted = 1;
                parameterOffset = 0;
            }
            
            // member variables
            
                number ip_05_value;
                number ip_05_impulse;
                number dspexpr_23_in1;
                number dspexpr_23_in2;
                number dspexpr_23_in3;
                number dspexpr_24_in1;
                number dspexpr_24_in2;
                number dspexpr_24_in3;
                number dspexpr_25_in1;
                number dspexpr_25_in2;
                number dspexpr_25_in3;
                list linetilde_08_segments;
                number linetilde_08_time;
                number linetilde_08_keepramp;
                MillisecondTime _currentTime;
                UInt64 audioProcessSampleCount;
                SampleIndex sampleOffsetIntoNextAudioBuffer;
                signal zeroBuffer;
                signal dummyBuffer;
                SampleValue * signals[4];
                bool didAllocateSignals;
                Index vs;
                Index maxvs;
                number sr;
                number invsr;
                SampleIndex ip_05_lastIndex;
                number ip_05_lastValue;
                SampleIndex ip_05_resetCount;
                signal ip_05_sigbuf;
                bool ip_05_setupDone;
                list linetilde_08_activeRamps;
                number linetilde_08_currentValue;
                number stackprotect_count;
                Index _voiceIndex;
                Int _noteNumber;
                Index isMuted;
                ParameterIndex parameterOffset;
            
    };
    
    class RNBOSubpatcher_654 : public PatcherInterfaceImpl {
            
            friend class RNBOSubpatcher_655;
            friend class LoFiDrifter;
            
            public:
            
            RNBOSubpatcher_654()
            {
            }
            
            ~RNBOSubpatcher_654()
            {
            }
            
            virtual RNBOSubpatcher_655* getPatcher() const {
                return static_cast<RNBOSubpatcher_655 *>(_parentPatcher);
            }
            
            LoFiDrifter* getTopLevelPatcher() {
                return this->getPatcher()->getTopLevelPatcher();
            }
            
            void cancelClockEvents()
            {
                getEngine()->flushClockEvents(this, 892732297, false);
                getEngine()->flushClockEvents(this, 1329140575, false);
                getEngine()->flushClockEvents(this, -281953904, false);
            }
            
            Index voice() {
                return this->_voiceIndex;
            }
            
            number random(number low, number high) {
                number range = high - low;
                return globalrandom() * range + low;
            }
            
            inline number safediv(number num, number denom) {
                return (denom == 0.0 ? 0.0 : num / denom);
            }
            
            number maximum(number x, number y) {
                return (x < y ? y : x);
            }
            
            number safepow(number base, number exponent) {
                return fixnan(rnbo_pow(base, exponent));
            }
            
            SampleIndex currentsampletime() {
                return this->audioProcessSampleCount + this->sampleOffsetIntoNextAudioBuffer;
            }
            
            number mstosamps(MillisecondTime ms) {
                return ms * this->sr * 0.001;
            }
            
            number samplerate() const {
                return this->sr;
            }
            
            Index getNumMidiInputPorts() const {
                return 0;
            }
            
            void processMidiEvent(MillisecondTime , int , ConstByteArray , Index ) {}
            
            Index getNumMidiOutputPorts() const {
                return 0;
            }
            
            void process(
                const SampleValue * const* inputs,
                Index numInputs,
                SampleValue * const* outputs,
                Index numOutputs,
                Index n
            ) {
                RNBO_UNUSED(numInputs);
                RNBO_UNUSED(inputs);
                this->vs = n;
                this->updateTime(this->getEngine()->getCurrentTime());
                SampleValue * out1 = (numOutputs >= 1 && outputs[0] ? outputs[0] : this->dummyBuffer);
                this->noise_tilde_09_perform(this->signals[0], n);
                this->linetilde_09_perform(this->signals[1], n);
                this->noise_tilde_10_perform(this->signals[2], n);
                this->feedbackreader_02_perform(this->signals[3], n);
            
                this->cycle_tilde_02_perform(
                    this->signals[3],
                    this->cycle_tilde_02_phase_offset,
                    this->signals[4],
                    this->dummyBuffer,
                    n
                );
            
                this->sah_tilde_05_perform(
                    this->signals[0],
                    this->signals[4],
                    this->sah_tilde_05_thresh,
                    this->signals[3],
                    n
                );
            
                this->scale_tilde_07_perform(
                    this->signals[3],
                    this->scale_tilde_07_lowin,
                    this->scale_tilde_07_hiin,
                    this->scale_tilde_07_lowout,
                    this->scale_tilde_07_highout,
                    this->scale_tilde_07_pow,
                    this->signals[0],
                    n
                );
            
                this->scale_tilde_09_perform(
                    this->signals[4],
                    this->scale_tilde_09_lowin,
                    this->scale_tilde_09_hiin,
                    this->signals[0],
                    this->scale_tilde_09_highout,
                    this->scale_tilde_09_pow,
                    this->signals[3],
                    n
                );
            
                this->slide_tilde_05_perform(this->signals[3], this->signals[1], this->signals[1], out1, n);
            
                this->sah_tilde_06_perform(
                    this->signals[2],
                    this->signals[4],
                    this->sah_tilde_06_thresh,
                    this->signals[1],
                    n
                );
            
                this->scale_tilde_08_perform(
                    this->signals[1],
                    this->scale_tilde_08_lowin,
                    this->scale_tilde_08_hiin,
                    this->scale_tilde_08_lowout,
                    this->scale_tilde_08_highout,
                    this->scale_tilde_08_pow,
                    this->signals[4],
                    n
                );
            
                this->feedbackwriter_02_perform(this->signals[4], n);
                this->stackprotect_perform(n);
                this->audioProcessSampleCount += this->vs;
            }
            
            void prepareToProcess(number sampleRate, Index maxBlockSize, bool force) {
                if (this->maxvs < maxBlockSize || !this->didAllocateSignals) {
                    Index i;
            
                    for (i = 0; i < 5; i++) {
                        this->signals[i] = resizeSignal(this->signals[i], this->maxvs, maxBlockSize);
                    }
            
                    this->feedbacktilde_02_feedbackbuffer = resizeSignal(this->feedbacktilde_02_feedbackbuffer, this->maxvs, maxBlockSize);
                    this->zeroBuffer = resizeSignal(this->zeroBuffer, this->maxvs, maxBlockSize);
                    this->dummyBuffer = resizeSignal(this->dummyBuffer, this->maxvs, maxBlockSize);
                    this->didAllocateSignals = true;
                }
            
                const bool sampleRateChanged = sampleRate != this->sr;
                const bool maxvsChanged = maxBlockSize != this->maxvs;
                const bool forceDSPSetup = sampleRateChanged || maxvsChanged || force;
            
                if (sampleRateChanged || maxvsChanged) {
                    this->vs = maxBlockSize;
                    this->maxvs = maxBlockSize;
                    this->sr = sampleRate;
                    this->invsr = 1 / sampleRate;
                }
            
                this->cycle_tilde_02_dspsetup(forceDSPSetup);
            
                if (sampleRateChanged)
                    this->onSampleRateChanged(sampleRate);
            }
            
            void setProbingTarget(MessageTag id) {
                switch (id) {
                default:
                    {
                    this->setProbingIndex(-1);
                    break;
                    }
                }
            }
            
            void setProbingIndex(ProbingIndex ) {}
            
            Index getProbingChannels(MessageTag outletId) const {
                RNBO_UNUSED(outletId);
                return 0;
            }
            
            Index getIsMuted()  {
                return this->isMuted;
            }
            
            void setIsMuted(Index v)  {
                this->isMuted = v;
            }
            
            void onSampleRateChanged(double ) {}
            
            Index getPatcherSerial() const {
                return 0;
            }
            
            void getState(PatcherStateInterface& ) {}
            
            void setState() {}
            
            void getPreset(PatcherStateInterface& ) {}
            
            void setParameterValue(ParameterIndex , ParameterValue , MillisecondTime ) {}
            
            void processParameterEvent(ParameterIndex index, ParameterValue value, MillisecondTime time) {
                this->setParameterValue(index, value, time);
            }
            
            void processParameterBangEvent(ParameterIndex index, MillisecondTime time) {
                this->setParameterValue(index, this->getParameterValue(index), time);
            }
            
            void processNormalizedParameterEvent(ParameterIndex index, ParameterValue value, MillisecondTime time) {
                this->setParameterValueNormalized(index, value, time);
            }
            
            ParameterValue getParameterValue(ParameterIndex index)  {
                switch (index) {
                default:
                    {
                    return 0;
                    }
                }
            }
            
            ParameterIndex getNumSignalInParameters() const {
                return 0;
            }
            
            ParameterIndex getNumSignalOutParameters() const {
                return 0;
            }
            
            ParameterIndex getNumParameters() const {
                return 0;
            }
            
            ConstCharPointer getParameterName(ParameterIndex index) const {
                switch (index) {
                default:
                    {
                    return "bogus";
                    }
                }
            }
            
            ConstCharPointer getParameterId(ParameterIndex index) const {
                switch (index) {
                default:
                    {
                    return "bogus";
                    }
                }
            }
            
            void getParameterInfo(ParameterIndex , ParameterInfo * ) const {}
            
            void sendParameter(ParameterIndex index, bool ignoreValue) {
                this->getPatcher()->sendParameter(index + this->parameterOffset, ignoreValue);
            }
            
            void setParameterOffset(ParameterIndex offset) {
                this->parameterOffset = offset;
            }
            
            ParameterValue applyStepsToNormalizedParameterValue(ParameterValue normalizedValue, int steps) const {
                if (steps == 1) {
                    if (normalizedValue > 0) {
                        normalizedValue = 1.;
                    }
                } else {
                    ParameterValue oneStep = (number)1. / (steps - 1);
                    ParameterValue numberOfSteps = rnbo_fround(normalizedValue / oneStep * 1 / (number)1) * (number)1;
                    normalizedValue = numberOfSteps * oneStep;
                }
            
                return normalizedValue;
            }
            
            ParameterValue convertToNormalizedParameterValue(ParameterIndex index, ParameterValue value) const {
                switch (index) {
                default:
                    {
                    return value;
                    }
                }
            }
            
            ParameterValue convertFromNormalizedParameterValue(ParameterIndex index, ParameterValue value) const {
                value = (value < 0 ? 0 : (value > 1 ? 1 : value));
            
                switch (index) {
                default:
                    {
                    return value;
                    }
                }
            }
            
            ParameterValue constrainParameterValue(ParameterIndex index, ParameterValue value) const {
                switch (index) {
                default:
                    {
                    return value;
                    }
                }
            }
            
            void scheduleParamInit(ParameterIndex index, Index order) {
                this->getPatcher()->scheduleParamInit(index + this->parameterOffset, order);
            }
            
            void processClockEvent(MillisecondTime time, ClockId index, bool hasValue, ParameterValue value) {
                RNBO_UNUSED(hasValue);
                this->updateTime(time);
            
                switch (index) {
                case 892732297:
                    {
                    this->loadmess_07_startupbang_bang();
                    break;
                    }
                case 1329140575:
                    {
                    this->pipe_02_out1_set(value);
                    break;
                    }
                case -281953904:
                    {
                    this->linetilde_09_target_bang();
                    break;
                    }
                }
            }
            
            void processOutletAtCurrentTime(EngineLink* , OutletIndex , ParameterValue ) {}
            
            void processOutletEvent(
                EngineLink* sender,
                OutletIndex index,
                ParameterValue value,
                MillisecondTime time
            ) {
                this->updateTime(time);
                this->processOutletAtCurrentTime(sender, index, value);
            }
            
            void processNumMessage(MessageTag tag, MessageTag objectId, MillisecondTime time, number payload) {
                this->updateTime(time);
            
                switch (tag) {
                case TAG("listin"):
                    {
                    if (TAG("drifter/warble[1]/message_obj-36") == objectId)
                        this->message_20_listin_number_set(payload);
            
                    break;
                    }
                }
            }
            
            void processListMessage(
                MessageTag tag,
                MessageTag objectId,
                MillisecondTime time,
                const list& payload
            ) {
                this->updateTime(time);
            
                switch (tag) {
                case TAG("listin"):
                    {
                    if (TAG("drifter/warble[1]/message_obj-36") == objectId)
                        this->message_20_listin_list_set(payload);
            
                    break;
                    }
                }
            }
            
            void processBangMessage(MessageTag tag, MessageTag objectId, MillisecondTime time) {
                this->updateTime(time);
            
                switch (tag) {
                case TAG("startupbang"):
                    {
                    if (TAG("drifter/warble[1]/loadmess_obj-27") == objectId)
                        this->loadmess_07_startupbang_bang();
            
                    break;
                    }
                case TAG("listin"):
                    {
                    if (TAG("drifter/warble[1]/message_obj-36") == objectId)
                        this->message_20_listin_bang_bang();
            
                    break;
                    }
                case TAG("bangin"):
                    {
                    if (TAG("drifter/warble[1]/button_obj-41") == objectId)
                        this->button_03_bangin_bang();
            
                    break;
                    }
                }
            }
            
            MessageTagInfo resolveTag(MessageTag tag) const {
                switch (tag) {
                case TAG("listout"):
                    {
                    return "listout";
                    }
                case TAG("drifter/warble[1]/message_obj-36"):
                    {
                    return "drifter/warble[1]/message_obj-36";
                    }
                case TAG("bangout"):
                    {
                    return "bangout";
                    }
                case TAG("drifter/warble[1]/button_obj-41"):
                    {
                    return "drifter/warble[1]/button_obj-41";
                    }
                case TAG("startupbang"):
                    {
                    return "startupbang";
                    }
                case TAG("drifter/warble[1]/loadmess_obj-27"):
                    {
                    return "drifter/warble[1]/loadmess_obj-27";
                    }
                case TAG("listin"):
                    {
                    return "listin";
                    }
                case TAG("bangin"):
                    {
                    return "bangin";
                    }
                }
            
                return nullptr;
            }
            
            DataRef* getDataRef(DataRefIndex index)  {
                switch (index) {
                default:
                    {
                    return nullptr;
                    }
                }
            }
            
            DataRefIndex getNumDataRefs() const {
                return 0;
            }
            
            void fillDataRef(DataRefIndex , DataRef& ) {}
            
            void processDataViewUpdate(DataRefIndex index, MillisecondTime time) {
                this->updateTime(time);
            
                if (index == 0) {
                    this->cycle_tilde_02_buffer = new Float64Buffer(this->getPatcher()->getPatcher()->RNBODefaultSinus);
                    this->cycle_tilde_02_bufferUpdated();
                }
            }
            
            void initialize() {
                this->assign_defaults();
                this->setState();
                this->cycle_tilde_02_buffer = new Float64Buffer(this->getPatcher()->getPatcher()->RNBODefaultSinus);
            }
            
            protected:
            
            void loadmess_07_startupbang_bang() {
                this->loadmess_07_message_bang();
            }
            
            void message_20_listin_list_set(const list& v) {
                this->message_20_set_set(v);
            }
            
            void message_20_listin_number_set(number v) {
                this->message_20_set_set(v);
            }
            
            void message_20_listin_bang_bang() {
                this->message_20_trigger_bang();
            }
            
            void button_03_bangin_bang() {
                this->button_03_bangval_bang();
            }
            
            void pipe_02_out1_set(number v) {
                this->select_05_input_number_set(v);
            }
            
            void eventinlet_22_out1_bang_bang() {
                this->pipe_02_in1_bang();
                this->button_03_bangval_bang();
            }
            
            void eventinlet_22_out1_list_set(const list& v) {
                {
                    if (v->length > 1)
                        this->pipe_02_time_set(v[1]);
            
                    number converted = (v->length > 0 ? v[0] : 0);
                    this->pipe_02_in1_set(converted);
                }
            
                this->button_03_bangval_bang();
            }
            
            void linetilde_09_target_bang() {}
            
            number msToSamps(MillisecondTime ms, number sampleRate) {
                return ms * sampleRate * 0.001;
            }
            
            MillisecondTime sampsToMs(SampleIndex samps) {
                return samps * (this->invsr * 1000);
            }
            
            Index getMaxBlockSize() const {
                return this->maxvs;
            }
            
            number getSampleRate() const {
                return this->sr;
            }
            
            bool hasFixedVectorSize() const {
                return false;
            }
            
            Index getNumInputChannels() const {
                return 0;
            }
            
            Index getNumOutputChannels() const {
                return 1;
            }
            
            void initializeObjects() {
                this->noise_tilde_09_init();
                this->message_20_init();
                this->noise_tilde_10_init();
            }
            
            void sendOutlet(OutletIndex index, ParameterValue value) {
                this->getEngine()->sendOutlet(this, index, value);
            }
            
            void startup() {
                this->updateTime(this->getEngine()->getCurrentTime());
                this->getEngine()->scheduleClockEvent(this, 892732297, 0 + this->_currentTime);;
            }
            
            void allocateDataRefs() {
                this->cycle_tilde_02_buffer->requestSize(16384, 1);
                this->cycle_tilde_02_buffer->setSampleRate(this->sr);
                this->cycle_tilde_02_buffer = this->cycle_tilde_02_buffer->allocateIfNeeded();
            }
            
            void pipe_02_in1_set(number v) {
                this->pipe_02_in1 = v;
            
                this->getEngine()->scheduleClockEventWithValue(
                    this,
                    1329140575,
                    this->pipe_02_time + this->_currentTime,
                    this->pipe_02_in1
                );;
            }
            
            void linetilde_09_time_set(number v) {
                this->linetilde_09_time = v;
            }
            
            void linetilde_09_segments_set(const list& v) {
                this->linetilde_09_segments = jsCreateListCopy(v);
            
                if ((bool)(v->length)) {
                    if (v->length == 1 && this->linetilde_09_time == 0) {
                        this->linetilde_09_activeRamps->length = 0;
                        this->linetilde_09_currentValue = v[0];
                    } else {
                        auto currentTime = this->currentsampletime();
                        number lastRampValue = this->linetilde_09_currentValue;
                        number rampEnd = currentTime - this->sampleOffsetIntoNextAudioBuffer;
            
                        for (Index i = 0; i < this->linetilde_09_activeRamps->length; i += 3) {
                            rampEnd = this->linetilde_09_activeRamps[(Index)(i + 2)];
            
                            if (rampEnd > currentTime) {
                                this->linetilde_09_activeRamps[(Index)(i + 2)] = currentTime;
                                number diff = rampEnd - currentTime;
                                number valueDiff = diff * this->linetilde_09_activeRamps[(Index)(i + 1)];
                                lastRampValue = this->linetilde_09_activeRamps[(Index)i] - valueDiff;
                                this->linetilde_09_activeRamps[(Index)i] = lastRampValue;
                                this->linetilde_09_activeRamps->length = i + 3;
                                rampEnd = currentTime;
                            } else {
                                lastRampValue = this->linetilde_09_activeRamps[(Index)i];
                            }
                        }
            
                        if (rampEnd < currentTime) {
                            this->linetilde_09_activeRamps->push(lastRampValue);
                            this->linetilde_09_activeRamps->push(0);
                            this->linetilde_09_activeRamps->push(currentTime);
                        }
            
                        number lastRampEnd = currentTime;
            
                        for (Index i = 0; i < v->length; i += 2) {
                            number destinationValue = v[(Index)i];
                            number inc = 0;
                            number rampTimeInSamples;
            
                            if (v->length > i + 1) {
                                rampTimeInSamples = this->mstosamps(v[(Index)(i + 1)]);
            
                                if ((bool)(this->linetilde_09_keepramp)) {
                                    this->linetilde_09_time_set(v[(Index)(i + 1)]);
                                }
                            } else {
                                rampTimeInSamples = this->mstosamps(this->linetilde_09_time);
                            }
            
                            if (rampTimeInSamples <= 0) {
                                rampTimeInSamples = 1;
                            }
            
                            inc = (destinationValue - lastRampValue) / rampTimeInSamples;
                            lastRampEnd += rampTimeInSamples;
                            this->linetilde_09_activeRamps->push(destinationValue);
                            this->linetilde_09_activeRamps->push(inc);
                            this->linetilde_09_activeRamps->push(lastRampEnd);
                            lastRampValue = destinationValue;
                        }
                    }
                }
            }
            
            void message_20_out_set(const list& v) {
                this->linetilde_09_segments_set(v);
            }
            
            void message_20_trigger_bang() {
                this->message_20_out_set(this->message_20_set);
            }
            
            void button_03_output_bang() {
                this->message_20_trigger_bang();
            }
            
            void button_03_bangval_bang() {
                this->getEngine()->sendBangMessage(TAG("bangout"), TAG("drifter/warble[1]/button_obj-41"), this->_currentTime);;
                this->button_03_output_bang();
            }
            
            void eventinlet_22_out1_number_set(number v) {
                this->pipe_02_in1_set(v);
                this->button_03_bangval_bang();
            }
            
            void scale_tilde_07_lowout_set(number v) {
                this->scale_tilde_07_lowout = v;
            }
            
            void loadmess_07_message_bang() {
                list v = this->loadmess_07_message;
            
                {
                    number converted = (v->length > 0 ? v[0] : 0);
                    this->scale_tilde_07_lowout_set(converted);
                }
            }
            
            void message_20_set_set(const list& v) {
                this->message_20_set = jsCreateListCopy(v);
            
                this->getEngine()->sendListMessage(
                    TAG("listout"),
                    TAG("drifter/warble[1]/message_obj-36"),
                    v,
                    this->_currentTime
                );
            }
            
            void scale_tilde_08_highout_set(number v) {
                this->scale_tilde_08_highout = v;
            }
            
            void trigger_68_out1_set(number v) {
                this->scale_tilde_08_highout_set(v);
            }
            
            void trigger_68_input_bang_bang() {
                this->trigger_68_out1_set(3);
            }
            
            void scale_tilde_08_lowout_set(number v) {
                this->scale_tilde_08_lowout = v;
            }
            
            void trigger_64_out1_set(number v) {
                this->scale_tilde_08_lowout_set(v);
            }
            
            void trigger_64_input_bang_bang() {
                this->trigger_64_out1_set(1);
            }
            
            void scale_tilde_07_highout_set(number v) {
                this->scale_tilde_07_highout = v;
            }
            
            void trigger_60_out1_set(number v) {
                this->scale_tilde_07_highout_set(v);
            }
            
            void trigger_60_input_bang_bang() {
                this->trigger_60_out1_set(0.5);
            }
            
            void select_05_match1_bang() {
                this->trigger_68_input_bang_bang();
                this->trigger_64_input_bang_bang();
                this->trigger_60_input_bang_bang();
            }
            
            void trigger_69_out1_set(number v) {
                this->scale_tilde_08_highout_set(v);
            }
            
            void trigger_69_input_bang_bang() {
                this->trigger_69_out1_set(1);
            }
            
            void trigger_65_out1_set(number v) {
                this->scale_tilde_08_lowout_set(v);
            }
            
            void trigger_65_input_bang_bang() {
                this->trigger_65_out1_set(0.5);
            }
            
            void trigger_61_out1_set(number v) {
                this->scale_tilde_07_highout_set(v);
            }
            
            void trigger_61_input_bang_bang() {
                this->trigger_61_out1_set(1);
            }
            
            void select_05_match2_bang() {
                this->trigger_69_input_bang_bang();
                this->trigger_65_input_bang_bang();
                this->trigger_61_input_bang_bang();
            }
            
            void trigger_70_out1_set(number v) {
                this->scale_tilde_08_highout_set(v);
            }
            
            void trigger_70_input_bang_bang() {
                this->trigger_70_out1_set(7.3);
            }
            
            void trigger_66_out1_set(number v) {
                this->scale_tilde_08_lowout_set(v);
            }
            
            void trigger_66_input_bang_bang() {
                this->trigger_66_out1_set(3);
            }
            
            void trigger_62_out1_set(number v) {
                this->scale_tilde_07_highout_set(v);
            }
            
            void trigger_62_input_bang_bang() {
                this->trigger_62_out1_set(0.715);
            }
            
            void select_05_match3_bang() {
                this->trigger_70_input_bang_bang();
                this->trigger_66_input_bang_bang();
                this->trigger_62_input_bang_bang();
            }
            
            void trigger_71_out1_set(number v) {
                this->scale_tilde_08_highout_set(v);
            }
            
            void trigger_71_input_bang_bang() {
                this->trigger_71_out1_set(0.25);
            }
            
            void trigger_67_out1_set(number v) {
                this->scale_tilde_08_lowout_set(v);
            }
            
            void trigger_67_input_bang_bang() {
                this->trigger_67_out1_set(0.15);
            }
            
            void trigger_63_out1_set(number v) {
                this->scale_tilde_07_highout_set(v);
            }
            
            void trigger_63_input_bang_bang() {
                this->trigger_63_out1_set(1);
            }
            
            void select_05_match4_bang() {
                this->trigger_71_input_bang_bang();
                this->trigger_67_input_bang_bang();
                this->trigger_63_input_bang_bang();
            }
            
            void select_05_match5_bang() {}
            
            void select_05_match6_bang() {}
            
            void select_05_match7_bang() {}
            
            void select_05_match8_bang() {}
            
            void select_05_match9_bang() {}
            
            void select_05_nomatch_number_set(number ) {}
            
            void select_05_input_number_set(number v) {
                if (v == this->select_05_test1)
                    this->select_05_match1_bang();
                else if (v == this->select_05_test2)
                    this->select_05_match2_bang();
                else if (v == this->select_05_test3)
                    this->select_05_match3_bang();
                else if (v == this->select_05_test4)
                    this->select_05_match4_bang();
                else if (v == this->select_05_test5)
                    this->select_05_match5_bang();
                else if (v == this->select_05_test6)
                    this->select_05_match6_bang();
                else if (v == this->select_05_test7)
                    this->select_05_match7_bang();
                else if (v == this->select_05_test8)
                    this->select_05_match8_bang();
                else if (v == this->select_05_test9)
                    this->select_05_match9_bang();
                else
                    this->select_05_nomatch_number_set(v);
            }
            
            void pipe_02_in1_bang() {
                this->getEngine()->scheduleClockEventWithValue(
                    this,
                    1329140575,
                    this->pipe_02_time + this->_currentTime,
                    this->pipe_02_in1
                );;
            }
            
            void pipe_02_time_set(number v) {
                this->pipe_02_time = v;
            }
            
            void noise_tilde_09_perform(SampleValue * out1, Index n) {
                auto __noise_tilde_09_state = this->noise_tilde_09_state;
                Index i;
            
                for (i = 0; i < n; i++) {
                    out1[(Index)i] = xoshiro_next(__noise_tilde_09_state);
                }
            }
            
            void linetilde_09_perform(SampleValue * out, Index n) {
                auto __linetilde_09_time = this->linetilde_09_time;
                auto __linetilde_09_keepramp = this->linetilde_09_keepramp;
                auto __linetilde_09_currentValue = this->linetilde_09_currentValue;
                Index i = 0;
            
                if ((bool)(this->linetilde_09_activeRamps->length)) {
                    while ((bool)(this->linetilde_09_activeRamps->length) && i < n) {
                        number destinationValue = this->linetilde_09_activeRamps[0];
                        number inc = this->linetilde_09_activeRamps[1];
                        number rampTimeInSamples = this->linetilde_09_activeRamps[2] - this->audioProcessSampleCount - i;
                        number val = __linetilde_09_currentValue;
            
                        while (rampTimeInSamples > 0 && i < n) {
                            out[(Index)i] = val;
                            val += inc;
                            i++;
                            rampTimeInSamples--;
                        }
            
                        if (rampTimeInSamples <= 0) {
                            val = destinationValue;
                            this->linetilde_09_activeRamps->splice(0, 3);
            
                            if ((bool)(!(bool)(this->linetilde_09_activeRamps->length))) {
                                this->getEngine()->scheduleClockEventWithValue(
                                    this,
                                    -281953904,
                                    this->sampsToMs((SampleIndex)(this->vs)) + this->_currentTime,
                                    0
                                );;
            
                                if ((bool)(!(bool)(__linetilde_09_keepramp))) {
                                    __linetilde_09_time = 0;
                                }
                            }
                        }
            
                        __linetilde_09_currentValue = val;
                    }
                }
            
                while (i < n) {
                    out[(Index)i] = __linetilde_09_currentValue;
                    i++;
                }
            
                this->linetilde_09_currentValue = __linetilde_09_currentValue;
                this->linetilde_09_time = __linetilde_09_time;
            }
            
            void noise_tilde_10_perform(SampleValue * out1, Index n) {
                auto __noise_tilde_10_state = this->noise_tilde_10_state;
                Index i;
            
                for (i = 0; i < n; i++) {
                    out1[(Index)i] = xoshiro_next(__noise_tilde_10_state);
                }
            }
            
            void feedbackreader_02_perform(SampleValue * output, Index n) {
                auto& buffer = this->feedbacktilde_02_feedbackbuffer;
            
                for (Index i = 0; i < n; i++) {
                    output[(Index)i] = buffer[(Index)i];
                }
            }
            
            void cycle_tilde_02_perform(
                const Sample * frequency,
                number phase_offset,
                SampleValue * out1,
                SampleValue * out2,
                Index n
            ) {
                RNBO_UNUSED(phase_offset);
                auto __cycle_tilde_02_f2i = this->cycle_tilde_02_f2i;
                auto __cycle_tilde_02_buffer = this->cycle_tilde_02_buffer;
                auto __cycle_tilde_02_phasei = this->cycle_tilde_02_phasei;
                Index i;
            
                for (i = 0; i < n; i++) {
                    {
                        uint32_t uint_phase;
            
                        {
                            {
                                uint_phase = __cycle_tilde_02_phasei;
                            }
                        }
            
                        uint32_t idx = (uint32_t)(uint32_rshift(uint_phase, 18));
                        number frac = ((BinOpInt)((BinOpInt)uint_phase & (BinOpInt)262143)) * 3.81471181759574e-6;
                        number y0 = __cycle_tilde_02_buffer[(Index)idx];
                        number y1 = __cycle_tilde_02_buffer[(Index)((BinOpInt)(idx + 1) & (BinOpInt)16383)];
                        number y = y0 + frac * (y1 - y0);
            
                        {
                            uint32_t pincr = (uint32_t)(uint32_trunc(frequency[(Index)i] * __cycle_tilde_02_f2i));
                            __cycle_tilde_02_phasei = uint32_add(__cycle_tilde_02_phasei, pincr);
                        }
            
                        out1[(Index)i] = y;
                        out2[(Index)i] = uint_phase * 0.232830643653869629e-9;
                        continue;
                    }
                }
            
                this->cycle_tilde_02_phasei = __cycle_tilde_02_phasei;
            }
            
            void sah_tilde_05_perform(
                const Sample * input,
                const Sample * trig,
                number thresh,
                SampleValue * out,
                Index n
            ) {
                RNBO_UNUSED(thresh);
            
                for (Index i = 0; i < n; i++) {
                    out[(Index)i] = this->sah_tilde_05_s_next(input[(Index)i], trig[(Index)i], 0.9999);
                }
            }
            
            void scale_tilde_07_perform(
                const Sample * x,
                number lowin,
                number hiin,
                number lowout,
                number highout,
                number pow,
                SampleValue * out1,
                Index n
            ) {
                RNBO_UNUSED(pow);
                RNBO_UNUSED(hiin);
                RNBO_UNUSED(lowin);
                auto inscale = this->safediv(1., 1 - -1);
                number outdiff = highout - lowout;
                Index i;
            
                for (i = 0; i < n; i++) {
                    number value = (x[(Index)i] - -1) * inscale;
                    value = value * outdiff + lowout;
                    out1[(Index)i] = value;
                }
            }
            
            void scale_tilde_09_perform(
                const Sample * x,
                number lowin,
                number hiin,
                const Sample * lowout,
                number highout,
                number pow,
                SampleValue * out1,
                Index n
            ) {
                RNBO_UNUSED(pow);
                RNBO_UNUSED(highout);
                RNBO_UNUSED(hiin);
                RNBO_UNUSED(lowin);
                auto inscale = this->safediv(1., 1 - -1);
                Index i;
            
                for (i = 0; i < n; i++) {
                    number outdiff = 1 - lowout[(Index)i];
                    number value = (x[(Index)i] - -1) * inscale;
                    value = value * outdiff + lowout[(Index)i];
                    out1[(Index)i] = value;
                }
            }
            
            void slide_tilde_05_perform(
                const Sample * x,
                const Sample * up,
                const Sample * down,
                SampleValue * out1,
                Index n
            ) {
                auto __slide_tilde_05_prev = this->slide_tilde_05_prev;
                Index i;
            
                for (i = 0; i < n; i++) {
                    number temp = x[(Index)i] - __slide_tilde_05_prev;
                    auto iup = this->safediv(1., this->maximum(1., rnbo_abs(up[(Index)i])));
                    auto idown = this->safediv(1., this->maximum(1., rnbo_abs(down[(Index)i])));
                    __slide_tilde_05_prev = __slide_tilde_05_prev + ((x[(Index)i] > __slide_tilde_05_prev ? iup : idown)) * temp;
                    out1[(Index)i] = __slide_tilde_05_prev;
                }
            
                this->slide_tilde_05_prev = __slide_tilde_05_prev;
            }
            
            void sah_tilde_06_perform(
                const Sample * input,
                const Sample * trig,
                number thresh,
                SampleValue * out,
                Index n
            ) {
                RNBO_UNUSED(thresh);
            
                for (Index i = 0; i < n; i++) {
                    out[(Index)i] = this->sah_tilde_06_s_next(input[(Index)i], trig[(Index)i], 0.5);
                }
            }
            
            void scale_tilde_08_perform(
                const Sample * x,
                number lowin,
                number hiin,
                number lowout,
                number highout,
                number pow,
                SampleValue * out1,
                Index n
            ) {
                RNBO_UNUSED(pow);
                RNBO_UNUSED(hiin);
                RNBO_UNUSED(lowin);
                auto inscale = this->safediv(1., 1 - -1);
                number outdiff = highout - lowout;
                Index i;
            
                for (i = 0; i < n; i++) {
                    number value = (x[(Index)i] - -1) * inscale;
                    value = value * outdiff + lowout;
                    out1[(Index)i] = value;
                }
            }
            
            void feedbackwriter_02_perform(const SampleValue * input, Index n) {
                auto& buffer = this->feedbacktilde_02_feedbackbuffer;
            
                for (Index i = 0; i < n; i++) {
                    buffer[(Index)i] = input[(Index)i];
                }
            }
            
            void stackprotect_perform(Index n) {
                RNBO_UNUSED(n);
                auto __stackprotect_count = this->stackprotect_count;
                __stackprotect_count = 0;
                this->stackprotect_count = __stackprotect_count;
            }
            
            number sah_tilde_05_s_next(number x, number trig, number thresh) {
                if (this->sah_tilde_05_s_prev <= thresh && trig > thresh)
                    this->sah_tilde_05_s_value = x;
            
                this->sah_tilde_05_s_prev = trig;
                return this->sah_tilde_05_s_value;
            }
            
            void sah_tilde_05_s_reset() {
                this->sah_tilde_05_s_prev = 0.;
                this->sah_tilde_05_s_value = 0.;
            }
            
            void noise_tilde_09_init() {
                this->noise_tilde_09_reset();
            }
            
            void noise_tilde_09_reset() {
                xoshiro_reset(
                    systemticks() + this->voice() + this->random(0, 10000),
                    this->noise_tilde_09_state
                );
            }
            
            void message_20_init() {
                this->message_20_set_set({1, 500});
            }
            
            number sah_tilde_06_s_next(number x, number trig, number thresh) {
                if (this->sah_tilde_06_s_prev <= thresh && trig > thresh)
                    this->sah_tilde_06_s_value = x;
            
                this->sah_tilde_06_s_prev = trig;
                return this->sah_tilde_06_s_value;
            }
            
            void sah_tilde_06_s_reset() {
                this->sah_tilde_06_s_prev = 0.;
                this->sah_tilde_06_s_value = 0.;
            }
            
            void noise_tilde_10_init() {
                this->noise_tilde_10_reset();
            }
            
            void noise_tilde_10_reset() {
                xoshiro_reset(
                    systemticks() + this->voice() + this->random(0, 10000),
                    this->noise_tilde_10_state
                );
            }
            
            number cycle_tilde_02_ph_next(number freq, number reset) {
                {
                    {
                        if (reset >= 0.)
                            this->cycle_tilde_02_ph_currentPhase = reset;
                    }
                }
            
                number pincr = freq * this->cycle_tilde_02_ph_conv;
            
                if (this->cycle_tilde_02_ph_currentPhase < 0.)
                    this->cycle_tilde_02_ph_currentPhase = 1. + this->cycle_tilde_02_ph_currentPhase;
            
                if (this->cycle_tilde_02_ph_currentPhase > 1.)
                    this->cycle_tilde_02_ph_currentPhase = this->cycle_tilde_02_ph_currentPhase - 1.;
            
                number tmp = this->cycle_tilde_02_ph_currentPhase;
                this->cycle_tilde_02_ph_currentPhase += pincr;
                return tmp;
            }
            
            void cycle_tilde_02_ph_reset() {
                this->cycle_tilde_02_ph_currentPhase = 0;
            }
            
            void cycle_tilde_02_ph_dspsetup() {
                this->cycle_tilde_02_ph_conv = (number)1 / this->sr;
            }
            
            void cycle_tilde_02_dspsetup(bool force) {
                if ((bool)(this->cycle_tilde_02_setupDone) && (bool)(!(bool)(force)))
                    return;
            
                this->cycle_tilde_02_phasei = 0;
                this->cycle_tilde_02_f2i = (number)4294967296 / this->samplerate();
                this->cycle_tilde_02_wrap = (long)(this->cycle_tilde_02_buffer->getSize()) - 1;
                this->cycle_tilde_02_setupDone = true;
                this->cycle_tilde_02_ph_dspsetup();
            }
            
            void cycle_tilde_02_bufferUpdated() {
                this->cycle_tilde_02_wrap = (long)(this->cycle_tilde_02_buffer->getSize()) - 1;
            }
            
            bool stackprotect_check() {
                this->stackprotect_count++;
            
                if (this->stackprotect_count > 128) {
                    console->log("STACK OVERFLOW DETECTED - stopped processing branch !");
                    return true;
                }
            
                return false;
            }
            
            void updateTime(MillisecondTime time) {
                this->_currentTime = time;
                this->sampleOffsetIntoNextAudioBuffer = (SampleIndex)(rnbo_fround(this->msToSamps(time - this->getEngine()->getCurrentTime(), this->sr)));
            
                if (this->sampleOffsetIntoNextAudioBuffer >= (SampleIndex)(this->vs))
                    this->sampleOffsetIntoNextAudioBuffer = (SampleIndex)(this->vs) - 1;
            
                if (this->sampleOffsetIntoNextAudioBuffer < 0)
                    this->sampleOffsetIntoNextAudioBuffer = 0;
            }
            
            void assign_defaults()
            {
                loadmess_07_message = { 0.15 };
                sah_tilde_05_input = 0;
                sah_tilde_05_trig = -1;
                sah_tilde_05_thresh = 0.9999;
                slide_tilde_05_x = 0;
                slide_tilde_05_up = 0;
                slide_tilde_05_down = 0;
                scale_tilde_07_x = 0;
                scale_tilde_07_lowin = -1;
                scale_tilde_07_hiin = 1;
                scale_tilde_07_lowout = 0;
                scale_tilde_07_highout = 1;
                scale_tilde_07_pow = 1;
                linetilde_09_time = 0;
                linetilde_09_keepramp = 0;
                sah_tilde_06_input = 0;
                sah_tilde_06_trig = -1;
                sah_tilde_06_thresh = 0.5;
                scale_tilde_08_x = 0;
                scale_tilde_08_lowin = -1;
                scale_tilde_08_hiin = 1;
                scale_tilde_08_lowout = 0.5;
                scale_tilde_08_highout = 10;
                scale_tilde_08_pow = 1;
                scale_tilde_09_x = 0;
                scale_tilde_09_lowin = -1;
                scale_tilde_09_hiin = 1;
                scale_tilde_09_lowout = 0;
                scale_tilde_09_highout = 1;
                scale_tilde_09_pow = 1;
                cycle_tilde_02_frequency = 0.5;
                cycle_tilde_02_phase_offset = 0;
                pipe_02_in1 = 0;
                pipe_02_time = 1;
                select_05_test1 = 0;
                select_05_test2 = 1;
                select_05_test3 = 2;
                select_05_test4 = 3;
                select_05_test5 = 4;
                select_05_test6 = 5;
                select_05_test7 = 6;
                select_05_test8 = 7;
                select_05_test9 = 8;
                _currentTime = 0;
                audioProcessSampleCount = 0;
                sampleOffsetIntoNextAudioBuffer = 0;
                zeroBuffer = nullptr;
                dummyBuffer = nullptr;
                signals[0] = nullptr;
                signals[1] = nullptr;
                signals[2] = nullptr;
                signals[3] = nullptr;
                signals[4] = nullptr;
                didAllocateSignals = 0;
                vs = 0;
                maxvs = 0;
                sr = 44100;
                invsr = 0.00002267573696;
                sah_tilde_05_s_prev = 0;
                sah_tilde_05_s_value = 0;
                slide_tilde_05_prev = 0;
                linetilde_09_currentValue = 0;
                sah_tilde_06_s_prev = 0;
                sah_tilde_06_s_value = 0;
                feedbacktilde_02_feedbackbuffer = nullptr;
                cycle_tilde_02_wrap = 0;
                cycle_tilde_02_ph_currentPhase = 0;
                cycle_tilde_02_ph_conv = 0;
                cycle_tilde_02_setupDone = false;
                stackprotect_count = 0;
                _voiceIndex = 0;
                _noteNumber = 0;
                isMuted = 1;
                parameterOffset = 0;
            }
            
            // member variables
            
                list loadmess_07_message;
                number sah_tilde_05_input;
                number sah_tilde_05_trig;
                number sah_tilde_05_thresh;
                number slide_tilde_05_x;
                number slide_tilde_05_up;
                number slide_tilde_05_down;
                number scale_tilde_07_x;
                number scale_tilde_07_lowin;
                number scale_tilde_07_hiin;
                number scale_tilde_07_lowout;
                number scale_tilde_07_highout;
                number scale_tilde_07_pow;
                list message_20_set;
                list linetilde_09_segments;
                number linetilde_09_time;
                number linetilde_09_keepramp;
                number sah_tilde_06_input;
                number sah_tilde_06_trig;
                number sah_tilde_06_thresh;
                number scale_tilde_08_x;
                number scale_tilde_08_lowin;
                number scale_tilde_08_hiin;
                number scale_tilde_08_lowout;
                number scale_tilde_08_highout;
                number scale_tilde_08_pow;
                number scale_tilde_09_x;
                number scale_tilde_09_lowin;
                number scale_tilde_09_hiin;
                number scale_tilde_09_lowout;
                number scale_tilde_09_highout;
                number scale_tilde_09_pow;
                number cycle_tilde_02_frequency;
                number cycle_tilde_02_phase_offset;
                number pipe_02_in1;
                number pipe_02_time;
                number select_05_test1;
                number select_05_test2;
                number select_05_test3;
                number select_05_test4;
                number select_05_test5;
                number select_05_test6;
                number select_05_test7;
                number select_05_test8;
                number select_05_test9;
                MillisecondTime _currentTime;
                UInt64 audioProcessSampleCount;
                SampleIndex sampleOffsetIntoNextAudioBuffer;
                signal zeroBuffer;
                signal dummyBuffer;
                SampleValue * signals[5];
                bool didAllocateSignals;
                Index vs;
                Index maxvs;
                number sr;
                number invsr;
                number sah_tilde_05_s_prev;
                number sah_tilde_05_s_value;
                UInt noise_tilde_09_state[4] = { };
                number slide_tilde_05_prev;
                list linetilde_09_activeRamps;
                number linetilde_09_currentValue;
                number sah_tilde_06_s_prev;
                number sah_tilde_06_s_value;
                UInt noise_tilde_10_state[4] = { };
                signal feedbacktilde_02_feedbackbuffer;
                Float64BufferRef cycle_tilde_02_buffer;
                long cycle_tilde_02_wrap;
                uint32_t cycle_tilde_02_phasei;
                SampleValue cycle_tilde_02_f2i;
                number cycle_tilde_02_ph_currentPhase;
                number cycle_tilde_02_ph_conv;
                bool cycle_tilde_02_setupDone;
                number stackprotect_count;
                Index _voiceIndex;
                Int _noteNumber;
                Index isMuted;
                ParameterIndex parameterOffset;
            
    };
    
    RNBOSubpatcher_655()
    {
    }
    
    ~RNBOSubpatcher_655()
    {
        delete this->p_06;
        delete this->p_07;
        delete this->p_08;
        delete this->p_09;
        delete this->p_10;
        delete this->p_11;
        delete this->p_12;
        delete this->p_13;
        delete this->p_14;
        delete this->p_15;
        delete this->p_16;
        delete this->p_17;
        delete this->p_18;
        delete this->p_19;
        delete this->p_20;
    }
    
    virtual LoFiDrifter* getPatcher() const {
        return static_cast<LoFiDrifter *>(_parentPatcher);
    }
    
    LoFiDrifter* getTopLevelPatcher() {
        return this->getPatcher()->getTopLevelPatcher();
    }
    
    void cancelClockEvents()
    {
        getEngine()->flushClockEvents(this, 892732297, false);
        getEngine()->flushClockEvents(this, -1697752436, false);
        getEngine()->flushClockEvents(this, 1733719949, false);
        getEngine()->flushClockEvents(this, 29237386, false);
        getEngine()->flushClockEvents(this, -834257525, false);
        getEngine()->flushClockEvents(this, -856764784, false);
        getEngine()->flushClockEvents(this, 6730127, false);
        getEngine()->flushClockEvents(this, 870225038, false);
        getEngine()->flushClockEvents(this, -1720259695, false);
        getEngine()->flushClockEvents(this, -281953904, false);
        getEngine()->flushClockEvents(this, -1841075377, false);
    }
    
    SampleIndex currentsampletime() {
        return this->audioProcessSampleCount + this->sampleOffsetIntoNextAudioBuffer;
    }
    
    number mstosamps(MillisecondTime ms) {
        return ms * this->sr * 0.001;
    }
    
    inline number safediv(number num, number denom) {
        return (denom == 0.0 ? 0.0 : num / denom);
    }
    
    number safepow(number base, number exponent) {
        return fixnan(rnbo_pow(base, exponent));
    }
    
    number scale(
        number x,
        number lowin,
        number hiin,
        number lowout,
        number highout,
        number pow
    ) {
        auto inscale = this->safediv(1., hiin - lowin);
        number outdiff = highout - lowout;
        number value = (x - lowin) * inscale;
    
        if (pow != 1) {
            if (value > 0)
                value = this->safepow(value, pow);
            else
                value = -this->safepow(-value, pow);
        }
    
        value = value * outdiff + lowout;
        return value;
    }
    
    Index voice() {
        return this->_voiceIndex;
    }
    
    number random(number low, number high) {
        number range = high - low;
        return globalrandom() * range + low;
    }
    
    number maximum(number x, number y) {
        return (x < y ? y : x);
    }
    
    ParameterValue tonormalized(ParameterIndex index, ParameterValue value) {
        return this->convertToNormalizedParameterValue(index, value);
    }
    
    ParameterValue fromnormalized(ParameterIndex index, ParameterValue normalizedValue) {
        return this->convertFromNormalizedParameterValue(index, normalizedValue);
    }
    
    Index getNumMidiInputPorts() const {
        return 1;
    }
    
    void processMidiEvent(MillisecondTime time, int port, ConstByteArray data, Index length) {
        this->updateTime(time);
        this->ctlin_01_midihandler(data[0] & 240, (data[0] & 15) + 1, port, data, length);
        this->ctlin_02_midihandler(data[0] & 240, (data[0] & 15) + 1, port, data, length);
        this->ctlin_03_midihandler(data[0] & 240, (data[0] & 15) + 1, port, data, length);
    }
    
    Index getNumMidiOutputPorts() const {
        return 0;
    }
    
    void process(
        const SampleValue * const* inputs,
        Index numInputs,
        SampleValue * const* outputs,
        Index numOutputs,
        Index n
    ) {
        this->vs = n;
        this->updateTime(this->getEngine()->getCurrentTime());
        SampleValue * out1 = (numOutputs >= 1 && outputs[0] ? outputs[0] : this->dummyBuffer);
        SampleValue * out2 = (numOutputs >= 2 && outputs[1] ? outputs[1] : this->dummyBuffer);
        SampleValue * out3 = (numOutputs >= 3 && outputs[2] ? outputs[2] : this->dummyBuffer);
        SampleValue * out4 = (numOutputs >= 4 && outputs[3] ? outputs[3] : this->dummyBuffer);
        const SampleValue * in1 = (numInputs >= 1 && inputs[0] ? inputs[0] : this->zeroBuffer);
        const SampleValue * in2 = (numInputs >= 2 && inputs[1] ? inputs[1] : this->zeroBuffer);
        this->p_06_perform(n);
        this->ip_06_perform(this->signals[0], n);
        this->linetilde_10_perform(this->signals[1], n);
    
        this->dspexpr_26_perform(
            this->signals[1],
            this->dspexpr_26_in2,
            this->dspexpr_26_in3,
            this->signals[2],
            n
        );
    
        this->p_07_perform(this->signals[1], this->dummyBuffer, n);
        this->dspexpr_32_perform(this->signals[1], this->dspexpr_32_in2, this->signals[3], n);
        this->ip_07_perform(this->signals[1], n);
        this->ip_08_perform(this->signals[4], n);
        this->noise_tilde_11_perform(this->signals[5], n);
        this->dspexpr_39_perform(this->signals[5], this->dspexpr_39_in2, this->signals[6], n);
        this->signaladder_01_perform(this->signals[6], this->signals[3], this->signals[3], n);
        this->dspexpr_33_perform(this->signals[3], this->signals[5], n);
        this->ip_09_perform(this->signals[6], n);
        this->p_08_perform(this->signals[7], this->dummyBuffer, n);
        this->dspexpr_49_perform(this->signals[7], this->dspexpr_49_in2, this->signals[8], n);
        this->noise_tilde_12_perform(this->signals[7], n);
        this->dspexpr_50_perform(this->signals[7], this->dspexpr_50_in2, this->signals[9], n);
        this->signaladder_02_perform(this->signals[8], this->signals[9], this->signals[9], n);
        this->dspexpr_48_perform(this->signals[9], this->signals[7], n);
    
        this->dspexpr_47_perform(
            this->signals[7],
            this->signals[5],
            this->dspexpr_47_in3,
            this->signals[8],
            n
        );
    
        this->dspexpr_46_perform(this->signals[8], this->signals[2], this->signals[10], n);
    
        this->dspexpr_43_perform(
            this->signals[5],
            this->signals[7],
            this->dspexpr_43_in3,
            this->signals[8],
            n
        );
    
        this->dspexpr_41_perform(this->signals[8], this->signals[2], this->signals[7], n);
        this->dspexpr_52_perform(in1, this->signals[2], n);
        this->dspexpr_53_perform(in2, this->signals[8], n);
        this->maximum_tilde_01_perform(this->signals[2], this->signals[8], this->signals[5], n);
    
        this->slide_tilde_07_perform(
            this->signals[5],
            this->slide_tilde_07_up,
            this->slide_tilde_07_down,
            this->signals[8],
            n
        );
    
        this->dspexpr_51_perform(
            this->signals[8],
            this->dspexpr_51_in2,
            this->dspexpr_51_in3,
            this->signals[5],
            n
        );
    
        this->scale_tilde_12_perform(
            this->signals[5],
            this->scale_tilde_12_lowin,
            this->scale_tilde_12_hiin,
            this->scale_tilde_12_lowout,
            this->scale_tilde_12_highout,
            this->scale_tilde_12_pow,
            this->signals[8],
            n
        );
    
        this->slide_tilde_06_perform(
            this->signals[8],
            this->slide_tilde_06_up,
            this->slide_tilde_06_down,
            this->signals[5],
            n
        );
    
        this->dspexpr_45_perform(this->signals[10], this->signals[5], this->signals[8], n);
        this->dspexpr_42_perform(this->signals[8], this->dspexpr_42_in2, this->signals[10], n);
        this->dspexpr_34_perform(this->signals[1], this->signals[10], this->signals[2], n);
        this->dspexpr_40_perform(this->signals[7], this->signals[5], this->signals[10], n);
        this->dspexpr_31_perform(this->signals[10], this->dspexpr_31_in2, this->signals[5], n);
        this->dspexpr_27_perform(this->signals[0], this->signals[5], this->signals[7], n);
        this->p_13_perform(this->signals[5], n);
        this->p_11_perform(this->signals[5], this->signals[0], n);
        this->p_15_perform(this->signals[1], n);
        this->p_16_perform(this->signals[1], this->signals[11], n);
        this->p_17_perform(this->signals[12], n);
        this->p_12_perform(this->signals[12], this->signals[13], n);
        this->signaladder_03_perform(this->signals[8], in2, this->signals[8], n);
        this->dspexpr_58_perform(this->signals[8], this->signals[13], this->signals[12], n);
        this->signaladder_04_perform(this->signals[10], in1, this->signals[10], n);
        this->dspexpr_54_perform(this->signals[10], this->signals[13], this->signals[14], n);
        this->dspexpr_57_perform(this->signals[14], this->signals[0], this->signals[15], n);
        this->dspexpr_37_perform(this->signals[2], this->signals[13], this->signals[14], n);
        this->dspexpr_30_perform(this->signals[7], this->signals[13], this->signals[2], n);
        this->dspexpr_29_perform(this->signals[2], this->signals[0], this->signals[13], n);
        this->dspexpr_28_perform(this->signals[13], this->signals[11], this->signals[0], n);
        this->linetilde_11_perform(this->signals[13], n);
        this->dspexpr_38_perform(this->signals[4], this->signals[0], this->signals[13], this->signals[2], n);
    
        this->scale_tilde_10_perform(
            this->signals[2],
            this->scale_tilde_10_lowin,
            this->scale_tilde_10_hiin,
            this->scale_tilde_10_lowout,
            this->scale_tilde_10_highout,
            this->scale_tilde_10_pow,
            out3,
            n
        );
    
        this->p_18_perform(this->signals[2], n);
    
        this->dspexpr_62_perform(
            this->signals[5],
            this->signals[2],
            this->dspexpr_62_in3,
            this->signals[0],
            n
        );
    
        this->p_14_perform(this->signals[0], this->signals[2], n);
        this->dspexpr_61_perform(this->signals[12], this->signals[2], this->signals[0], n);
    
        this->p_10_perform(
            this->signals[15],
            this->signals[0],
            this->signals[12],
            this->signals[5],
            n
        );
    
        this->dspexpr_56_perform(this->signals[12], this->signals[11], this->signals[0], n);
        this->dspexpr_36_perform(this->signals[14], this->signals[2], this->signals[11], n);
        this->p_20_perform(this->signals[2], n);
    
        this->dspexpr_63_perform(
            this->signals[1],
            this->signals[2],
            this->dspexpr_63_in3,
            this->signals[14],
            n
        );
    
        this->p_19_perform(this->signals[14], this->signals[2], n);
        this->dspexpr_35_perform(this->signals[11], this->signals[2], this->signals[14], n);
    
        this->dspexpr_44_perform(
            this->signals[6],
            this->signals[14],
            this->signals[13],
            this->signals[11],
            n
        );
    
        this->scale_tilde_11_perform(
            this->signals[11],
            this->scale_tilde_11_lowin,
            this->scale_tilde_11_hiin,
            this->scale_tilde_11_lowout,
            this->scale_tilde_11_highout,
            this->scale_tilde_11_pow,
            out4,
            n
        );
    
        this->dspexpr_60_perform(this->signals[5], this->signals[2], this->signals[11], n);
        this->p_09_perform(this->signals[0], this->signals[11], this->signals[2], this->signals[5], n);
        this->dspexpr_55_perform(in1, this->signals[2], this->signals[13], out1, n);
        this->dspexpr_59_perform(in2, this->signals[5], this->signals[13], out2, n);
        this->stackprotect_perform(n);
        this->audioProcessSampleCount += this->vs;
    }
    
    void prepareToProcess(number sampleRate, Index maxBlockSize, bool force) {
        if (this->maxvs < maxBlockSize || !this->didAllocateSignals) {
            Index i;
    
            for (i = 0; i < 16; i++) {
                this->signals[i] = resizeSignal(this->signals[i], this->maxvs, maxBlockSize);
            }
    
            this->ip_06_sigbuf = resizeSignal(this->ip_06_sigbuf, this->maxvs, maxBlockSize);
            this->ip_07_sigbuf = resizeSignal(this->ip_07_sigbuf, this->maxvs, maxBlockSize);
            this->ip_08_sigbuf = resizeSignal(this->ip_08_sigbuf, this->maxvs, maxBlockSize);
            this->ip_09_sigbuf = resizeSignal(this->ip_09_sigbuf, this->maxvs, maxBlockSize);
            this->zeroBuffer = resizeSignal(this->zeroBuffer, this->maxvs, maxBlockSize);
            this->dummyBuffer = resizeSignal(this->dummyBuffer, this->maxvs, maxBlockSize);
            this->didAllocateSignals = true;
        }
    
        const bool sampleRateChanged = sampleRate != this->sr;
        const bool maxvsChanged = maxBlockSize != this->maxvs;
        const bool forceDSPSetup = sampleRateChanged || maxvsChanged || force;
    
        if (sampleRateChanged || maxvsChanged) {
            this->vs = maxBlockSize;
            this->maxvs = maxBlockSize;
            this->sr = sampleRate;
            this->invsr = 1 / sampleRate;
        }
    
        this->ip_06_dspsetup(forceDSPSetup);
        this->ip_07_dspsetup(forceDSPSetup);
        this->ip_08_dspsetup(forceDSPSetup);
        this->ip_09_dspsetup(forceDSPSetup);
        this->p_06->prepareToProcess(sampleRate, maxBlockSize, force);
        this->p_07->prepareToProcess(sampleRate, maxBlockSize, force);
        this->p_08->prepareToProcess(sampleRate, maxBlockSize, force);
        this->p_09->prepareToProcess(sampleRate, maxBlockSize, force);
        this->p_10->prepareToProcess(sampleRate, maxBlockSize, force);
        this->p_11->prepareToProcess(sampleRate, maxBlockSize, force);
        this->p_12->prepareToProcess(sampleRate, maxBlockSize, force);
        this->p_13->prepareToProcess(sampleRate, maxBlockSize, force);
        this->p_14->prepareToProcess(sampleRate, maxBlockSize, force);
        this->p_15->prepareToProcess(sampleRate, maxBlockSize, force);
        this->p_16->prepareToProcess(sampleRate, maxBlockSize, force);
        this->p_17->prepareToProcess(sampleRate, maxBlockSize, force);
        this->p_18->prepareToProcess(sampleRate, maxBlockSize, force);
        this->p_19->prepareToProcess(sampleRate, maxBlockSize, force);
        this->p_20->prepareToProcess(sampleRate, maxBlockSize, force);
    
        if (sampleRateChanged)
            this->onSampleRateChanged(sampleRate);
    }
    
    void setProbingTarget(MessageTag id) {
        switch (id) {
        default:
            {
            this->setProbingIndex(-1);
            break;
            }
        }
    }
    
    void setProbingIndex(ProbingIndex ) {}
    
    Index getProbingChannels(MessageTag outletId) const {
        RNBO_UNUSED(outletId);
        return 0;
    }
    
    Index getIsMuted()  {
        return this->isMuted;
    }
    
    void setIsMuted(Index v)  {
        this->isMuted = v;
    }
    
    void onSampleRateChanged(double ) {}
    
    void processTempoEvent(MillisecondTime time, Tempo tempo) {
        this->updateTime(time);
        this->p_06->processTempoEvent(time, tempo);
        this->p_07->processTempoEvent(time, tempo);
        this->p_08->processTempoEvent(time, tempo);
        this->p_09->processTempoEvent(time, tempo);
        this->p_10->processTempoEvent(time, tempo);
        this->p_11->processTempoEvent(time, tempo);
        this->p_12->processTempoEvent(time, tempo);
        this->p_13->processTempoEvent(time, tempo);
        this->p_14->processTempoEvent(time, tempo);
        this->p_15->processTempoEvent(time, tempo);
        this->p_16->processTempoEvent(time, tempo);
        this->p_17->processTempoEvent(time, tempo);
        this->p_18->processTempoEvent(time, tempo);
        this->p_19->processTempoEvent(time, tempo);
        this->p_20->processTempoEvent(time, tempo);
    }
    
    void processTransportEvent(MillisecondTime time, TransportState state) {
        this->updateTime(time);
        this->p_06->processTransportEvent(time, state);
        this->p_07->processTransportEvent(time, state);
        this->p_08->processTransportEvent(time, state);
        this->p_09->processTransportEvent(time, state);
        this->p_10->processTransportEvent(time, state);
        this->p_11->processTransportEvent(time, state);
        this->p_12->processTransportEvent(time, state);
        this->p_13->processTransportEvent(time, state);
        this->p_14->processTransportEvent(time, state);
        this->p_15->processTransportEvent(time, state);
        this->p_16->processTransportEvent(time, state);
        this->p_17->processTransportEvent(time, state);
        this->p_18->processTransportEvent(time, state);
        this->p_19->processTransportEvent(time, state);
        this->p_20->processTransportEvent(time, state);
    }
    
    void processBeatTimeEvent(MillisecondTime time, BeatTime beattime) {
        this->updateTime(time);
        this->p_06->processBeatTimeEvent(time, beattime);
        this->p_07->processBeatTimeEvent(time, beattime);
        this->p_08->processBeatTimeEvent(time, beattime);
        this->p_09->processBeatTimeEvent(time, beattime);
        this->p_10->processBeatTimeEvent(time, beattime);
        this->p_11->processBeatTimeEvent(time, beattime);
        this->p_12->processBeatTimeEvent(time, beattime);
        this->p_13->processBeatTimeEvent(time, beattime);
        this->p_14->processBeatTimeEvent(time, beattime);
        this->p_15->processBeatTimeEvent(time, beattime);
        this->p_16->processBeatTimeEvent(time, beattime);
        this->p_17->processBeatTimeEvent(time, beattime);
        this->p_18->processBeatTimeEvent(time, beattime);
        this->p_19->processBeatTimeEvent(time, beattime);
        this->p_20->processBeatTimeEvent(time, beattime);
    }
    
    void processTimeSignatureEvent(MillisecondTime time, int numerator, int denominator) {
        this->updateTime(time);
        this->p_06->processTimeSignatureEvent(time, numerator, denominator);
        this->p_07->processTimeSignatureEvent(time, numerator, denominator);
        this->p_08->processTimeSignatureEvent(time, numerator, denominator);
        this->p_09->processTimeSignatureEvent(time, numerator, denominator);
        this->p_10->processTimeSignatureEvent(time, numerator, denominator);
        this->p_11->processTimeSignatureEvent(time, numerator, denominator);
        this->p_12->processTimeSignatureEvent(time, numerator, denominator);
        this->p_13->processTimeSignatureEvent(time, numerator, denominator);
        this->p_14->processTimeSignatureEvent(time, numerator, denominator);
        this->p_15->processTimeSignatureEvent(time, numerator, denominator);
        this->p_16->processTimeSignatureEvent(time, numerator, denominator);
        this->p_17->processTimeSignatureEvent(time, numerator, denominator);
        this->p_18->processTimeSignatureEvent(time, numerator, denominator);
        this->p_19->processTimeSignatureEvent(time, numerator, denominator);
        this->p_20->processTimeSignatureEvent(time, numerator, denominator);
    }
    
    void processBBUEvent(MillisecondTime time, number bars, number beats, number units) {
        this->updateTime(time);
        this->p_06->processBBUEvent(time, bars, beats, units);
        this->p_07->processBBUEvent(time, bars, beats, units);
        this->p_08->processBBUEvent(time, bars, beats, units);
        this->p_09->processBBUEvent(time, bars, beats, units);
        this->p_10->processBBUEvent(time, bars, beats, units);
        this->p_11->processBBUEvent(time, bars, beats, units);
        this->p_12->processBBUEvent(time, bars, beats, units);
        this->p_13->processBBUEvent(time, bars, beats, units);
        this->p_14->processBBUEvent(time, bars, beats, units);
        this->p_15->processBBUEvent(time, bars, beats, units);
        this->p_16->processBBUEvent(time, bars, beats, units);
        this->p_17->processBBUEvent(time, bars, beats, units);
        this->p_18->processBBUEvent(time, bars, beats, units);
        this->p_19->processBBUEvent(time, bars, beats, units);
        this->p_20->processBBUEvent(time, bars, beats, units);
    }
    
    Index getPatcherSerial() const {
        return 0;
    }
    
    void getState(PatcherStateInterface& ) {}
    
    void setState() {
        this->p_06 = new RNBOSubpatcher_640();
        this->p_06->setEngineAndPatcher(this->getEngine(), this);
        this->p_06->initialize();
        this->p_06->setParameterOffset(this->getParameterOffset(this->p_06));
        this->p_07 = new RNBOSubpatcher_641();
        this->p_07->setEngineAndPatcher(this->getEngine(), this);
        this->p_07->initialize();
        this->p_07->setParameterOffset(this->getParameterOffset(this->p_07));
        this->p_08 = new RNBOSubpatcher_642();
        this->p_08->setEngineAndPatcher(this->getEngine(), this);
        this->p_08->initialize();
        this->p_08->setParameterOffset(this->getParameterOffset(this->p_08));
        this->p_09 = new RNBOSubpatcher_643();
        this->p_09->setEngineAndPatcher(this->getEngine(), this);
        this->p_09->initialize();
        this->p_09->setParameterOffset(this->getParameterOffset(this->p_09));
        this->p_10 = new RNBOSubpatcher_644();
        this->p_10->setEngineAndPatcher(this->getEngine(), this);
        this->p_10->initialize();
        this->p_10->setParameterOffset(this->getParameterOffset(this->p_10));
        this->p_11 = new RNBOSubpatcher_645();
        this->p_11->setEngineAndPatcher(this->getEngine(), this);
        this->p_11->initialize();
        this->p_11->setParameterOffset(this->getParameterOffset(this->p_11));
        this->p_12 = new RNBOSubpatcher_646();
        this->p_12->setEngineAndPatcher(this->getEngine(), this);
        this->p_12->initialize();
        this->p_12->setParameterOffset(this->getParameterOffset(this->p_12));
        this->p_13 = new RNBOSubpatcher_647();
        this->p_13->setEngineAndPatcher(this->getEngine(), this);
        this->p_13->initialize();
        this->p_13->setParameterOffset(this->getParameterOffset(this->p_13));
        this->p_14 = new RNBOSubpatcher_648();
        this->p_14->setEngineAndPatcher(this->getEngine(), this);
        this->p_14->initialize();
        this->p_14->setParameterOffset(this->getParameterOffset(this->p_14));
        this->p_15 = new RNBOSubpatcher_649();
        this->p_15->setEngineAndPatcher(this->getEngine(), this);
        this->p_15->initialize();
        this->p_15->setParameterOffset(this->getParameterOffset(this->p_15));
        this->p_16 = new RNBOSubpatcher_650();
        this->p_16->setEngineAndPatcher(this->getEngine(), this);
        this->p_16->initialize();
        this->p_16->setParameterOffset(this->getParameterOffset(this->p_16));
        this->p_17 = new RNBOSubpatcher_651();
        this->p_17->setEngineAndPatcher(this->getEngine(), this);
        this->p_17->initialize();
        this->p_17->setParameterOffset(this->getParameterOffset(this->p_17));
        this->p_18 = new RNBOSubpatcher_652();
        this->p_18->setEngineAndPatcher(this->getEngine(), this);
        this->p_18->initialize();
        this->p_18->setParameterOffset(this->getParameterOffset(this->p_18));
        this->p_19 = new RNBOSubpatcher_653();
        this->p_19->setEngineAndPatcher(this->getEngine(), this);
        this->p_19->initialize();
        this->p_19->setParameterOffset(this->getParameterOffset(this->p_19));
        this->p_20 = new RNBOSubpatcher_654();
        this->p_20->setEngineAndPatcher(this->getEngine(), this);
        this->p_20->initialize();
        this->p_20->setParameterOffset(this->getParameterOffset(this->p_20));
    }
    
    void getPreset(PatcherStateInterface& preset) {
        this->param_01_getPresetValue(getSubState(preset, "hiss"));
        this->param_02_getPresetValue(getSubState(preset, "rippleMode"));
        this->param_03_getPresetValue(getSubState(preset, "mix"));
        this->param_04_getPresetValue(getSubState(preset, "rippleWidth"));
        this->param_05_getPresetValue(getSubState(preset, "ripple"));
        this->param_06_getPresetValue(getSubState(preset, "dropoutMode"));
        this->param_07_getPresetValue(getSubState(preset, "dropout"));
        this->param_08_getPresetValue(getSubState(preset, "driftWidth"));
        this->param_09_getPresetValue(getSubState(preset, "driftMode"));
        this->param_10_getPresetValue(getSubState(preset, "drift"));
        this->p_06->getPreset(getSubState(getSubState(preset, "__sps"), "p_obj-88"));
        this->p_07->getPreset(getSubState(getSubState(preset, "__sps"), "crackle_stereo[1]"));
        this->p_08->getPreset(getSubState(getSubState(preset, "__sps"), "crackle_stereo"));
        this->p_09->getPreset(getSubState(getSubState(preset, "__sps"), "smallGainBump"));
        this->p_10->getPreset(getSubState(getSubState(preset, "__sps"), "smallGainBump[1]"));
        this->p_11->getPreset(getSubState(getSubState(preset, "__sps"), "amount[1]"));
        this->p_12->getPreset(getSubState(getSubState(preset, "__sps"), "amount[2]"));
        this->p_13->getPreset(getSubState(getSubState(preset, "__sps"), "crackle[2]"));
        this->p_14->getPreset(getSubState(getSubState(preset, "__sps"), "amount[4]"));
        this->p_15->getPreset(getSubState(getSubState(preset, "__sps"), "warble[2]"));
        this->p_16->getPreset(getSubState(getSubState(preset, "__sps"), "amount"));
        this->p_17->getPreset(getSubState(getSubState(preset, "__sps"), "dropout[1]"));
        this->p_18->getPreset(getSubState(getSubState(preset, "__sps"), "crackle[1]"));
        this->p_19->getPreset(getSubState(getSubState(preset, "__sps"), "amount[3]"));
        this->p_20->getPreset(getSubState(getSubState(preset, "__sps"), "warble[1]"));
    }
    
    void setParameterValue(ParameterIndex index, ParameterValue v, MillisecondTime time) {
        this->updateTime(time);
    
        switch (index) {
        case 0:
            {
            this->param_01_value_set(v);
            break;
            }
        case 1:
            {
            this->param_02_value_set(v);
            break;
            }
        case 2:
            {
            this->param_03_value_set(v);
            break;
            }
        case 3:
            {
            this->param_04_value_set(v);
            break;
            }
        case 4:
            {
            this->param_05_value_set(v);
            break;
            }
        case 5:
            {
            this->param_06_value_set(v);
            break;
            }
        case 6:
            {
            this->param_07_value_set(v);
            break;
            }
        case 7:
            {
            this->param_08_value_set(v);
            break;
            }
        case 8:
            {
            this->param_09_value_set(v);
            break;
            }
        case 9:
            {
            this->param_10_value_set(v);
            break;
            }
        default:
            {
            index -= 10;
    
            if (index < this->p_06->getNumParameters())
                this->p_06->setParameterValue(index, v, time);
    
            index -= this->p_06->getNumParameters();
    
            if (index < this->p_07->getNumParameters())
                this->p_07->setParameterValue(index, v, time);
    
            index -= this->p_07->getNumParameters();
    
            if (index < this->p_08->getNumParameters())
                this->p_08->setParameterValue(index, v, time);
    
            index -= this->p_08->getNumParameters();
    
            if (index < this->p_09->getNumParameters())
                this->p_09->setParameterValue(index, v, time);
    
            index -= this->p_09->getNumParameters();
    
            if (index < this->p_10->getNumParameters())
                this->p_10->setParameterValue(index, v, time);
    
            index -= this->p_10->getNumParameters();
    
            if (index < this->p_11->getNumParameters())
                this->p_11->setParameterValue(index, v, time);
    
            index -= this->p_11->getNumParameters();
    
            if (index < this->p_12->getNumParameters())
                this->p_12->setParameterValue(index, v, time);
    
            index -= this->p_12->getNumParameters();
    
            if (index < this->p_13->getNumParameters())
                this->p_13->setParameterValue(index, v, time);
    
            index -= this->p_13->getNumParameters();
    
            if (index < this->p_14->getNumParameters())
                this->p_14->setParameterValue(index, v, time);
    
            index -= this->p_14->getNumParameters();
    
            if (index < this->p_15->getNumParameters())
                this->p_15->setParameterValue(index, v, time);
    
            index -= this->p_15->getNumParameters();
    
            if (index < this->p_16->getNumParameters())
                this->p_16->setParameterValue(index, v, time);
    
            index -= this->p_16->getNumParameters();
    
            if (index < this->p_17->getNumParameters())
                this->p_17->setParameterValue(index, v, time);
    
            index -= this->p_17->getNumParameters();
    
            if (index < this->p_18->getNumParameters())
                this->p_18->setParameterValue(index, v, time);
    
            index -= this->p_18->getNumParameters();
    
            if (index < this->p_19->getNumParameters())
                this->p_19->setParameterValue(index, v, time);
    
            index -= this->p_19->getNumParameters();
    
            if (index < this->p_20->getNumParameters())
                this->p_20->setParameterValue(index, v, time);
    
            break;
            }
        }
    }
    
    void processParameterEvent(ParameterIndex index, ParameterValue value, MillisecondTime time) {
        this->setParameterValue(index, value, time);
    }
    
    void processParameterBangEvent(ParameterIndex index, MillisecondTime time) {
        this->setParameterValue(index, this->getParameterValue(index), time);
    }
    
    void processNormalizedParameterEvent(ParameterIndex index, ParameterValue value, MillisecondTime time) {
        this->setParameterValueNormalized(index, value, time);
    }
    
    ParameterValue getParameterValue(ParameterIndex index)  {
        switch (index) {
        case 0:
            {
            return this->param_01_value;
            }
        case 1:
            {
            return this->param_02_value;
            }
        case 2:
            {
            return this->param_03_value;
            }
        case 3:
            {
            return this->param_04_value;
            }
        case 4:
            {
            return this->param_05_value;
            }
        case 5:
            {
            return this->param_06_value;
            }
        case 6:
            {
            return this->param_07_value;
            }
        case 7:
            {
            return this->param_08_value;
            }
        case 8:
            {
            return this->param_09_value;
            }
        case 9:
            {
            return this->param_10_value;
            }
        default:
            {
            index -= 10;
    
            if (index < this->p_06->getNumParameters())
                return this->p_06->getParameterValue(index);
    
            index -= this->p_06->getNumParameters();
    
            if (index < this->p_07->getNumParameters())
                return this->p_07->getParameterValue(index);
    
            index -= this->p_07->getNumParameters();
    
            if (index < this->p_08->getNumParameters())
                return this->p_08->getParameterValue(index);
    
            index -= this->p_08->getNumParameters();
    
            if (index < this->p_09->getNumParameters())
                return this->p_09->getParameterValue(index);
    
            index -= this->p_09->getNumParameters();
    
            if (index < this->p_10->getNumParameters())
                return this->p_10->getParameterValue(index);
    
            index -= this->p_10->getNumParameters();
    
            if (index < this->p_11->getNumParameters())
                return this->p_11->getParameterValue(index);
    
            index -= this->p_11->getNumParameters();
    
            if (index < this->p_12->getNumParameters())
                return this->p_12->getParameterValue(index);
    
            index -= this->p_12->getNumParameters();
    
            if (index < this->p_13->getNumParameters())
                return this->p_13->getParameterValue(index);
    
            index -= this->p_13->getNumParameters();
    
            if (index < this->p_14->getNumParameters())
                return this->p_14->getParameterValue(index);
    
            index -= this->p_14->getNumParameters();
    
            if (index < this->p_15->getNumParameters())
                return this->p_15->getParameterValue(index);
    
            index -= this->p_15->getNumParameters();
    
            if (index < this->p_16->getNumParameters())
                return this->p_16->getParameterValue(index);
    
            index -= this->p_16->getNumParameters();
    
            if (index < this->p_17->getNumParameters())
                return this->p_17->getParameterValue(index);
    
            index -= this->p_17->getNumParameters();
    
            if (index < this->p_18->getNumParameters())
                return this->p_18->getParameterValue(index);
    
            index -= this->p_18->getNumParameters();
    
            if (index < this->p_19->getNumParameters())
                return this->p_19->getParameterValue(index);
    
            index -= this->p_19->getNumParameters();
    
            if (index < this->p_20->getNumParameters())
                return this->p_20->getParameterValue(index);
    
            return 0;
            }
        }
    }
    
    ParameterIndex getNumSignalInParameters() const {
        return 0;
    }
    
    ParameterIndex getNumSignalOutParameters() const {
        return 0;
    }
    
    ParameterIndex getNumParameters() const {
        return 10 + this->p_06->getNumParameters() + this->p_07->getNumParameters() + this->p_08->getNumParameters() + this->p_09->getNumParameters() + this->p_10->getNumParameters() + this->p_11->getNumParameters() + this->p_12->getNumParameters() + this->p_13->getNumParameters() + this->p_14->getNumParameters() + this->p_15->getNumParameters() + this->p_16->getNumParameters() + this->p_17->getNumParameters() + this->p_18->getNumParameters() + this->p_19->getNumParameters() + this->p_20->getNumParameters();
    }
    
    ConstCharPointer getParameterName(ParameterIndex index) const {
        switch (index) {
        case 0:
            {
            return "hiss";
            }
        case 1:
            {
            return "rippleMode";
            }
        case 2:
            {
            return "mix";
            }
        case 3:
            {
            return "rippleWidth";
            }
        case 4:
            {
            return "ripple";
            }
        case 5:
            {
            return "dropoutMode";
            }
        case 6:
            {
            return "dropout";
            }
        case 7:
            {
            return "driftWidth";
            }
        case 8:
            {
            return "driftMode";
            }
        case 9:
            {
            return "drift";
            }
        default:
            {
            index -= 10;
    
            if (index < this->p_06->getNumParameters())
                return this->p_06->getParameterName(index);
    
            index -= this->p_06->getNumParameters();
    
            if (index < this->p_07->getNumParameters())
                return this->p_07->getParameterName(index);
    
            index -= this->p_07->getNumParameters();
    
            if (index < this->p_08->getNumParameters())
                return this->p_08->getParameterName(index);
    
            index -= this->p_08->getNumParameters();
    
            if (index < this->p_09->getNumParameters())
                return this->p_09->getParameterName(index);
    
            index -= this->p_09->getNumParameters();
    
            if (index < this->p_10->getNumParameters())
                return this->p_10->getParameterName(index);
    
            index -= this->p_10->getNumParameters();
    
            if (index < this->p_11->getNumParameters())
                return this->p_11->getParameterName(index);
    
            index -= this->p_11->getNumParameters();
    
            if (index < this->p_12->getNumParameters())
                return this->p_12->getParameterName(index);
    
            index -= this->p_12->getNumParameters();
    
            if (index < this->p_13->getNumParameters())
                return this->p_13->getParameterName(index);
    
            index -= this->p_13->getNumParameters();
    
            if (index < this->p_14->getNumParameters())
                return this->p_14->getParameterName(index);
    
            index -= this->p_14->getNumParameters();
    
            if (index < this->p_15->getNumParameters())
                return this->p_15->getParameterName(index);
    
            index -= this->p_15->getNumParameters();
    
            if (index < this->p_16->getNumParameters())
                return this->p_16->getParameterName(index);
    
            index -= this->p_16->getNumParameters();
    
            if (index < this->p_17->getNumParameters())
                return this->p_17->getParameterName(index);
    
            index -= this->p_17->getNumParameters();
    
            if (index < this->p_18->getNumParameters())
                return this->p_18->getParameterName(index);
    
            index -= this->p_18->getNumParameters();
    
            if (index < this->p_19->getNumParameters())
                return this->p_19->getParameterName(index);
    
            index -= this->p_19->getNumParameters();
    
            if (index < this->p_20->getNumParameters())
                return this->p_20->getParameterName(index);
    
            return "bogus";
            }
        }
    }
    
    ConstCharPointer getParameterId(ParameterIndex index) const {
        switch (index) {
        case 0:
            {
            return "drifter/hiss";
            }
        case 1:
            {
            return "drifter/rippleMode";
            }
        case 2:
            {
            return "drifter/mix";
            }
        case 3:
            {
            return "drifter/rippleWidth";
            }
        case 4:
            {
            return "drifter/ripple";
            }
        case 5:
            {
            return "drifter/dropoutMode";
            }
        case 6:
            {
            return "drifter/dropout";
            }
        case 7:
            {
            return "drifter/driftWidth";
            }
        case 8:
            {
            return "drifter/driftMode";
            }
        case 9:
            {
            return "drifter/drift";
            }
        default:
            {
            index -= 10;
    
            if (index < this->p_06->getNumParameters())
                return this->p_06->getParameterId(index);
    
            index -= this->p_06->getNumParameters();
    
            if (index < this->p_07->getNumParameters())
                return this->p_07->getParameterId(index);
    
            index -= this->p_07->getNumParameters();
    
            if (index < this->p_08->getNumParameters())
                return this->p_08->getParameterId(index);
    
            index -= this->p_08->getNumParameters();
    
            if (index < this->p_09->getNumParameters())
                return this->p_09->getParameterId(index);
    
            index -= this->p_09->getNumParameters();
    
            if (index < this->p_10->getNumParameters())
                return this->p_10->getParameterId(index);
    
            index -= this->p_10->getNumParameters();
    
            if (index < this->p_11->getNumParameters())
                return this->p_11->getParameterId(index);
    
            index -= this->p_11->getNumParameters();
    
            if (index < this->p_12->getNumParameters())
                return this->p_12->getParameterId(index);
    
            index -= this->p_12->getNumParameters();
    
            if (index < this->p_13->getNumParameters())
                return this->p_13->getParameterId(index);
    
            index -= this->p_13->getNumParameters();
    
            if (index < this->p_14->getNumParameters())
                return this->p_14->getParameterId(index);
    
            index -= this->p_14->getNumParameters();
    
            if (index < this->p_15->getNumParameters())
                return this->p_15->getParameterId(index);
    
            index -= this->p_15->getNumParameters();
    
            if (index < this->p_16->getNumParameters())
                return this->p_16->getParameterId(index);
    
            index -= this->p_16->getNumParameters();
    
            if (index < this->p_17->getNumParameters())
                return this->p_17->getParameterId(index);
    
            index -= this->p_17->getNumParameters();
    
            if (index < this->p_18->getNumParameters())
                return this->p_18->getParameterId(index);
    
            index -= this->p_18->getNumParameters();
    
            if (index < this->p_19->getNumParameters())
                return this->p_19->getParameterId(index);
    
            index -= this->p_19->getNumParameters();
    
            if (index < this->p_20->getNumParameters())
                return this->p_20->getParameterId(index);
    
            return "bogus";
            }
        }
    }
    
    void getParameterInfo(ParameterIndex index, ParameterInfo * info) const {
        {
            switch (index) {
            case 0:
                {
                info->type = ParameterTypeNumber;
                info->initialValue = 50;
                info->min = 0;
                info->max = 100;
                info->exponent = 1;
                info->steps = 101;
                info->debug = false;
                info->saveable = true;
                info->transmittable = true;
                info->initialized = true;
                info->visible = true;
                info->displayName = "Hiss";
                info->unit = "%";
                info->ioType = IOTypeUndefined;
                info->signalIndex = INVALID_INDEX;
                break;
                }
            case 1:
                {
                info->type = ParameterTypeNumber;
                info->initialValue = 0;
                info->min = 0;
                info->max = 3;
                info->exponent = 1;
                info->steps = 4;
                static const char * eVal1[] = {"A", "B", "C", "D"};
                info->enumValues = eVal1;
                info->debug = false;
                info->saveable = true;
                info->transmittable = true;
                info->initialized = true;
                info->visible = true;
                info->displayName = "Ripple Mode";
                info->unit = "";
                info->ioType = IOTypeUndefined;
                info->signalIndex = INVALID_INDEX;
                break;
                }
            case 2:
                {
                info->type = ParameterTypeNumber;
                info->initialValue = 100;
                info->min = 0;
                info->max = 100;
                info->exponent = 1;
                info->steps = 101;
                info->debug = false;
                info->saveable = true;
                info->transmittable = true;
                info->initialized = true;
                info->visible = true;
                info->displayName = "Mix";
                info->unit = "%";
                info->ioType = IOTypeUndefined;
                info->signalIndex = INVALID_INDEX;
                break;
                }
            case 3:
                {
                info->type = ParameterTypeNumber;
                info->initialValue = 0;
                info->min = 0;
                info->max = 100;
                info->exponent = 1;
                info->steps = 101;
                info->debug = false;
                info->saveable = true;
                info->transmittable = true;
                info->initialized = true;
                info->visible = true;
                info->displayName = "Ripple Width";
                info->unit = "%";
                info->ioType = IOTypeUndefined;
                info->signalIndex = INVALID_INDEX;
                break;
                }
            case 4:
                {
                info->type = ParameterTypeNumber;
                info->initialValue = 50;
                info->min = 0;
                info->max = 100;
                info->exponent = 1;
                info->steps = 101;
                info->debug = false;
                info->saveable = true;
                info->transmittable = true;
                info->initialized = true;
                info->visible = true;
                info->displayName = "Ripple";
                info->unit = "%";
                info->ioType = IOTypeUndefined;
                info->signalIndex = INVALID_INDEX;
                break;
                }
            case 5:
                {
                info->type = ParameterTypeNumber;
                info->initialValue = 0;
                info->min = 0;
                info->max = 3;
                info->exponent = 1;
                info->steps = 4;
                static const char * eVal5[] = {"A", "B", "C", "D"};
                info->enumValues = eVal5;
                info->debug = false;
                info->saveable = true;
                info->transmittable = true;
                info->initialized = true;
                info->visible = true;
                info->displayName = "Dropout Mode";
                info->unit = "";
                info->ioType = IOTypeUndefined;
                info->signalIndex = INVALID_INDEX;
                break;
                }
            case 6:
                {
                info->type = ParameterTypeNumber;
                info->initialValue = 50;
                info->min = 0;
                info->max = 100;
                info->exponent = 1;
                info->steps = 101;
                info->debug = false;
                info->saveable = true;
                info->transmittable = true;
                info->initialized = true;
                info->visible = true;
                info->displayName = "Dropout";
                info->unit = "%";
                info->ioType = IOTypeUndefined;
                info->signalIndex = INVALID_INDEX;
                break;
                }
            case 7:
                {
                info->type = ParameterTypeNumber;
                info->initialValue = 0;
                info->min = 0;
                info->max = 100;
                info->exponent = 1;
                info->steps = 101;
                info->debug = false;
                info->saveable = true;
                info->transmittable = true;
                info->initialized = true;
                info->visible = true;
                info->displayName = "Drift Width";
                info->unit = "%";
                info->ioType = IOTypeUndefined;
                info->signalIndex = INVALID_INDEX;
                break;
                }
            case 8:
                {
                info->type = ParameterTypeNumber;
                info->initialValue = 0;
                info->min = 0;
                info->max = 3;
                info->exponent = 1;
                info->steps = 4;
                static const char * eVal8[] = {"A", "B", "C", "D"};
                info->enumValues = eVal8;
                info->debug = false;
                info->saveable = true;
                info->transmittable = true;
                info->initialized = true;
                info->visible = true;
                info->displayName = "Drift Mode";
                info->unit = "";
                info->ioType = IOTypeUndefined;
                info->signalIndex = INVALID_INDEX;
                break;
                }
            case 9:
                {
                info->type = ParameterTypeNumber;
                info->initialValue = 50;
                info->min = 0;
                info->max = 100;
                info->exponent = 1;
                info->steps = 101;
                info->debug = false;
                info->saveable = true;
                info->transmittable = true;
                info->initialized = true;
                info->visible = true;
                info->displayName = "Drift";
                info->unit = "%";
                info->ioType = IOTypeUndefined;
                info->signalIndex = INVALID_INDEX;
                break;
                }
            default:
                {
                index -= 10;
    
                if (index < this->p_06->getNumParameters())
                    this->p_06->getParameterInfo(index, info);
    
                index -= this->p_06->getNumParameters();
    
                if (index < this->p_07->getNumParameters())
                    this->p_07->getParameterInfo(index, info);
    
                index -= this->p_07->getNumParameters();
    
                if (index < this->p_08->getNumParameters())
                    this->p_08->getParameterInfo(index, info);
    
                index -= this->p_08->getNumParameters();
    
                if (index < this->p_09->getNumParameters())
                    this->p_09->getParameterInfo(index, info);
    
                index -= this->p_09->getNumParameters();
    
                if (index < this->p_10->getNumParameters())
                    this->p_10->getParameterInfo(index, info);
    
                index -= this->p_10->getNumParameters();
    
                if (index < this->p_11->getNumParameters())
                    this->p_11->getParameterInfo(index, info);
    
                index -= this->p_11->getNumParameters();
    
                if (index < this->p_12->getNumParameters())
                    this->p_12->getParameterInfo(index, info);
    
                index -= this->p_12->getNumParameters();
    
                if (index < this->p_13->getNumParameters())
                    this->p_13->getParameterInfo(index, info);
    
                index -= this->p_13->getNumParameters();
    
                if (index < this->p_14->getNumParameters())
                    this->p_14->getParameterInfo(index, info);
    
                index -= this->p_14->getNumParameters();
    
                if (index < this->p_15->getNumParameters())
                    this->p_15->getParameterInfo(index, info);
    
                index -= this->p_15->getNumParameters();
    
                if (index < this->p_16->getNumParameters())
                    this->p_16->getParameterInfo(index, info);
    
                index -= this->p_16->getNumParameters();
    
                if (index < this->p_17->getNumParameters())
                    this->p_17->getParameterInfo(index, info);
    
                index -= this->p_17->getNumParameters();
    
                if (index < this->p_18->getNumParameters())
                    this->p_18->getParameterInfo(index, info);
    
                index -= this->p_18->getNumParameters();
    
                if (index < this->p_19->getNumParameters())
                    this->p_19->getParameterInfo(index, info);
    
                index -= this->p_19->getNumParameters();
    
                if (index < this->p_20->getNumParameters())
                    this->p_20->getParameterInfo(index, info);
    
                break;
                }
            }
        }
    }
    
    void sendParameter(ParameterIndex index, bool ignoreValue) {
        this->getPatcher()->sendParameter(index + this->parameterOffset, ignoreValue);
    }
    
    ParameterIndex getParameterOffset(BaseInterface* subpatcher) const {
        if (subpatcher == this->p_06)
            return 10;
    
        if (subpatcher == this->p_07)
            return 10 + this->p_06->getNumParameters();
    
        if (subpatcher == this->p_08)
            return 10 + this->p_06->getNumParameters() + this->p_07->getNumParameters();
    
        if (subpatcher == this->p_09)
            return 10 + this->p_06->getNumParameters() + this->p_07->getNumParameters() + this->p_08->getNumParameters();
    
        if (subpatcher == this->p_10)
            return 10 + this->p_06->getNumParameters() + this->p_07->getNumParameters() + this->p_08->getNumParameters() + this->p_09->getNumParameters();
    
        if (subpatcher == this->p_11)
            return 10 + this->p_06->getNumParameters() + this->p_07->getNumParameters() + this->p_08->getNumParameters() + this->p_09->getNumParameters() + this->p_10->getNumParameters();
    
        if (subpatcher == this->p_12)
            return 10 + this->p_06->getNumParameters() + this->p_07->getNumParameters() + this->p_08->getNumParameters() + this->p_09->getNumParameters() + this->p_10->getNumParameters() + this->p_11->getNumParameters();
    
        if (subpatcher == this->p_13)
            return 10 + this->p_06->getNumParameters() + this->p_07->getNumParameters() + this->p_08->getNumParameters() + this->p_09->getNumParameters() + this->p_10->getNumParameters() + this->p_11->getNumParameters() + this->p_12->getNumParameters();
    
        if (subpatcher == this->p_14)
            return 10 + this->p_06->getNumParameters() + this->p_07->getNumParameters() + this->p_08->getNumParameters() + this->p_09->getNumParameters() + this->p_10->getNumParameters() + this->p_11->getNumParameters() + this->p_12->getNumParameters() + this->p_13->getNumParameters();
    
        if (subpatcher == this->p_15)
            return 10 + this->p_06->getNumParameters() + this->p_07->getNumParameters() + this->p_08->getNumParameters() + this->p_09->getNumParameters() + this->p_10->getNumParameters() + this->p_11->getNumParameters() + this->p_12->getNumParameters() + this->p_13->getNumParameters() + this->p_14->getNumParameters();
    
        if (subpatcher == this->p_16)
            return 10 + this->p_06->getNumParameters() + this->p_07->getNumParameters() + this->p_08->getNumParameters() + this->p_09->getNumParameters() + this->p_10->getNumParameters() + this->p_11->getNumParameters() + this->p_12->getNumParameters() + this->p_13->getNumParameters() + this->p_14->getNumParameters() + this->p_15->getNumParameters();
    
        if (subpatcher == this->p_17)
            return 10 + this->p_06->getNumParameters() + this->p_07->getNumParameters() + this->p_08->getNumParameters() + this->p_09->getNumParameters() + this->p_10->getNumParameters() + this->p_11->getNumParameters() + this->p_12->getNumParameters() + this->p_13->getNumParameters() + this->p_14->getNumParameters() + this->p_15->getNumParameters() + this->p_16->getNumParameters();
    
        if (subpatcher == this->p_18)
            return 10 + this->p_06->getNumParameters() + this->p_07->getNumParameters() + this->p_08->getNumParameters() + this->p_09->getNumParameters() + this->p_10->getNumParameters() + this->p_11->getNumParameters() + this->p_12->getNumParameters() + this->p_13->getNumParameters() + this->p_14->getNumParameters() + this->p_15->getNumParameters() + this->p_16->getNumParameters() + this->p_17->getNumParameters();
    
        if (subpatcher == this->p_19)
            return 10 + this->p_06->getNumParameters() + this->p_07->getNumParameters() + this->p_08->getNumParameters() + this->p_09->getNumParameters() + this->p_10->getNumParameters() + this->p_11->getNumParameters() + this->p_12->getNumParameters() + this->p_13->getNumParameters() + this->p_14->getNumParameters() + this->p_15->getNumParameters() + this->p_16->getNumParameters() + this->p_17->getNumParameters() + this->p_18->getNumParameters();
    
        if (subpatcher == this->p_20)
            return 10 + this->p_06->getNumParameters() + this->p_07->getNumParameters() + this->p_08->getNumParameters() + this->p_09->getNumParameters() + this->p_10->getNumParameters() + this->p_11->getNumParameters() + this->p_12->getNumParameters() + this->p_13->getNumParameters() + this->p_14->getNumParameters() + this->p_15->getNumParameters() + this->p_16->getNumParameters() + this->p_17->getNumParameters() + this->p_18->getNumParameters() + this->p_19->getNumParameters();
    
        return 0;
    }
    
    void setParameterOffset(ParameterIndex offset) {
        this->parameterOffset = offset;
    }
    
    ParameterValue applyStepsToNormalizedParameterValue(ParameterValue normalizedValue, int steps) const {
        if (steps == 1) {
            if (normalizedValue > 0) {
                normalizedValue = 1.;
            }
        } else {
            ParameterValue oneStep = (number)1. / (steps - 1);
            ParameterValue numberOfSteps = rnbo_fround(normalizedValue / oneStep * 1 / (number)1) * (number)1;
            normalizedValue = numberOfSteps * oneStep;
        }
    
        return normalizedValue;
    }
    
    ParameterValue convertToNormalizedParameterValue(ParameterIndex index, ParameterValue value) const {
        switch (index) {
        case 1:
        case 5:
        case 8:
            {
            {
                value = (value < 0 ? 0 : (value > 3 ? 3 : value));
                ParameterValue normalizedValue = (value - 0) / (3 - 0);
    
                {
                    normalizedValue = this->applyStepsToNormalizedParameterValue(normalizedValue, 4);
                }
    
                return normalizedValue;
            }
            }
        case 0:
        case 2:
        case 3:
        case 4:
        case 6:
        case 7:
        case 9:
            {
            {
                value = (value < 0 ? 0 : (value > 100 ? 100 : value));
                ParameterValue normalizedValue = (value - 0) / (100 - 0);
    
                {
                    normalizedValue = this->applyStepsToNormalizedParameterValue(normalizedValue, 101);
                }
    
                return normalizedValue;
            }
            }
        default:
            {
            index -= 10;
    
            if (index < this->p_06->getNumParameters())
                return this->p_06->convertToNormalizedParameterValue(index, value);
    
            index -= this->p_06->getNumParameters();
    
            if (index < this->p_07->getNumParameters())
                return this->p_07->convertToNormalizedParameterValue(index, value);
    
            index -= this->p_07->getNumParameters();
    
            if (index < this->p_08->getNumParameters())
                return this->p_08->convertToNormalizedParameterValue(index, value);
    
            index -= this->p_08->getNumParameters();
    
            if (index < this->p_09->getNumParameters())
                return this->p_09->convertToNormalizedParameterValue(index, value);
    
            index -= this->p_09->getNumParameters();
    
            if (index < this->p_10->getNumParameters())
                return this->p_10->convertToNormalizedParameterValue(index, value);
    
            index -= this->p_10->getNumParameters();
    
            if (index < this->p_11->getNumParameters())
                return this->p_11->convertToNormalizedParameterValue(index, value);
    
            index -= this->p_11->getNumParameters();
    
            if (index < this->p_12->getNumParameters())
                return this->p_12->convertToNormalizedParameterValue(index, value);
    
            index -= this->p_12->getNumParameters();
    
            if (index < this->p_13->getNumParameters())
                return this->p_13->convertToNormalizedParameterValue(index, value);
    
            index -= this->p_13->getNumParameters();
    
            if (index < this->p_14->getNumParameters())
                return this->p_14->convertToNormalizedParameterValue(index, value);
    
            index -= this->p_14->getNumParameters();
    
            if (index < this->p_15->getNumParameters())
                return this->p_15->convertToNormalizedParameterValue(index, value);
    
            index -= this->p_15->getNumParameters();
    
            if (index < this->p_16->getNumParameters())
                return this->p_16->convertToNormalizedParameterValue(index, value);
    
            index -= this->p_16->getNumParameters();
    
            if (index < this->p_17->getNumParameters())
                return this->p_17->convertToNormalizedParameterValue(index, value);
    
            index -= this->p_17->getNumParameters();
    
            if (index < this->p_18->getNumParameters())
                return this->p_18->convertToNormalizedParameterValue(index, value);
    
            index -= this->p_18->getNumParameters();
    
            if (index < this->p_19->getNumParameters())
                return this->p_19->convertToNormalizedParameterValue(index, value);
    
            index -= this->p_19->getNumParameters();
    
            if (index < this->p_20->getNumParameters())
                return this->p_20->convertToNormalizedParameterValue(index, value);
    
            return value;
            }
        }
    }
    
    ParameterValue convertFromNormalizedParameterValue(ParameterIndex index, ParameterValue value) const {
        value = (value < 0 ? 0 : (value > 1 ? 1 : value));
    
        switch (index) {
        case 1:
        case 5:
        case 8:
            {
            {
                {
                    value = this->applyStepsToNormalizedParameterValue(value, 4);
                }
    
                {
                    return 0 + value * (3 - 0);
                }
            }
            }
        case 0:
        case 2:
        case 3:
        case 4:
        case 6:
        case 7:
        case 9:
            {
            {
                {
                    value = this->applyStepsToNormalizedParameterValue(value, 101);
                }
    
                {
                    return 0 + value * (100 - 0);
                }
            }
            }
        default:
            {
            index -= 10;
    
            if (index < this->p_06->getNumParameters())
                return this->p_06->convertFromNormalizedParameterValue(index, value);
    
            index -= this->p_06->getNumParameters();
    
            if (index < this->p_07->getNumParameters())
                return this->p_07->convertFromNormalizedParameterValue(index, value);
    
            index -= this->p_07->getNumParameters();
    
            if (index < this->p_08->getNumParameters())
                return this->p_08->convertFromNormalizedParameterValue(index, value);
    
            index -= this->p_08->getNumParameters();
    
            if (index < this->p_09->getNumParameters())
                return this->p_09->convertFromNormalizedParameterValue(index, value);
    
            index -= this->p_09->getNumParameters();
    
            if (index < this->p_10->getNumParameters())
                return this->p_10->convertFromNormalizedParameterValue(index, value);
    
            index -= this->p_10->getNumParameters();
    
            if (index < this->p_11->getNumParameters())
                return this->p_11->convertFromNormalizedParameterValue(index, value);
    
            index -= this->p_11->getNumParameters();
    
            if (index < this->p_12->getNumParameters())
                return this->p_12->convertFromNormalizedParameterValue(index, value);
    
            index -= this->p_12->getNumParameters();
    
            if (index < this->p_13->getNumParameters())
                return this->p_13->convertFromNormalizedParameterValue(index, value);
    
            index -= this->p_13->getNumParameters();
    
            if (index < this->p_14->getNumParameters())
                return this->p_14->convertFromNormalizedParameterValue(index, value);
    
            index -= this->p_14->getNumParameters();
    
            if (index < this->p_15->getNumParameters())
                return this->p_15->convertFromNormalizedParameterValue(index, value);
    
            index -= this->p_15->getNumParameters();
    
            if (index < this->p_16->getNumParameters())
                return this->p_16->convertFromNormalizedParameterValue(index, value);
    
            index -= this->p_16->getNumParameters();
    
            if (index < this->p_17->getNumParameters())
                return this->p_17->convertFromNormalizedParameterValue(index, value);
    
            index -= this->p_17->getNumParameters();
    
            if (index < this->p_18->getNumParameters())
                return this->p_18->convertFromNormalizedParameterValue(index, value);
    
            index -= this->p_18->getNumParameters();
    
            if (index < this->p_19->getNumParameters())
                return this->p_19->convertFromNormalizedParameterValue(index, value);
    
            index -= this->p_19->getNumParameters();
    
            if (index < this->p_20->getNumParameters())
                return this->p_20->convertFromNormalizedParameterValue(index, value);
    
            return value;
            }
        }
    }
    
    ParameterValue constrainParameterValue(ParameterIndex index, ParameterValue value) const {
        switch (index) {
        case 0:
            {
            return this->param_01_value_constrain(value);
            }
        case 1:
            {
            return this->param_02_value_constrain(value);
            }
        case 2:
            {
            return this->param_03_value_constrain(value);
            }
        case 3:
            {
            return this->param_04_value_constrain(value);
            }
        case 4:
            {
            return this->param_05_value_constrain(value);
            }
        case 5:
            {
            return this->param_06_value_constrain(value);
            }
        case 6:
            {
            return this->param_07_value_constrain(value);
            }
        case 7:
            {
            return this->param_08_value_constrain(value);
            }
        case 8:
            {
            return this->param_09_value_constrain(value);
            }
        case 9:
            {
            return this->param_10_value_constrain(value);
            }
        default:
            {
            index -= 10;
    
            if (index < this->p_06->getNumParameters())
                return this->p_06->constrainParameterValue(index, value);
    
            index -= this->p_06->getNumParameters();
    
            if (index < this->p_07->getNumParameters())
                return this->p_07->constrainParameterValue(index, value);
    
            index -= this->p_07->getNumParameters();
    
            if (index < this->p_08->getNumParameters())
                return this->p_08->constrainParameterValue(index, value);
    
            index -= this->p_08->getNumParameters();
    
            if (index < this->p_09->getNumParameters())
                return this->p_09->constrainParameterValue(index, value);
    
            index -= this->p_09->getNumParameters();
    
            if (index < this->p_10->getNumParameters())
                return this->p_10->constrainParameterValue(index, value);
    
            index -= this->p_10->getNumParameters();
    
            if (index < this->p_11->getNumParameters())
                return this->p_11->constrainParameterValue(index, value);
    
            index -= this->p_11->getNumParameters();
    
            if (index < this->p_12->getNumParameters())
                return this->p_12->constrainParameterValue(index, value);
    
            index -= this->p_12->getNumParameters();
    
            if (index < this->p_13->getNumParameters())
                return this->p_13->constrainParameterValue(index, value);
    
            index -= this->p_13->getNumParameters();
    
            if (index < this->p_14->getNumParameters())
                return this->p_14->constrainParameterValue(index, value);
    
            index -= this->p_14->getNumParameters();
    
            if (index < this->p_15->getNumParameters())
                return this->p_15->constrainParameterValue(index, value);
    
            index -= this->p_15->getNumParameters();
    
            if (index < this->p_16->getNumParameters())
                return this->p_16->constrainParameterValue(index, value);
    
            index -= this->p_16->getNumParameters();
    
            if (index < this->p_17->getNumParameters())
                return this->p_17->constrainParameterValue(index, value);
    
            index -= this->p_17->getNumParameters();
    
            if (index < this->p_18->getNumParameters())
                return this->p_18->constrainParameterValue(index, value);
    
            index -= this->p_18->getNumParameters();
    
            if (index < this->p_19->getNumParameters())
                return this->p_19->constrainParameterValue(index, value);
    
            index -= this->p_19->getNumParameters();
    
            if (index < this->p_20->getNumParameters())
                return this->p_20->constrainParameterValue(index, value);
    
            return value;
            }
        }
    }
    
    void scheduleParamInit(ParameterIndex index, Index order) {
        this->getPatcher()->scheduleParamInit(index + this->parameterOffset, order);
    }
    
    void processClockEvent(MillisecondTime time, ClockId index, bool hasValue, ParameterValue value) {
        RNBO_UNUSED(value);
        RNBO_UNUSED(hasValue);
        this->updateTime(time);
    
        switch (index) {
        case 892732297:
            {
            this->loadmess_08_startupbang_bang();
            break;
            }
        case -1697752436:
            {
            this->loadmess_09_startupbang_bang();
            break;
            }
        case 1733719949:
            {
            this->loadmess_10_startupbang_bang();
            break;
            }
        case 29237386:
            {
            this->loadmess_11_startupbang_bang();
            break;
            }
        case -834257525:
            {
            this->loadmess_12_startupbang_bang();
            break;
            }
        case -856764784:
            {
            this->loadmess_13_startupbang_bang();
            break;
            }
        case 6730127:
            {
            this->loadmess_14_startupbang_bang();
            break;
            }
        case 870225038:
            {
            this->loadmess_15_startupbang_bang();
            break;
            }
        case -1720259695:
            {
            this->loadmess_16_startupbang_bang();
            break;
            }
        case -281953904:
            {
            this->linetilde_10_target_bang();
            break;
            }
        case -1841075377:
            {
            this->linetilde_11_target_bang();
            break;
            }
        }
    }
    
    void processOutletAtCurrentTime(EngineLink* , OutletIndex , ParameterValue ) {}
    
    void processOutletEvent(
        EngineLink* sender,
        OutletIndex index,
        ParameterValue value,
        MillisecondTime time
    ) {
        this->updateTime(time);
        this->processOutletAtCurrentTime(sender, index, value);
    }
    
    void processNumMessage(MessageTag tag, MessageTag objectId, MillisecondTime time, number payload) {
        RNBO_UNUSED(objectId);
        this->updateTime(time);
        this->p_06->processNumMessage(tag, objectId, time, payload);
        this->p_07->processNumMessage(tag, objectId, time, payload);
        this->p_08->processNumMessage(tag, objectId, time, payload);
        this->p_09->processNumMessage(tag, objectId, time, payload);
        this->p_10->processNumMessage(tag, objectId, time, payload);
        this->p_11->processNumMessage(tag, objectId, time, payload);
        this->p_12->processNumMessage(tag, objectId, time, payload);
        this->p_13->processNumMessage(tag, objectId, time, payload);
        this->p_14->processNumMessage(tag, objectId, time, payload);
        this->p_15->processNumMessage(tag, objectId, time, payload);
        this->p_16->processNumMessage(tag, objectId, time, payload);
        this->p_17->processNumMessage(tag, objectId, time, payload);
        this->p_18->processNumMessage(tag, objectId, time, payload);
        this->p_19->processNumMessage(tag, objectId, time, payload);
        this->p_20->processNumMessage(tag, objectId, time, payload);
    }
    
    void processListMessage(
        MessageTag tag,
        MessageTag objectId,
        MillisecondTime time,
        const list& payload
    ) {
        RNBO_UNUSED(objectId);
        this->updateTime(time);
        this->p_06->processListMessage(tag, objectId, time, payload);
        this->p_07->processListMessage(tag, objectId, time, payload);
        this->p_08->processListMessage(tag, objectId, time, payload);
        this->p_09->processListMessage(tag, objectId, time, payload);
        this->p_10->processListMessage(tag, objectId, time, payload);
        this->p_11->processListMessage(tag, objectId, time, payload);
        this->p_12->processListMessage(tag, objectId, time, payload);
        this->p_13->processListMessage(tag, objectId, time, payload);
        this->p_14->processListMessage(tag, objectId, time, payload);
        this->p_15->processListMessage(tag, objectId, time, payload);
        this->p_16->processListMessage(tag, objectId, time, payload);
        this->p_17->processListMessage(tag, objectId, time, payload);
        this->p_18->processListMessage(tag, objectId, time, payload);
        this->p_19->processListMessage(tag, objectId, time, payload);
        this->p_20->processListMessage(tag, objectId, time, payload);
    }
    
    void processBangMessage(MessageTag tag, MessageTag objectId, MillisecondTime time) {
        this->updateTime(time);
    
        switch (tag) {
        case TAG("startupbang"):
            {
            if (TAG("drifter/loadmess_obj-90") == objectId)
                this->loadmess_08_startupbang_bang();
    
            if (TAG("drifter/loadmess_obj-73") == objectId)
                this->loadmess_09_startupbang_bang();
    
            if (TAG("drifter/loadmess_obj-72") == objectId)
                this->loadmess_10_startupbang_bang();
    
            if (TAG("drifter/loadmess_obj-76") == objectId)
                this->loadmess_11_startupbang_bang();
    
            if (TAG("drifter/loadmess_obj-77") == objectId)
                this->loadmess_12_startupbang_bang();
    
            if (TAG("drifter/loadmess_obj-63") == objectId)
                this->loadmess_13_startupbang_bang();
    
            if (TAG("drifter/loadmess_obj-64") == objectId)
                this->loadmess_14_startupbang_bang();
    
            if (TAG("drifter/loadmess_obj-65") == objectId)
                this->loadmess_15_startupbang_bang();
    
            if (TAG("drifter/loadmess_obj-196") == objectId)
                this->loadmess_16_startupbang_bang();
    
            break;
            }
        }
    
        this->p_06->processBangMessage(tag, objectId, time);
        this->p_07->processBangMessage(tag, objectId, time);
        this->p_08->processBangMessage(tag, objectId, time);
        this->p_09->processBangMessage(tag, objectId, time);
        this->p_10->processBangMessage(tag, objectId, time);
        this->p_11->processBangMessage(tag, objectId, time);
        this->p_12->processBangMessage(tag, objectId, time);
        this->p_13->processBangMessage(tag, objectId, time);
        this->p_14->processBangMessage(tag, objectId, time);
        this->p_15->processBangMessage(tag, objectId, time);
        this->p_16->processBangMessage(tag, objectId, time);
        this->p_17->processBangMessage(tag, objectId, time);
        this->p_18->processBangMessage(tag, objectId, time);
        this->p_19->processBangMessage(tag, objectId, time);
        this->p_20->processBangMessage(tag, objectId, time);
    }
    
    MessageTagInfo resolveTag(MessageTag tag) const {
        switch (tag) {
        case TAG("startupbang"):
            {
            return "startupbang";
            }
        case TAG("drifter/loadmess_obj-90"):
            {
            return "drifter/loadmess_obj-90";
            }
        case TAG("drifter/loadmess_obj-73"):
            {
            return "drifter/loadmess_obj-73";
            }
        case TAG("drifter/loadmess_obj-72"):
            {
            return "drifter/loadmess_obj-72";
            }
        case TAG("drifter/loadmess_obj-76"):
            {
            return "drifter/loadmess_obj-76";
            }
        case TAG("drifter/loadmess_obj-77"):
            {
            return "drifter/loadmess_obj-77";
            }
        case TAG("drifter/loadmess_obj-63"):
            {
            return "drifter/loadmess_obj-63";
            }
        case TAG("drifter/loadmess_obj-64"):
            {
            return "drifter/loadmess_obj-64";
            }
        case TAG("drifter/loadmess_obj-65"):
            {
            return "drifter/loadmess_obj-65";
            }
        case TAG("drifter/loadmess_obj-196"):
            {
            return "drifter/loadmess_obj-196";
            }
        }
    
        auto subpatchResult_0 = this->p_06->resolveTag(tag);
    
        if (subpatchResult_0)
            return subpatchResult_0;
    
        auto subpatchResult_1 = this->p_07->resolveTag(tag);
    
        if (subpatchResult_1)
            return subpatchResult_1;
    
        auto subpatchResult_2 = this->p_08->resolveTag(tag);
    
        if (subpatchResult_2)
            return subpatchResult_2;
    
        auto subpatchResult_3 = this->p_09->resolveTag(tag);
    
        if (subpatchResult_3)
            return subpatchResult_3;
    
        auto subpatchResult_4 = this->p_10->resolveTag(tag);
    
        if (subpatchResult_4)
            return subpatchResult_4;
    
        auto subpatchResult_5 = this->p_11->resolveTag(tag);
    
        if (subpatchResult_5)
            return subpatchResult_5;
    
        auto subpatchResult_6 = this->p_12->resolveTag(tag);
    
        if (subpatchResult_6)
            return subpatchResult_6;
    
        auto subpatchResult_7 = this->p_13->resolveTag(tag);
    
        if (subpatchResult_7)
            return subpatchResult_7;
    
        auto subpatchResult_8 = this->p_14->resolveTag(tag);
    
        if (subpatchResult_8)
            return subpatchResult_8;
    
        auto subpatchResult_9 = this->p_15->resolveTag(tag);
    
        if (subpatchResult_9)
            return subpatchResult_9;
    
        auto subpatchResult_10 = this->p_16->resolveTag(tag);
    
        if (subpatchResult_10)
            return subpatchResult_10;
    
        auto subpatchResult_11 = this->p_17->resolveTag(tag);
    
        if (subpatchResult_11)
            return subpatchResult_11;
    
        auto subpatchResult_12 = this->p_18->resolveTag(tag);
    
        if (subpatchResult_12)
            return subpatchResult_12;
    
        auto subpatchResult_13 = this->p_19->resolveTag(tag);
    
        if (subpatchResult_13)
            return subpatchResult_13;
    
        auto subpatchResult_14 = this->p_20->resolveTag(tag);
    
        if (subpatchResult_14)
            return subpatchResult_14;
    
        return nullptr;
    }
    
    DataRef* getDataRef(DataRefIndex index)  {
        switch (index) {
        default:
            {
            return nullptr;
            }
        }
    }
    
    DataRefIndex getNumDataRefs() const {
        return 0;
    }
    
    void fillDataRef(DataRefIndex , DataRef& ) {}
    
    void processDataViewUpdate(DataRefIndex index, MillisecondTime time) {
        this->p_06->processDataViewUpdate(index, time);
        this->p_07->processDataViewUpdate(index, time);
        this->p_08->processDataViewUpdate(index, time);
        this->p_09->processDataViewUpdate(index, time);
        this->p_10->processDataViewUpdate(index, time);
        this->p_11->processDataViewUpdate(index, time);
        this->p_12->processDataViewUpdate(index, time);
        this->p_13->processDataViewUpdate(index, time);
        this->p_14->processDataViewUpdate(index, time);
        this->p_15->processDataViewUpdate(index, time);
        this->p_16->processDataViewUpdate(index, time);
        this->p_17->processDataViewUpdate(index, time);
        this->p_18->processDataViewUpdate(index, time);
        this->p_19->processDataViewUpdate(index, time);
        this->p_20->processDataViewUpdate(index, time);
    }
    
    void initialize() {
        this->assign_defaults();
        this->setState();
    }
    
    protected:
    
    void param_01_value_set(number v) {
        v = this->param_01_value_constrain(v);
        this->param_01_value = v;
        this->sendParameter(0, false);
    
        if (this->param_01_value != this->param_01_lastValue) {
            this->getEngine()->presetTouched();
            this->param_01_lastValue = this->param_01_value;
        }
    
        this->expr_02_in1_set(v);
    }
    
    void param_02_value_set(number v) {
        v = this->param_02_value_constrain(v);
        this->param_02_value = v;
        this->sendParameter(1, false);
    
        if (this->param_02_value != this->param_02_lastValue) {
            this->getEngine()->presetTouched();
            this->param_02_lastValue = this->param_02_value;
        }
    
        this->p_18_in1_number_set(v);
        this->p_13_in1_number_set(v);
    }
    
    void param_03_value_set(number v) {
        v = this->param_03_value_constrain(v);
        this->param_03_value = v;
        this->sendParameter(2, false);
    
        if (this->param_03_value != this->param_03_lastValue) {
            this->getEngine()->presetTouched();
            this->param_03_lastValue = this->param_03_value;
        }
    
        this->expr_04_in1_set(v);
    }
    
    void param_04_value_set(number v) {
        v = this->param_04_value_constrain(v);
        this->param_04_value = v;
        this->sendParameter(3, false);
    
        {
            this->param_04_normalized_set(this->tonormalized(3, this->param_04_value));
        }
    
        if (this->param_04_value != this->param_04_lastValue) {
            this->getEngine()->presetTouched();
            this->param_04_lastValue = this->param_04_value;
        }
    }
    
    void param_05_value_set(number v) {
        v = this->param_05_value_constrain(v);
        this->param_05_value = v;
        this->sendParameter(4, false);
    
        {
            this->param_05_normalized_set(this->tonormalized(4, this->param_05_value));
        }
    
        if (this->param_05_value != this->param_05_lastValue) {
            this->getEngine()->presetTouched();
            this->param_05_lastValue = this->param_05_value;
        }
    }
    
    void param_06_value_set(number v) {
        v = this->param_06_value_constrain(v);
        this->param_06_value = v;
        this->sendParameter(5, false);
    
        if (this->param_06_value != this->param_06_lastValue) {
            this->getEngine()->presetTouched();
            this->param_06_lastValue = this->param_06_value;
        }
    
        this->p_17_in1_number_set(v);
    }
    
    void param_07_value_set(number v) {
        v = this->param_07_value_constrain(v);
        this->param_07_value = v;
        this->sendParameter(6, false);
    
        {
            this->param_07_normalized_set(this->tonormalized(6, this->param_07_value));
        }
    
        if (this->param_07_value != this->param_07_lastValue) {
            this->getEngine()->presetTouched();
            this->param_07_lastValue = this->param_07_value;
        }
    }
    
    void param_08_value_set(number v) {
        v = this->param_08_value_constrain(v);
        this->param_08_value = v;
        this->sendParameter(7, false);
    
        {
            this->param_08_normalized_set(this->tonormalized(7, this->param_08_value));
        }
    
        if (this->param_08_value != this->param_08_lastValue) {
            this->getEngine()->presetTouched();
            this->param_08_lastValue = this->param_08_value;
        }
    }
    
    void param_09_value_set(number v) {
        v = this->param_09_value_constrain(v);
        this->param_09_value = v;
        this->sendParameter(8, false);
    
        if (this->param_09_value != this->param_09_lastValue) {
            this->getEngine()->presetTouched();
            this->param_09_lastValue = this->param_09_value;
        }
    
        this->p_20_in1_number_set(v);
        this->p_15_in1_number_set(v);
    }
    
    void param_10_value_set(number v) {
        v = this->param_10_value_constrain(v);
        this->param_10_value = v;
        this->sendParameter(9, false);
    
        {
            this->param_10_normalized_set(this->tonormalized(9, this->param_10_value));
        }
    
        if (this->param_10_value != this->param_10_lastValue) {
            this->getEngine()->presetTouched();
            this->param_10_lastValue = this->param_10_value;
        }
    }
    
    void loadmess_08_startupbang_bang() {
        this->loadmess_08_message_bang();
    }
    
    void loadmess_09_startupbang_bang() {
        this->loadmess_09_message_bang();
    }
    
    void loadmess_10_startupbang_bang() {
        this->loadmess_10_message_bang();
    }
    
    void loadmess_11_startupbang_bang() {
        this->loadmess_11_message_bang();
    }
    
    void loadmess_12_startupbang_bang() {
        this->loadmess_12_message_bang();
    }
    
    void loadmess_13_startupbang_bang() {
        this->loadmess_13_message_bang();
    }
    
    void loadmess_14_startupbang_bang() {
        this->loadmess_14_message_bang();
    }
    
    void loadmess_15_startupbang_bang() {
        this->loadmess_15_message_bang();
    }
    
    void loadmess_16_startupbang_bang() {
        this->loadmess_16_message_bang();
    }
    
    void linetilde_10_target_bang() {}
    
    void linetilde_11_target_bang() {}
    
    number msToSamps(MillisecondTime ms, number sampleRate) {
        return ms * sampleRate * 0.001;
    }
    
    MillisecondTime sampsToMs(SampleIndex samps) {
        return samps * (this->invsr * 1000);
    }
    
    Index getMaxBlockSize() const {
        return this->maxvs;
    }
    
    number getSampleRate() const {
        return this->sr;
    }
    
    bool hasFixedVectorSize() const {
        return false;
    }
    
    Index getNumInputChannels() const {
        return 2;
    }
    
    Index getNumOutputChannels() const {
        return 4;
    }
    
    void initializeObjects() {
        this->ip_06_init();
        this->ip_07_init();
        this->ip_08_init();
        this->noise_tilde_11_init();
        this->ip_09_init();
        this->noise_tilde_12_init();
        this->p_06->initializeObjects();
        this->p_07->initializeObjects();
        this->p_08->initializeObjects();
        this->p_09->initializeObjects();
        this->p_10->initializeObjects();
        this->p_11->initializeObjects();
        this->p_12->initializeObjects();
        this->p_13->initializeObjects();
        this->p_14->initializeObjects();
        this->p_15->initializeObjects();
        this->p_16->initializeObjects();
        this->p_17->initializeObjects();
        this->p_18->initializeObjects();
        this->p_19->initializeObjects();
        this->p_20->initializeObjects();
    }
    
    void sendOutlet(OutletIndex index, ParameterValue value) {
        this->getEngine()->sendOutlet(this, index, value);
    }
    
    void startup() {
        this->updateTime(this->getEngine()->getCurrentTime());
        this->p_06->startup();
        this->p_07->startup();
        this->p_08->startup();
        this->p_09->startup();
        this->p_10->startup();
        this->p_11->startup();
        this->p_12->startup();
        this->p_13->startup();
        this->p_14->startup();
        this->p_15->startup();
        this->p_16->startup();
        this->p_17->startup();
        this->p_18->startup();
        this->p_19->startup();
        this->p_20->startup();
        this->getEngine()->scheduleClockEvent(this, 892732297, 0 + this->_currentTime);;
        this->getEngine()->scheduleClockEvent(this, -1697752436, 0 + this->_currentTime);;
        this->getEngine()->scheduleClockEvent(this, 1733719949, 0 + this->_currentTime);;
        this->getEngine()->scheduleClockEvent(this, 29237386, 0 + this->_currentTime);;
        this->getEngine()->scheduleClockEvent(this, -834257525, 0 + this->_currentTime);;
        this->getEngine()->scheduleClockEvent(this, -856764784, 0 + this->_currentTime);;
        this->getEngine()->scheduleClockEvent(this, 6730127, 0 + this->_currentTime);;
        this->getEngine()->scheduleClockEvent(this, 870225038, 0 + this->_currentTime);;
        this->getEngine()->scheduleClockEvent(this, -1720259695, 0 + this->_currentTime);;
    
        {
            this->scheduleParamInit(0, 8);
        }
    
        {
            this->scheduleParamInit(1, 2);
        }
    
        {
            this->scheduleParamInit(2, 9);
        }
    
        {
            this->scheduleParamInit(3, 1);
        }
    
        {
            this->scheduleParamInit(4, 0);
        }
    
        {
            this->scheduleParamInit(5, 7);
        }
    
        {
            this->scheduleParamInit(6, 6);
        }
    
        {
            this->scheduleParamInit(7, 4);
        }
    
        {
            this->scheduleParamInit(8, 5);
        }
    
        {
            this->scheduleParamInit(9, 3);
        }
    }
    
    void allocateDataRefs() {
        this->p_06->allocateDataRefs();
        this->p_07->allocateDataRefs();
        this->p_08->allocateDataRefs();
        this->p_09->allocateDataRefs();
        this->p_10->allocateDataRefs();
        this->p_11->allocateDataRefs();
        this->p_12->allocateDataRefs();
        this->p_13->allocateDataRefs();
        this->p_14->allocateDataRefs();
        this->p_15->allocateDataRefs();
        this->p_16->allocateDataRefs();
        this->p_17->allocateDataRefs();
        this->p_18->allocateDataRefs();
        this->p_19->allocateDataRefs();
        this->p_20->allocateDataRefs();
    }
    
    number param_01_value_constrain(number v) const {
        v = (v > 100 ? 100 : (v < 0 ? 0 : v));
    
        {
            number oneStep = (number)100 / (number)100;
            number oneStepInv = (oneStep != 0 ? (number)1 / oneStep : 0);
            number numberOfSteps = rnbo_fround(v * oneStepInv * 1 / (number)1) * 1;
            v = numberOfSteps * oneStep;
        }
    
        return v;
    }
    
    void linetilde_10_time_set(number v) {
        this->linetilde_10_time = v;
    }
    
    void linetilde_10_segments_set(const list& v) {
        this->linetilde_10_segments = jsCreateListCopy(v);
    
        if ((bool)(v->length)) {
            if (v->length == 1 && this->linetilde_10_time == 0) {
                this->linetilde_10_activeRamps->length = 0;
                this->linetilde_10_currentValue = v[0];
            } else {
                auto currentTime = this->currentsampletime();
                number lastRampValue = this->linetilde_10_currentValue;
                number rampEnd = currentTime - this->sampleOffsetIntoNextAudioBuffer;
    
                for (Index i = 0; i < this->linetilde_10_activeRamps->length; i += 3) {
                    rampEnd = this->linetilde_10_activeRamps[(Index)(i + 2)];
    
                    if (rampEnd > currentTime) {
                        this->linetilde_10_activeRamps[(Index)(i + 2)] = currentTime;
                        number diff = rampEnd - currentTime;
                        number valueDiff = diff * this->linetilde_10_activeRamps[(Index)(i + 1)];
                        lastRampValue = this->linetilde_10_activeRamps[(Index)i] - valueDiff;
                        this->linetilde_10_activeRamps[(Index)i] = lastRampValue;
                        this->linetilde_10_activeRamps->length = i + 3;
                        rampEnd = currentTime;
                    } else {
                        lastRampValue = this->linetilde_10_activeRamps[(Index)i];
                    }
                }
    
                if (rampEnd < currentTime) {
                    this->linetilde_10_activeRamps->push(lastRampValue);
                    this->linetilde_10_activeRamps->push(0);
                    this->linetilde_10_activeRamps->push(currentTime);
                }
    
                number lastRampEnd = currentTime;
    
                for (Index i = 0; i < v->length; i += 2) {
                    number destinationValue = v[(Index)i];
                    number inc = 0;
                    number rampTimeInSamples;
    
                    if (v->length > i + 1) {
                        rampTimeInSamples = this->mstosamps(v[(Index)(i + 1)]);
    
                        if ((bool)(this->linetilde_10_keepramp)) {
                            this->linetilde_10_time_set(v[(Index)(i + 1)]);
                        }
                    } else {
                        rampTimeInSamples = this->mstosamps(this->linetilde_10_time);
                    }
    
                    if (rampTimeInSamples <= 0) {
                        rampTimeInSamples = 1;
                    }
    
                    inc = (destinationValue - lastRampValue) / rampTimeInSamples;
                    lastRampEnd += rampTimeInSamples;
                    this->linetilde_10_activeRamps->push(destinationValue);
                    this->linetilde_10_activeRamps->push(inc);
                    this->linetilde_10_activeRamps->push(lastRampEnd);
                    lastRampValue = destinationValue;
                }
            }
        }
    }
    
    void scale_10_out_set(const list& v) {
        this->scale_10_out = jsCreateListCopy(v);
        this->linetilde_10_segments_set(v);
    }
    
    void scale_10_input_set(const list& v) {
        this->scale_10_input = jsCreateListCopy(v);
        list tmp = {};
    
        for (Index i = 0; i < v->length; i++) {
            tmp->push(this->scale(
                v[(Index)i],
                this->scale_10_inlow,
                this->scale_10_inhigh,
                this->scale_10_outlow,
                this->scale_10_outhigh,
                this->scale_10_power
            ));
        }
    
        this->scale_10_out_set(tmp);
    }
    
    void p_06_out1_number_set(number v) {
        {
            list converted = {v};
            this->scale_10_input_set(converted);
        }
    }
    
    void p_06_in1_number_set(number v) {
        this->p_06->updateTime(this->_currentTime);
        this->p_06->eventinlet_01_out1_number_set(v);
    }
    
    void expr_02_out1_set(number v) {
        this->expr_02_out1 = v;
        this->p_06_in1_number_set(this->expr_02_out1);
    }
    
    void expr_02_in1_set(number in1) {
        this->expr_02_in1 = in1;
        this->expr_02_out1_set(this->expr_02_in1 * this->expr_02_in2);//#map:drifter/*_obj-58:1
    }
    
    number param_02_value_constrain(number v) const {
        v = (v > 3 ? 3 : (v < 0 ? 0 : v));
    
        {
            number oneStep = (number)3 / (number)3;
            number oneStepInv = (oneStep != 0 ? (number)1 / oneStep : 0);
            number numberOfSteps = rnbo_fround(v * oneStepInv * 1 / (number)1) * 1;
            v = numberOfSteps * oneStep;
        }
    
        return v;
    }
    
    void p_18_in1_number_set(number v) {
        this->p_18->updateTime(this->_currentTime);
        this->p_18->eventinlet_20_out1_number_set(v);
    }
    
    void p_13_in1_number_set(number v) {
        this->p_13->updateTime(this->_currentTime);
        this->p_13->eventinlet_07_out1_number_set(v);
    }
    
    number param_03_value_constrain(number v) const {
        v = (v > 100 ? 100 : (v < 0 ? 0 : v));
    
        {
            number oneStep = (number)100 / (number)100;
            number oneStepInv = (oneStep != 0 ? (number)1 / oneStep : 0);
            number numberOfSteps = rnbo_fround(v * oneStepInv * 1 / (number)1) * 1;
            v = numberOfSteps * oneStep;
        }
    
        return v;
    }
    
    void linetilde_11_time_set(number v) {
        this->linetilde_11_time = v;
    }
    
    void linetilde_11_segments_set(const list& v) {
        this->linetilde_11_segments = jsCreateListCopy(v);
    
        if ((bool)(v->length)) {
            if (v->length == 1 && this->linetilde_11_time == 0) {
                this->linetilde_11_activeRamps->length = 0;
                this->linetilde_11_currentValue = v[0];
            } else {
                auto currentTime = this->currentsampletime();
                number lastRampValue = this->linetilde_11_currentValue;
                number rampEnd = currentTime - this->sampleOffsetIntoNextAudioBuffer;
    
                for (Index i = 0; i < this->linetilde_11_activeRamps->length; i += 3) {
                    rampEnd = this->linetilde_11_activeRamps[(Index)(i + 2)];
    
                    if (rampEnd > currentTime) {
                        this->linetilde_11_activeRamps[(Index)(i + 2)] = currentTime;
                        number diff = rampEnd - currentTime;
                        number valueDiff = diff * this->linetilde_11_activeRamps[(Index)(i + 1)];
                        lastRampValue = this->linetilde_11_activeRamps[(Index)i] - valueDiff;
                        this->linetilde_11_activeRamps[(Index)i] = lastRampValue;
                        this->linetilde_11_activeRamps->length = i + 3;
                        rampEnd = currentTime;
                    } else {
                        lastRampValue = this->linetilde_11_activeRamps[(Index)i];
                    }
                }
    
                if (rampEnd < currentTime) {
                    this->linetilde_11_activeRamps->push(lastRampValue);
                    this->linetilde_11_activeRamps->push(0);
                    this->linetilde_11_activeRamps->push(currentTime);
                }
    
                number lastRampEnd = currentTime;
    
                for (Index i = 0; i < v->length; i += 2) {
                    number destinationValue = v[(Index)i];
                    number inc = 0;
                    number rampTimeInSamples;
    
                    if (v->length > i + 1) {
                        rampTimeInSamples = this->mstosamps(v[(Index)(i + 1)]);
    
                        if ((bool)(this->linetilde_11_keepramp)) {
                            this->linetilde_11_time_set(v[(Index)(i + 1)]);
                        }
                    } else {
                        rampTimeInSamples = this->mstosamps(this->linetilde_11_time);
                    }
    
                    if (rampTimeInSamples <= 0) {
                        rampTimeInSamples = 1;
                    }
    
                    inc = (destinationValue - lastRampValue) / rampTimeInSamples;
                    lastRampEnd += rampTimeInSamples;
                    this->linetilde_11_activeRamps->push(destinationValue);
                    this->linetilde_11_activeRamps->push(inc);
                    this->linetilde_11_activeRamps->push(lastRampEnd);
                    lastRampValue = destinationValue;
                }
            }
        }
    }
    
    void expr_04_out1_set(number v) {
        this->expr_04_out1 = v;
    
        {
            list converted = {this->expr_04_out1};
            this->linetilde_11_segments_set(converted);
        }
    }
    
    void expr_04_in1_set(number in1) {
        this->expr_04_in1 = in1;
        this->expr_04_out1_set(this->expr_04_in1 * this->expr_04_in2);//#map:drifter/*_obj-57:1
    }
    
    number param_04_value_constrain(number v) const {
        v = (v > 100 ? 100 : (v < 0 ? 0 : v));
    
        {
            number oneStep = (number)100 / (number)100;
            number oneStepInv = (oneStep != 0 ? (number)1 / oneStep : 0);
            number numberOfSteps = rnbo_fround(v * oneStepInv * 1 / (number)1) * 1;
            v = numberOfSteps * oneStep;
        }
    
        return v;
    }
    
    void dspexpr_62_in3_set(number v) {
        this->dspexpr_62_in3 = v;
    }
    
    void param_04_normalized_set(number v) {
        this->dspexpr_62_in3_set(v);
    }
    
    number param_05_value_constrain(number v) const {
        v = (v > 100 ? 100 : (v < 0 ? 0 : v));
    
        {
            number oneStep = (number)100 / (number)100;
            number oneStepInv = (oneStep != 0 ? (number)1 / oneStep : 0);
            number numberOfSteps = rnbo_fround(v * oneStepInv * 1 / (number)1) * 1;
            v = numberOfSteps * oneStep;
        }
    
        return v;
    }
    
    void p_14_in2_number_set(number v) {
        this->p_14->updateTime(this->_currentTime);
        this->p_14->eventinlet_08_out1_number_set(v);
    }
    
    void p_11_in2_number_set(number v) {
        this->p_11->updateTime(this->_currentTime);
        this->p_11->eventinlet_05_out1_number_set(v);
    }
    
    void p_10_in3_number_set(number v) {
        this->p_10->updateTime(this->_currentTime);
        this->p_10->eventinlet_04_out1_number_set(v);
    }
    
    void param_05_normalized_set(number v) {
        this->p_14_in2_number_set(v);
        this->p_11_in2_number_set(v);
        this->p_10_in3_number_set(v);
    }
    
    number param_06_value_constrain(number v) const {
        v = (v > 3 ? 3 : (v < 0 ? 0 : v));
    
        {
            number oneStep = (number)3 / (number)3;
            number oneStepInv = (oneStep != 0 ? (number)1 / oneStep : 0);
            number numberOfSteps = rnbo_fround(v * oneStepInv * 1 / (number)1) * 1;
            v = numberOfSteps * oneStep;
        }
    
        return v;
    }
    
    void p_17_in1_number_set(number v) {
        this->p_17->updateTime(this->_currentTime);
        this->p_17->eventinlet_19_out1_number_set(v);
    }
    
    number param_07_value_constrain(number v) const {
        v = (v > 100 ? 100 : (v < 0 ? 0 : v));
    
        {
            number oneStep = (number)100 / (number)100;
            number oneStepInv = (oneStep != 0 ? (number)1 / oneStep : 0);
            number numberOfSteps = rnbo_fround(v * oneStepInv * 1 / (number)1) * 1;
            v = numberOfSteps * oneStep;
        }
    
        return v;
    }
    
    void p_12_in2_number_set(number v) {
        this->p_12->updateTime(this->_currentTime);
        this->p_12->eventinlet_06_out1_number_set(v);
    }
    
    void param_07_normalized_set(number v) {
        this->p_12_in2_number_set(v);
    }
    
    number param_08_value_constrain(number v) const {
        v = (v > 100 ? 100 : (v < 0 ? 0 : v));
    
        {
            number oneStep = (number)100 / (number)100;
            number oneStepInv = (oneStep != 0 ? (number)1 / oneStep : 0);
            number numberOfSteps = rnbo_fround(v * oneStepInv * 1 / (number)1) * 1;
            v = numberOfSteps * oneStep;
        }
    
        return v;
    }
    
    void dspexpr_63_in3_set(number v) {
        this->dspexpr_63_in3 = v;
    }
    
    void param_08_normalized_set(number v) {
        this->dspexpr_63_in3_set(v);
    }
    
    number param_09_value_constrain(number v) const {
        v = (v > 3 ? 3 : (v < 0 ? 0 : v));
    
        {
            number oneStep = (number)3 / (number)3;
            number oneStepInv = (oneStep != 0 ? (number)1 / oneStep : 0);
            number numberOfSteps = rnbo_fround(v * oneStepInv * 1 / (number)1) * 1;
            v = numberOfSteps * oneStep;
        }
    
        return v;
    }
    
    void p_20_in1_number_set(number v) {
        this->p_20->updateTime(this->_currentTime);
        this->p_20->eventinlet_22_out1_number_set(v);
    }
    
    void p_15_in1_number_set(number v) {
        this->p_15->updateTime(this->_currentTime);
        this->p_15->eventinlet_09_out1_number_set(v);
    }
    
    number param_10_value_constrain(number v) const {
        v = (v > 100 ? 100 : (v < 0 ? 0 : v));
    
        {
            number oneStep = (number)100 / (number)100;
            number oneStepInv = (oneStep != 0 ? (number)1 / oneStep : 0);
            number numberOfSteps = rnbo_fround(v * oneStepInv * 1 / (number)1) * 1;
            v = numberOfSteps * oneStep;
        }
    
        return v;
    }
    
    void p_19_in2_number_set(number v) {
        this->p_19->updateTime(this->_currentTime);
        this->p_19->eventinlet_21_out1_number_set(v);
    }
    
    void p_16_in2_number_set(number v) {
        this->p_16->updateTime(this->_currentTime);
        this->p_16->eventinlet_10_out1_number_set(v);
    }
    
    void p_09_in3_number_set(number v) {
        this->p_09->updateTime(this->_currentTime);
        this->p_09->eventinlet_03_out1_number_set(v);
    }
    
    void param_10_normalized_set(number v) {
        this->p_19_in2_number_set(v);
        this->p_16_in2_number_set(v);
        this->p_09_in3_number_set(v);
    }
    
    void p_06_in2_list_set(const list& v) {
        this->p_06->updateTime(this->_currentTime);
        this->p_06->eventinlet_02_out1_list_set(v);
    }
    
    void loadmess_08_message_bang() {
        list v = this->loadmess_08_message;
        this->p_06_in2_list_set(v);
    }
    
    void dspexpr_32_in2_set(number v) {
        this->dspexpr_32_in2 = v;
    }
    
    void loadmess_09_message_bang() {
        list v = this->loadmess_09_message;
    
        {
            number converted = (v->length > 0 ? v[0] : 0);
            this->dspexpr_32_in2_set(converted);
        }
    }
    
    void dspexpr_39_in2_set(number v) {
        this->dspexpr_39_in2 = v;
    }
    
    void loadmess_10_message_bang() {
        list v = this->loadmess_10_message;
    
        {
            number converted = (v->length > 0 ? v[0] : 0);
            this->dspexpr_39_in2_set(converted);
        }
    }
    
    void dspexpr_49_in2_set(number v) {
        this->dspexpr_49_in2 = v;
    }
    
    void loadmess_11_message_bang() {
        list v = this->loadmess_11_message;
    
        {
            number converted = (v->length > 0 ? v[0] : 0);
            this->dspexpr_49_in2_set(converted);
        }
    }
    
    void dspexpr_50_in2_set(number v) {
        this->dspexpr_50_in2 = v;
    }
    
    void loadmess_12_message_bang() {
        list v = this->loadmess_12_message;
    
        {
            number converted = (v->length > 0 ? v[0] : 0);
            this->dspexpr_50_in2_set(converted);
        }
    }
    
    void slide_tilde_07_down_set(number v) {
        this->slide_tilde_07_down = v;
    }
    
    void mstosamps_06_out1_set(number v) {
        this->slide_tilde_07_down_set(v);
    }
    
    void mstosamps_06_ms_set(number ms) {
        this->mstosamps_06_ms = ms;
    
        {
            this->mstosamps_06_out1_set(ms * this->sr * 0.001);
            return;
        }
    }
    
    void loadmess_13_message_bang() {
        list v = this->loadmess_13_message;
    
        {
            number converted = (v->length > 0 ? v[0] : 0);
            this->mstosamps_06_ms_set(converted);
        }
    }
    
    void slide_tilde_06_up_set(number v) {
        this->slide_tilde_06_up = v;
    }
    
    void mstosamps_07_out1_set(number v) {
        this->slide_tilde_06_up_set(v);
    }
    
    void mstosamps_07_ms_set(number ms) {
        this->mstosamps_07_ms = ms;
    
        {
            this->mstosamps_07_out1_set(ms * this->sr * 0.001);
            return;
        }
    }
    
    void loadmess_14_message_bang() {
        list v = this->loadmess_14_message;
    
        {
            number converted = (v->length > 0 ? v[0] : 0);
            this->mstosamps_07_ms_set(converted);
        }
    }
    
    void slide_tilde_06_down_set(number v) {
        this->slide_tilde_06_down = v;
    }
    
    void mstosamps_08_out1_set(number v) {
        this->slide_tilde_06_down_set(v);
    }
    
    void mstosamps_08_ms_set(number ms) {
        this->mstosamps_08_ms = ms;
    
        {
            this->mstosamps_08_out1_set(ms * this->sr * 0.001);
            return;
        }
    }
    
    void loadmess_15_message_bang() {
        list v = this->loadmess_15_message;
    
        {
            number converted = (v->length > 0 ? v[0] : 0);
            this->mstosamps_08_ms_set(converted);
        }
    }
    
    void p_17_in1_list_set(const list& v) {
        this->p_17->updateTime(this->_currentTime);
        this->p_17->eventinlet_19_out1_list_set(v);
    }
    
    void loadmess_16_message_bang() {
        list v = this->loadmess_16_message;
        this->p_17_in1_list_set(v);
    }
    
    void ctlin_01_outchannel_set(number ) {}
    
    void ctlin_01_outcontroller_set(number ) {}
    
    void fromnormalized_01_output_set(number v) {
        this->param_02_value_set(v);
    }
    
    void fromnormalized_01_input_set(number v) {
        this->fromnormalized_01_output_set(this->fromnormalized(1, v));
    }
    
    void expr_03_out1_set(number v) {
        this->expr_03_out1 = v;
        this->fromnormalized_01_input_set(this->expr_03_out1);
    }
    
    void expr_03_in1_set(number in1) {
        this->expr_03_in1 = in1;
        this->expr_03_out1_set(this->expr_03_in1 * this->expr_03_in2);//#map:expr_03:1
    }
    
    void ctlin_01_value_set(number v) {
        this->expr_03_in1_set(v);
    }
    
    void ctlin_01_midihandler(int status, int channel, int port, ConstByteArray data, Index length) {
        RNBO_UNUSED(length);
        RNBO_UNUSED(port);
    
        if (status == 0xB0 && (channel == this->ctlin_01_channel || this->ctlin_01_channel == -1) && (data[1] == this->ctlin_01_controller || this->ctlin_01_controller == -1)) {
            this->ctlin_01_outchannel_set(channel);
            this->ctlin_01_outcontroller_set(data[1]);
            this->ctlin_01_value_set(data[2]);
            this->ctlin_01_status = 0;
        }
    }
    
    void ctlin_02_outchannel_set(number ) {}
    
    void ctlin_02_outcontroller_set(number ) {}
    
    void fromnormalized_02_output_set(number v) {
        this->param_06_value_set(v);
    }
    
    void fromnormalized_02_input_set(number v) {
        this->fromnormalized_02_output_set(this->fromnormalized(5, v));
    }
    
    void expr_05_out1_set(number v) {
        this->expr_05_out1 = v;
        this->fromnormalized_02_input_set(this->expr_05_out1);
    }
    
    void expr_05_in1_set(number in1) {
        this->expr_05_in1 = in1;
        this->expr_05_out1_set(this->expr_05_in1 * this->expr_05_in2);//#map:expr_05:1
    }
    
    void ctlin_02_value_set(number v) {
        this->expr_05_in1_set(v);
    }
    
    void ctlin_02_midihandler(int status, int channel, int port, ConstByteArray data, Index length) {
        RNBO_UNUSED(length);
        RNBO_UNUSED(port);
    
        if (status == 0xB0 && (channel == this->ctlin_02_channel || this->ctlin_02_channel == -1) && (data[1] == this->ctlin_02_controller || this->ctlin_02_controller == -1)) {
            this->ctlin_02_outchannel_set(channel);
            this->ctlin_02_outcontroller_set(data[1]);
            this->ctlin_02_value_set(data[2]);
            this->ctlin_02_status = 0;
        }
    }
    
    void ctlin_03_outchannel_set(number ) {}
    
    void ctlin_03_outcontroller_set(number ) {}
    
    void fromnormalized_03_output_set(number v) {
        this->param_09_value_set(v);
    }
    
    void fromnormalized_03_input_set(number v) {
        this->fromnormalized_03_output_set(this->fromnormalized(8, v));
    }
    
    void expr_06_out1_set(number v) {
        this->expr_06_out1 = v;
        this->fromnormalized_03_input_set(this->expr_06_out1);
    }
    
    void expr_06_in1_set(number in1) {
        this->expr_06_in1 = in1;
        this->expr_06_out1_set(this->expr_06_in1 * this->expr_06_in2);//#map:expr_06:1
    }
    
    void ctlin_03_value_set(number v) {
        this->expr_06_in1_set(v);
    }
    
    void ctlin_03_midihandler(int status, int channel, int port, ConstByteArray data, Index length) {
        RNBO_UNUSED(length);
        RNBO_UNUSED(port);
    
        if (status == 0xB0 && (channel == this->ctlin_03_channel || this->ctlin_03_channel == -1) && (data[1] == this->ctlin_03_controller || this->ctlin_03_controller == -1)) {
            this->ctlin_03_outchannel_set(channel);
            this->ctlin_03_outcontroller_set(data[1]);
            this->ctlin_03_value_set(data[2]);
            this->ctlin_03_status = 0;
        }
    }
    
    void p_06_perform(Index n) {
        this->p_06->process(nullptr, 0, nullptr, 0, n);
    }
    
    void ip_06_perform(SampleValue * out, Index n) {
        auto __ip_06_lastValue = this->ip_06_lastValue;
        auto __ip_06_lastIndex = this->ip_06_lastIndex;
    
        for (Index i = 0; i < n; i++) {
            out[(Index)i] = ((SampleIndex)(i) >= __ip_06_lastIndex ? __ip_06_lastValue : this->ip_06_sigbuf[(Index)i]);
        }
    
        __ip_06_lastIndex = 0;
        this->ip_06_lastIndex = __ip_06_lastIndex;
    }
    
    void linetilde_10_perform(SampleValue * out, Index n) {
        auto __linetilde_10_time = this->linetilde_10_time;
        auto __linetilde_10_keepramp = this->linetilde_10_keepramp;
        auto __linetilde_10_currentValue = this->linetilde_10_currentValue;
        Index i = 0;
    
        if ((bool)(this->linetilde_10_activeRamps->length)) {
            while ((bool)(this->linetilde_10_activeRamps->length) && i < n) {
                number destinationValue = this->linetilde_10_activeRamps[0];
                number inc = this->linetilde_10_activeRamps[1];
                number rampTimeInSamples = this->linetilde_10_activeRamps[2] - this->audioProcessSampleCount - i;
                number val = __linetilde_10_currentValue;
    
                while (rampTimeInSamples > 0 && i < n) {
                    out[(Index)i] = val;
                    val += inc;
                    i++;
                    rampTimeInSamples--;
                }
    
                if (rampTimeInSamples <= 0) {
                    val = destinationValue;
                    this->linetilde_10_activeRamps->splice(0, 3);
    
                    if ((bool)(!(bool)(this->linetilde_10_activeRamps->length))) {
                        this->getEngine()->scheduleClockEventWithValue(
                            this,
                            -281953904,
                            this->sampsToMs((SampleIndex)(this->vs)) + this->_currentTime,
                            0
                        );;
    
                        if ((bool)(!(bool)(__linetilde_10_keepramp))) {
                            __linetilde_10_time = 0;
                        }
                    }
                }
    
                __linetilde_10_currentValue = val;
            }
        }
    
        while (i < n) {
            out[(Index)i] = __linetilde_10_currentValue;
            i++;
        }
    
        this->linetilde_10_currentValue = __linetilde_10_currentValue;
        this->linetilde_10_time = __linetilde_10_time;
    }
    
    void dspexpr_26_perform(const Sample * in1, number in2, number in3, SampleValue * out1, Index n) {
        RNBO_UNUSED(in3);
        RNBO_UNUSED(in2);
        Index i;
    
        for (i = 0; i < n; i++) {
            out1[(Index)i] = (in1[(Index)i] > 0.01 ? 0.01 : (in1[(Index)i] < 0 ? 0 : in1[(Index)i]));//#map:_###_obj_###_:1
        }
    }
    
    void p_07_perform(SampleValue * out1, SampleValue * out2, Index n) {
        // subpatcher: crackle_stereo
        SampleArray<2> outs = {out1, out2};
    
        this->p_07->process(nullptr, 0, outs, 2, n);
    }
    
    void dspexpr_32_perform(const Sample * in1, number in2, SampleValue * out1, Index n) {
        Index i;
    
        for (i = 0; i < n; i++) {
            out1[(Index)i] = in1[(Index)i] * in2;//#map:_###_obj_###_:1
        }
    }
    
    void ip_07_perform(SampleValue * out, Index n) {
        auto __ip_07_lastValue = this->ip_07_lastValue;
        auto __ip_07_lastIndex = this->ip_07_lastIndex;
    
        for (Index i = 0; i < n; i++) {
            out[(Index)i] = ((SampleIndex)(i) >= __ip_07_lastIndex ? __ip_07_lastValue : this->ip_07_sigbuf[(Index)i]);
        }
    
        __ip_07_lastIndex = 0;
        this->ip_07_lastIndex = __ip_07_lastIndex;
    }
    
    void ip_08_perform(SampleValue * out, Index n) {
        auto __ip_08_lastValue = this->ip_08_lastValue;
        auto __ip_08_lastIndex = this->ip_08_lastIndex;
    
        for (Index i = 0; i < n; i++) {
            out[(Index)i] = ((SampleIndex)(i) >= __ip_08_lastIndex ? __ip_08_lastValue : this->ip_08_sigbuf[(Index)i]);
        }
    
        __ip_08_lastIndex = 0;
        this->ip_08_lastIndex = __ip_08_lastIndex;
    }
    
    void noise_tilde_11_perform(SampleValue * out1, Index n) {
        auto __noise_tilde_11_state = this->noise_tilde_11_state;
        Index i;
    
        for (i = 0; i < n; i++) {
            out1[(Index)i] = xoshiro_next(__noise_tilde_11_state);
        }
    }
    
    void dspexpr_39_perform(const Sample * in1, number in2, SampleValue * out1, Index n) {
        Index i;
    
        for (i = 0; i < n; i++) {
            out1[(Index)i] = in1[(Index)i] * in2;//#map:_###_obj_###_:1
        }
    }
    
    void signaladder_01_perform(
        const SampleValue * in1,
        const SampleValue * in2,
        SampleValue * out,
        Index n
    ) {
        Index i;
    
        for (i = 0; i < n; i++) {
            out[(Index)i] = in1[(Index)i] + in2[(Index)i];
        }
    }
    
    void dspexpr_33_perform(const Sample * in1, SampleValue * out1, Index n) {
        Index i;
    
        for (i = 0; i < n; i++) {
            out1[(Index)i] = in1[(Index)i];//#map:_###_obj_###_:1
        }
    }
    
    void ip_09_perform(SampleValue * out, Index n) {
        auto __ip_09_lastValue = this->ip_09_lastValue;
        auto __ip_09_lastIndex = this->ip_09_lastIndex;
    
        for (Index i = 0; i < n; i++) {
            out[(Index)i] = ((SampleIndex)(i) >= __ip_09_lastIndex ? __ip_09_lastValue : this->ip_09_sigbuf[(Index)i]);
        }
    
        __ip_09_lastIndex = 0;
        this->ip_09_lastIndex = __ip_09_lastIndex;
    }
    
    void p_08_perform(SampleValue * out1, SampleValue * out2, Index n) {
        // subpatcher: crackle_stereo
        SampleArray<2> outs = {out1, out2};
    
        this->p_08->process(nullptr, 0, outs, 2, n);
    }
    
    void dspexpr_49_perform(const Sample * in1, number in2, SampleValue * out1, Index n) {
        Index i;
    
        for (i = 0; i < n; i++) {
            out1[(Index)i] = in1[(Index)i] * in2;//#map:_###_obj_###_:1
        }
    }
    
    void noise_tilde_12_perform(SampleValue * out1, Index n) {
        auto __noise_tilde_12_state = this->noise_tilde_12_state;
        Index i;
    
        for (i = 0; i < n; i++) {
            out1[(Index)i] = xoshiro_next(__noise_tilde_12_state);
        }
    }
    
    void dspexpr_50_perform(const Sample * in1, number in2, SampleValue * out1, Index n) {
        Index i;
    
        for (i = 0; i < n; i++) {
            out1[(Index)i] = in1[(Index)i] * in2;//#map:_###_obj_###_:1
        }
    }
    
    void signaladder_02_perform(
        const SampleValue * in1,
        const SampleValue * in2,
        SampleValue * out,
        Index n
    ) {
        Index i;
    
        for (i = 0; i < n; i++) {
            out[(Index)i] = in1[(Index)i] + in2[(Index)i];
        }
    }
    
    void dspexpr_48_perform(const Sample * in1, SampleValue * out1, Index n) {
        Index i;
    
        for (i = 0; i < n; i++) {
            out1[(Index)i] = in1[(Index)i];//#map:_###_obj_###_:1
        }
    }
    
    void dspexpr_47_perform(
        const Sample * in1,
        const Sample * in2,
        number in3,
        SampleValue * out1,
        Index n
    ) {
        RNBO_UNUSED(in3);
        Index i;
    
        for (i = 0; i < n; i++) {
            out1[(Index)i] = in1[(Index)i] + 0.2 * (in2[(Index)i] - in1[(Index)i]);//#map:_###_obj_###_:1
        }
    }
    
    void dspexpr_46_perform(const Sample * in1, const Sample * in2, SampleValue * out1, Index n) {
        Index i;
    
        for (i = 0; i < n; i++) {
            out1[(Index)i] = in1[(Index)i] * in2[(Index)i];//#map:_###_obj_###_:1
        }
    }
    
    void dspexpr_43_perform(
        const Sample * in1,
        const Sample * in2,
        number in3,
        SampleValue * out1,
        Index n
    ) {
        RNBO_UNUSED(in3);
        Index i;
    
        for (i = 0; i < n; i++) {
            out1[(Index)i] = in1[(Index)i] + 0.2 * (in2[(Index)i] - in1[(Index)i]);//#map:_###_obj_###_:1
        }
    }
    
    void dspexpr_41_perform(const Sample * in1, const Sample * in2, SampleValue * out1, Index n) {
        Index i;
    
        for (i = 0; i < n; i++) {
            out1[(Index)i] = in1[(Index)i] * in2[(Index)i];//#map:_###_obj_###_:1
        }
    }
    
    void dspexpr_52_perform(const Sample * in1, SampleValue * out1, Index n) {
        Index i;
    
        for (i = 0; i < n; i++) {
            out1[(Index)i] = rnbo_abs(in1[(Index)i]);//#map:_###_obj_###_:1
        }
    }
    
    void dspexpr_53_perform(const Sample * in1, SampleValue * out1, Index n) {
        Index i;
    
        for (i = 0; i < n; i++) {
            out1[(Index)i] = rnbo_abs(in1[(Index)i]);//#map:_###_obj_###_:1
        }
    }
    
    void maximum_tilde_01_perform(const Sample * x, const Sample * y, SampleValue * out1, Index n) {
        Index i;
    
        for (i = 0; i < n; i++) {
            out1[(Index)i] = (x[(Index)i] < y[(Index)i] ? y[(Index)i] : x[(Index)i]);
        }
    }
    
    void slide_tilde_07_perform(const Sample * x, number up, number down, SampleValue * out1, Index n) {
        RNBO_UNUSED(up);
        auto __slide_tilde_07_prev = this->slide_tilde_07_prev;
        auto iup = this->safediv(1., this->maximum(1., rnbo_abs(0)));
        auto idown = this->safediv(1., this->maximum(1., rnbo_abs(down)));
        Index i;
    
        for (i = 0; i < n; i++) {
            number temp = x[(Index)i] - __slide_tilde_07_prev;
            __slide_tilde_07_prev = __slide_tilde_07_prev + ((x[(Index)i] > __slide_tilde_07_prev ? iup : idown)) * temp;
            out1[(Index)i] = __slide_tilde_07_prev;
        }
    
        this->slide_tilde_07_prev = __slide_tilde_07_prev;
    }
    
    void dspexpr_51_perform(const Sample * in1, number in2, number in3, SampleValue * out1, Index n) {
        RNBO_UNUSED(in3);
        RNBO_UNUSED(in2);
        Index i;
    
        for (i = 0; i < n; i++) {
            out1[(Index)i] = (in1[(Index)i] > 0.1 ? 0.1 : (in1[(Index)i] < 0 ? 0 : in1[(Index)i]));//#map:_###_obj_###_:1
        }
    }
    
    void scale_tilde_12_perform(
        const Sample * x,
        number lowin,
        number hiin,
        number lowout,
        number highout,
        number pow,
        SampleValue * out1,
        Index n
    ) {
        RNBO_UNUSED(pow);
        RNBO_UNUSED(highout);
        RNBO_UNUSED(lowout);
        RNBO_UNUSED(hiin);
        RNBO_UNUSED(lowin);
        auto inscale = this->safediv(1., 0.1 - 0);
        number outdiff = 1 - 0;
        Index i;
    
        for (i = 0; i < n; i++) {
            number value = (x[(Index)i] - 0) * inscale;
    
            if (value > 0)
                value = this->safepow(value, 0.5);
            else
                value = -this->safepow(-value, 0.5);
    
            value = value * outdiff + 0;
            out1[(Index)i] = value;
        }
    }
    
    void slide_tilde_06_perform(const Sample * x, number up, number down, SampleValue * out1, Index n) {
        auto __slide_tilde_06_prev = this->slide_tilde_06_prev;
        auto iup = this->safediv(1., this->maximum(1., rnbo_abs(up)));
        auto idown = this->safediv(1., this->maximum(1., rnbo_abs(down)));
        Index i;
    
        for (i = 0; i < n; i++) {
            number temp = x[(Index)i] - __slide_tilde_06_prev;
            __slide_tilde_06_prev = __slide_tilde_06_prev + ((x[(Index)i] > __slide_tilde_06_prev ? iup : idown)) * temp;
            out1[(Index)i] = __slide_tilde_06_prev;
        }
    
        this->slide_tilde_06_prev = __slide_tilde_06_prev;
    }
    
    void dspexpr_45_perform(const Sample * in1, const Sample * in2, SampleValue * out1, Index n) {
        Index i;
    
        for (i = 0; i < n; i++) {
            out1[(Index)i] = in1[(Index)i] * in2[(Index)i];//#map:_###_obj_###_:1
        }
    }
    
    void dspexpr_42_perform(const Sample * in1, number in2, SampleValue * out1, Index n) {
        RNBO_UNUSED(in2);
        Index i;
    
        for (i = 0; i < n; i++) {
            out1[(Index)i] = in1[(Index)i] * 5;//#map:_###_obj_###_:1
        }
    }
    
    void dspexpr_34_perform(const Sample * in1, const Sample * in2, SampleValue * out1, Index n) {
        Index i;
    
        for (i = 0; i < n; i++) {
            out1[(Index)i] = in1[(Index)i] + in2[(Index)i];//#map:_###_obj_###_:1
        }
    }
    
    void dspexpr_40_perform(const Sample * in1, const Sample * in2, SampleValue * out1, Index n) {
        Index i;
    
        for (i = 0; i < n; i++) {
            out1[(Index)i] = in1[(Index)i] * in2[(Index)i];//#map:_###_obj_###_:1
        }
    }
    
    void dspexpr_31_perform(const Sample * in1, number in2, SampleValue * out1, Index n) {
        RNBO_UNUSED(in2);
        Index i;
    
        for (i = 0; i < n; i++) {
            out1[(Index)i] = in1[(Index)i] * 5;//#map:_###_obj_###_:1
        }
    }
    
    void dspexpr_27_perform(const Sample * in1, const Sample * in2, SampleValue * out1, Index n) {
        Index i;
    
        for (i = 0; i < n; i++) {
            out1[(Index)i] = in1[(Index)i] + in2[(Index)i];//#map:_###_obj_###_:1
        }
    }
    
    void p_13_perform(SampleValue * out1, Index n) {
        SampleArray<1> outs = {out1};
        this->p_13->process(nullptr, 0, outs, 1, n);
    }
    
    void p_11_perform(const SampleValue * in1, SampleValue * out1, Index n) {
        // subpatcher: amount
        ConstSampleArray<1> ins = {in1};
    
        SampleArray<1> outs = {out1};
        this->p_11->process(ins, 1, outs, 1, n);
    }
    
    void p_15_perform(SampleValue * out1, Index n) {
        SampleArray<1> outs = {out1};
        this->p_15->process(nullptr, 0, outs, 1, n);
    }
    
    void p_16_perform(const SampleValue * in1, SampleValue * out1, Index n) {
        // subpatcher: amount
        ConstSampleArray<1> ins = {in1};
    
        SampleArray<1> outs = {out1};
        this->p_16->process(ins, 1, outs, 1, n);
    }
    
    void p_17_perform(SampleValue * out1, Index n) {
        // subpatcher: dropout
        SampleArray<1> outs = {out1};
    
        this->p_17->process(nullptr, 0, outs, 1, n);
    }
    
    void p_12_perform(const SampleValue * in1, SampleValue * out1, Index n) {
        // subpatcher: amount
        ConstSampleArray<1> ins = {in1};
    
        SampleArray<1> outs = {out1};
        this->p_12->process(ins, 1, outs, 1, n);
    }
    
    void signaladder_03_perform(
        const SampleValue * in1,
        const SampleValue * in2,
        SampleValue * out,
        Index n
    ) {
        Index i;
    
        for (i = 0; i < n; i++) {
            out[(Index)i] = in1[(Index)i] + in2[(Index)i];
        }
    }
    
    void dspexpr_58_perform(const Sample * in1, const Sample * in2, SampleValue * out1, Index n) {
        Index i;
    
        for (i = 0; i < n; i++) {
            out1[(Index)i] = in1[(Index)i] * in2[(Index)i];//#map:_###_obj_###_:1
        }
    }
    
    void signaladder_04_perform(
        const SampleValue * in1,
        const SampleValue * in2,
        SampleValue * out,
        Index n
    ) {
        Index i;
    
        for (i = 0; i < n; i++) {
            out[(Index)i] = in1[(Index)i] + in2[(Index)i];
        }
    }
    
    void dspexpr_54_perform(const Sample * in1, const Sample * in2, SampleValue * out1, Index n) {
        Index i;
    
        for (i = 0; i < n; i++) {
            out1[(Index)i] = in1[(Index)i] * in2[(Index)i];//#map:_###_obj_###_:1
        }
    }
    
    void dspexpr_57_perform(const Sample * in1, const Sample * in2, SampleValue * out1, Index n) {
        Index i;
    
        for (i = 0; i < n; i++) {
            out1[(Index)i] = in1[(Index)i] * in2[(Index)i];//#map:_###_obj_###_:1
        }
    }
    
    void dspexpr_37_perform(const Sample * in1, const Sample * in2, SampleValue * out1, Index n) {
        Index i;
    
        for (i = 0; i < n; i++) {
            out1[(Index)i] = in1[(Index)i] * in2[(Index)i];//#map:_###_obj_###_:1
        }
    }
    
    void dspexpr_30_perform(const Sample * in1, const Sample * in2, SampleValue * out1, Index n) {
        Index i;
    
        for (i = 0; i < n; i++) {
            out1[(Index)i] = in1[(Index)i] * in2[(Index)i];//#map:_###_obj_###_:1
        }
    }
    
    void dspexpr_29_perform(const Sample * in1, const Sample * in2, SampleValue * out1, Index n) {
        Index i;
    
        for (i = 0; i < n; i++) {
            out1[(Index)i] = in1[(Index)i] * in2[(Index)i];//#map:_###_obj_###_:1
        }
    }
    
    void dspexpr_28_perform(const Sample * in1, const Sample * in2, SampleValue * out1, Index n) {
        Index i;
    
        for (i = 0; i < n; i++) {
            out1[(Index)i] = in1[(Index)i] * in2[(Index)i];//#map:_###_obj_###_:1
        }
    }
    
    void linetilde_11_perform(SampleValue * out, Index n) {
        auto __linetilde_11_time = this->linetilde_11_time;
        auto __linetilde_11_keepramp = this->linetilde_11_keepramp;
        auto __linetilde_11_currentValue = this->linetilde_11_currentValue;
        Index i = 0;
    
        if ((bool)(this->linetilde_11_activeRamps->length)) {
            while ((bool)(this->linetilde_11_activeRamps->length) && i < n) {
                number destinationValue = this->linetilde_11_activeRamps[0];
                number inc = this->linetilde_11_activeRamps[1];
                number rampTimeInSamples = this->linetilde_11_activeRamps[2] - this->audioProcessSampleCount - i;
                number val = __linetilde_11_currentValue;
    
                while (rampTimeInSamples > 0 && i < n) {
                    out[(Index)i] = val;
                    val += inc;
                    i++;
                    rampTimeInSamples--;
                }
    
                if (rampTimeInSamples <= 0) {
                    val = destinationValue;
                    this->linetilde_11_activeRamps->splice(0, 3);
    
                    if ((bool)(!(bool)(this->linetilde_11_activeRamps->length))) {
                        this->getEngine()->scheduleClockEventWithValue(
                            this,
                            -1841075377,
                            this->sampsToMs((SampleIndex)(this->vs)) + this->_currentTime,
                            0
                        );;
    
                        if ((bool)(!(bool)(__linetilde_11_keepramp))) {
                            __linetilde_11_time = 0;
                        }
                    }
                }
    
                __linetilde_11_currentValue = val;
            }
        }
    
        while (i < n) {
            out[(Index)i] = __linetilde_11_currentValue;
            i++;
        }
    
        this->linetilde_11_currentValue = __linetilde_11_currentValue;
        this->linetilde_11_time = __linetilde_11_time;
    }
    
    void dspexpr_38_perform(
        const Sample * in1,
        const Sample * in2,
        const Sample * in3,
        SampleValue * out1,
        Index n
    ) {
        Index i;
    
        for (i = 0; i < n; i++) {
            out1[(Index)i] = in1[(Index)i] + in3[(Index)i] * (in2[(Index)i] - in1[(Index)i]);//#map:_###_obj_###_:1
        }
    }
    
    void scale_tilde_10_perform(
        const Sample * x,
        number lowin,
        number hiin,
        number lowout,
        number highout,
        number pow,
        SampleValue * out1,
        Index n
    ) {
        RNBO_UNUSED(pow);
        RNBO_UNUSED(highout);
        RNBO_UNUSED(lowout);
        RNBO_UNUSED(hiin);
        RNBO_UNUSED(lowin);
        auto inscale = this->safediv(1., 1 - 0);
        number outdiff = 1 - -1;
        Index i;
    
        for (i = 0; i < n; i++) {
            number value = (x[(Index)i] - 0) * inscale;
            value = value * outdiff + -1;
            out1[(Index)i] = value;
        }
    }
    
    void p_18_perform(SampleValue * out1, Index n) {
        SampleArray<1> outs = {out1};
        this->p_18->process(nullptr, 0, outs, 1, n);
    }
    
    void dspexpr_62_perform(
        const Sample * in1,
        const Sample * in2,
        number in3,
        SampleValue * out1,
        Index n
    ) {
        Index i;
    
        for (i = 0; i < n; i++) {
            out1[(Index)i] = in1[(Index)i] + in3 * (in2[(Index)i] - in1[(Index)i]);//#map:_###_obj_###_:1
        }
    }
    
    void p_14_perform(const SampleValue * in1, SampleValue * out1, Index n) {
        // subpatcher: amount
        ConstSampleArray<1> ins = {in1};
    
        SampleArray<1> outs = {out1};
        this->p_14->process(ins, 1, outs, 1, n);
    }
    
    void dspexpr_61_perform(const Sample * in1, const Sample * in2, SampleValue * out1, Index n) {
        Index i;
    
        for (i = 0; i < n; i++) {
            out1[(Index)i] = in1[(Index)i] * in2[(Index)i];//#map:_###_obj_###_:1
        }
    }
    
    void p_10_perform(
        const SampleValue * in1,
        const SampleValue * in2,
        SampleValue * out1,
        SampleValue * out2,
        Index n
    ) {
        // subpatcher: smallGainBump
        ConstSampleArray<2> ins = {in1, in2};
    
        SampleArray<2> outs = {out1, out2};
        this->p_10->process(ins, 2, outs, 2, n);
    }
    
    void dspexpr_56_perform(const Sample * in1, const Sample * in2, SampleValue * out1, Index n) {
        Index i;
    
        for (i = 0; i < n; i++) {
            out1[(Index)i] = in1[(Index)i] * in2[(Index)i];//#map:_###_obj_###_:1
        }
    }
    
    void dspexpr_36_perform(const Sample * in1, const Sample * in2, SampleValue * out1, Index n) {
        Index i;
    
        for (i = 0; i < n; i++) {
            out1[(Index)i] = in1[(Index)i] * in2[(Index)i];//#map:_###_obj_###_:1
        }
    }
    
    void p_20_perform(SampleValue * out1, Index n) {
        SampleArray<1> outs = {out1};
        this->p_20->process(nullptr, 0, outs, 1, n);
    }
    
    void dspexpr_63_perform(
        const Sample * in1,
        const Sample * in2,
        number in3,
        SampleValue * out1,
        Index n
    ) {
        Index i;
    
        for (i = 0; i < n; i++) {
            out1[(Index)i] = in1[(Index)i] + in3 * (in2[(Index)i] - in1[(Index)i]);//#map:_###_obj_###_:1
        }
    }
    
    void p_19_perform(const SampleValue * in1, SampleValue * out1, Index n) {
        // subpatcher: amount
        ConstSampleArray<1> ins = {in1};
    
        SampleArray<1> outs = {out1};
        this->p_19->process(ins, 1, outs, 1, n);
    }
    
    void dspexpr_35_perform(const Sample * in1, const Sample * in2, SampleValue * out1, Index n) {
        Index i;
    
        for (i = 0; i < n; i++) {
            out1[(Index)i] = in1[(Index)i] * in2[(Index)i];//#map:_###_obj_###_:1
        }
    }
    
    void dspexpr_44_perform(
        const Sample * in1,
        const Sample * in2,
        const Sample * in3,
        SampleValue * out1,
        Index n
    ) {
        Index i;
    
        for (i = 0; i < n; i++) {
            out1[(Index)i] = in1[(Index)i] + in3[(Index)i] * (in2[(Index)i] - in1[(Index)i]);//#map:_###_obj_###_:1
        }
    }
    
    void scale_tilde_11_perform(
        const Sample * x,
        number lowin,
        number hiin,
        number lowout,
        number highout,
        number pow,
        SampleValue * out1,
        Index n
    ) {
        RNBO_UNUSED(pow);
        RNBO_UNUSED(highout);
        RNBO_UNUSED(lowout);
        RNBO_UNUSED(hiin);
        RNBO_UNUSED(lowin);
        auto inscale = this->safediv(1., 1 - 0);
        number outdiff = 1 - -1;
        Index i;
    
        for (i = 0; i < n; i++) {
            number value = (x[(Index)i] - 0) * inscale;
            value = value * outdiff + -1;
            out1[(Index)i] = value;
        }
    }
    
    void dspexpr_60_perform(const Sample * in1, const Sample * in2, SampleValue * out1, Index n) {
        Index i;
    
        for (i = 0; i < n; i++) {
            out1[(Index)i] = in1[(Index)i] * in2[(Index)i];//#map:_###_obj_###_:1
        }
    }
    
    void p_09_perform(
        const SampleValue * in1,
        const SampleValue * in2,
        SampleValue * out1,
        SampleValue * out2,
        Index n
    ) {
        // subpatcher: smallGainBump
        ConstSampleArray<2> ins = {in1, in2};
    
        SampleArray<2> outs = {out1, out2};
        this->p_09->process(ins, 2, outs, 2, n);
    }
    
    void dspexpr_55_perform(
        const Sample * in1,
        const Sample * in2,
        const Sample * in3,
        SampleValue * out1,
        Index n
    ) {
        Index i;
    
        for (i = 0; i < n; i++) {
            out1[(Index)i] = in1[(Index)i] + in3[(Index)i] * (in2[(Index)i] - in1[(Index)i]);//#map:_###_obj_###_:1
        }
    }
    
    void dspexpr_59_perform(
        const Sample * in1,
        const Sample * in2,
        const Sample * in3,
        SampleValue * out1,
        Index n
    ) {
        Index i;
    
        for (i = 0; i < n; i++) {
            out1[(Index)i] = in1[(Index)i] + in3[(Index)i] * (in2[(Index)i] - in1[(Index)i]);//#map:_###_obj_###_:1
        }
    }
    
    void stackprotect_perform(Index n) {
        RNBO_UNUSED(n);
        auto __stackprotect_count = this->stackprotect_count;
        __stackprotect_count = 0;
        this->stackprotect_count = __stackprotect_count;
    }
    
    void param_01_getPresetValue(PatcherStateInterface& preset) {
        preset["value"] = this->param_01_value;
    }
    
    void param_01_setPresetValue(PatcherStateInterface& preset) {
        if ((bool)(stateIsEmpty(preset)))
            return;
    
        this->param_01_value_set(preset["value"]);
    }
    
    void ip_06_init() {
        this->ip_06_lastValue = this->ip_06_value;
    }
    
    void ip_06_dspsetup(bool force) {
        if ((bool)(this->ip_06_setupDone) && (bool)(!(bool)(force)))
            return;
    
        this->ip_06_lastIndex = 0;
        this->ip_06_setupDone = true;
    }
    
    void ip_07_init() {
        this->ip_07_lastValue = this->ip_07_value;
    }
    
    void ip_07_dspsetup(bool force) {
        if ((bool)(this->ip_07_setupDone) && (bool)(!(bool)(force)))
            return;
    
        this->ip_07_lastIndex = 0;
        this->ip_07_setupDone = true;
    }
    
    void ip_08_init() {
        this->ip_08_lastValue = this->ip_08_value;
    }
    
    void ip_08_dspsetup(bool force) {
        if ((bool)(this->ip_08_setupDone) && (bool)(!(bool)(force)))
            return;
    
        this->ip_08_lastIndex = 0;
        this->ip_08_setupDone = true;
    }
    
    void noise_tilde_11_init() {
        this->noise_tilde_11_reset();
    }
    
    void noise_tilde_11_reset() {
        xoshiro_reset(
            systemticks() + this->voice() + this->random(0, 10000),
            this->noise_tilde_11_state
        );
    }
    
    void ip_09_init() {
        this->ip_09_lastValue = this->ip_09_value;
    }
    
    void ip_09_dspsetup(bool force) {
        if ((bool)(this->ip_09_setupDone) && (bool)(!(bool)(force)))
            return;
    
        this->ip_09_lastIndex = 0;
        this->ip_09_setupDone = true;
    }
    
    void noise_tilde_12_init() {
        this->noise_tilde_12_reset();
    }
    
    void noise_tilde_12_reset() {
        xoshiro_reset(
            systemticks() + this->voice() + this->random(0, 10000),
            this->noise_tilde_12_state
        );
    }
    
    void param_02_getPresetValue(PatcherStateInterface& preset) {
        preset["value"] = this->param_02_value;
    }
    
    void param_02_setPresetValue(PatcherStateInterface& preset) {
        if ((bool)(stateIsEmpty(preset)))
            return;
    
        this->param_02_value_set(preset["value"]);
    }
    
    void param_03_getPresetValue(PatcherStateInterface& preset) {
        preset["value"] = this->param_03_value;
    }
    
    void param_03_setPresetValue(PatcherStateInterface& preset) {
        if ((bool)(stateIsEmpty(preset)))
            return;
    
        this->param_03_value_set(preset["value"]);
    }
    
    void param_04_getPresetValue(PatcherStateInterface& preset) {
        preset["value"] = this->param_04_value;
    }
    
    void param_04_setPresetValue(PatcherStateInterface& preset) {
        if ((bool)(stateIsEmpty(preset)))
            return;
    
        this->param_04_value_set(preset["value"]);
    }
    
    void param_05_getPresetValue(PatcherStateInterface& preset) {
        preset["value"] = this->param_05_value;
    }
    
    void param_05_setPresetValue(PatcherStateInterface& preset) {
        if ((bool)(stateIsEmpty(preset)))
            return;
    
        this->param_05_value_set(preset["value"]);
    }
    
    void param_06_getPresetValue(PatcherStateInterface& preset) {
        preset["value"] = this->param_06_value;
    }
    
    void param_06_setPresetValue(PatcherStateInterface& preset) {
        if ((bool)(stateIsEmpty(preset)))
            return;
    
        this->param_06_value_set(preset["value"]);
    }
    
    void param_07_getPresetValue(PatcherStateInterface& preset) {
        preset["value"] = this->param_07_value;
    }
    
    void param_07_setPresetValue(PatcherStateInterface& preset) {
        if ((bool)(stateIsEmpty(preset)))
            return;
    
        this->param_07_value_set(preset["value"]);
    }
    
    void param_08_getPresetValue(PatcherStateInterface& preset) {
        preset["value"] = this->param_08_value;
    }
    
    void param_08_setPresetValue(PatcherStateInterface& preset) {
        if ((bool)(stateIsEmpty(preset)))
            return;
    
        this->param_08_value_set(preset["value"]);
    }
    
    void param_09_getPresetValue(PatcherStateInterface& preset) {
        preset["value"] = this->param_09_value;
    }
    
    void param_09_setPresetValue(PatcherStateInterface& preset) {
        if ((bool)(stateIsEmpty(preset)))
            return;
    
        this->param_09_value_set(preset["value"]);
    }
    
    void param_10_getPresetValue(PatcherStateInterface& preset) {
        preset["value"] = this->param_10_value;
    }
    
    void param_10_setPresetValue(PatcherStateInterface& preset) {
        if ((bool)(stateIsEmpty(preset)))
            return;
    
        this->param_10_value_set(preset["value"]);
    }
    
    bool stackprotect_check() {
        this->stackprotect_count++;
    
        if (this->stackprotect_count > 128) {
            console->log("STACK OVERFLOW DETECTED - stopped processing branch !");
            return true;
        }
    
        return false;
    }
    
    void updateTime(MillisecondTime time) {
        this->_currentTime = time;
        this->sampleOffsetIntoNextAudioBuffer = (SampleIndex)(rnbo_fround(this->msToSamps(time - this->getEngine()->getCurrentTime(), this->sr)));
    
        if (this->sampleOffsetIntoNextAudioBuffer >= (SampleIndex)(this->vs))
            this->sampleOffsetIntoNextAudioBuffer = (SampleIndex)(this->vs) - 1;
    
        if (this->sampleOffsetIntoNextAudioBuffer < 0)
            this->sampleOffsetIntoNextAudioBuffer = 0;
    }
    
    void assign_defaults()
    {
        expr_02_in1 = 0;
        expr_02_in2 = 0.01;
        expr_02_out1 = 0;
        param_01_value = 50;
        p_06_target = 0;
        loadmess_08_message = { 40 };
        dspexpr_26_in1 = 0;
        dspexpr_26_in2 = 0;
        dspexpr_26_in3 = 0.01;
        dspexpr_27_in1 = 0;
        dspexpr_27_in2 = 0;
        dspexpr_28_in1 = 0;
        dspexpr_28_in2 = 0;
        dspexpr_29_in1 = 0;
        dspexpr_29_in2 = 0;
        dspexpr_30_in1 = 0;
        dspexpr_30_in2 = 0;
        ip_06_value = 1;
        ip_06_impulse = 0;
        linetilde_10_time = 0;
        linetilde_10_keepramp = 0;
        scale_10_inlow = 0;
        scale_10_inhigh = 1;
        scale_10_outlow = 0;
        scale_10_outhigh = 0.01;
        scale_10_power = 2.5;
        scale_tilde_10_x = 0;
        scale_tilde_10_lowin = 0;
        scale_tilde_10_hiin = 1;
        scale_tilde_10_lowout = -1;
        scale_tilde_10_highout = 1;
        scale_tilde_10_pow = 1;
        p_07_target = 0;
        dspexpr_31_in1 = 0;
        dspexpr_31_in2 = 5;
        dspexpr_32_in1 = 0;
        dspexpr_32_in2 = 0;
        dspexpr_33_in1 = 0;
        dspexpr_34_in1 = 0;
        dspexpr_34_in2 = 0;
        dspexpr_35_in1 = 0;
        dspexpr_35_in2 = 0;
        dspexpr_36_in1 = 0;
        dspexpr_36_in2 = 0;
        dspexpr_37_in1 = 0;
        dspexpr_37_in2 = 0;
        ip_07_value = 1;
        ip_07_impulse = 0;
        ip_08_value = 1;
        ip_08_impulse = 0;
        dspexpr_38_in1 = 0;
        dspexpr_38_in2 = 0;
        dspexpr_38_in3 = 0;
        dspexpr_39_in1 = 0;
        dspexpr_39_in2 = 0;
        scale_tilde_11_x = 0;
        scale_tilde_11_lowin = 0;
        scale_tilde_11_hiin = 1;
        scale_tilde_11_lowout = -1;
        scale_tilde_11_highout = 1;
        scale_tilde_11_pow = 1;
        dspexpr_40_in1 = 0;
        dspexpr_40_in2 = 0;
        dspexpr_41_in1 = 0;
        dspexpr_41_in2 = 0.001;
        dspexpr_42_in1 = 0;
        dspexpr_42_in2 = 5;
        dspexpr_43_in1 = 0;
        dspexpr_43_in2 = 0;
        dspexpr_43_in3 = 0.2;
        loadmess_09_message = { 1.5 };
        dspexpr_44_in1 = 0;
        dspexpr_44_in2 = 0;
        dspexpr_44_in3 = 0;
        loadmess_10_message = { 0.2 };
        dspexpr_45_in1 = 0;
        dspexpr_45_in2 = 0;
        ip_09_value = 1;
        ip_09_impulse = 0;
        dspexpr_46_in1 = 0;
        dspexpr_46_in2 = 0.001;
        dspexpr_47_in1 = 0;
        dspexpr_47_in2 = 0;
        dspexpr_47_in3 = 0.2;
        dspexpr_48_in1 = 0;
        p_08_target = 0;
        dspexpr_49_in1 = 0;
        dspexpr_49_in2 = 0;
        dspexpr_50_in1 = 0;
        dspexpr_50_in2 = 0;
        loadmess_11_message = { 1.5 };
        scale_tilde_12_x = 0;
        scale_tilde_12_lowin = 0;
        scale_tilde_12_hiin = 0.1;
        scale_tilde_12_lowout = 0;
        scale_tilde_12_highout = 1;
        scale_tilde_12_pow = 0.5;
        slide_tilde_06_x = 0;
        slide_tilde_06_up = 0;
        slide_tilde_06_down = 0;
        dspexpr_51_in1 = 0;
        dspexpr_51_in2 = 0;
        dspexpr_51_in3 = 0.1;
        loadmess_12_message = { 0.2 };
        slide_tilde_07_x = 0;
        slide_tilde_07_up = 0;
        slide_tilde_07_down = 2000;
        loadmess_13_message = { 15 };
        mstosamps_06_ms = 0;
        mstosamps_07_ms = 0;
        loadmess_14_message = { 33 };
        maximum_tilde_01_x = 0;
        maximum_tilde_01_y = 0;
        mstosamps_08_ms = 0;
        loadmess_15_message = { 50 };
        dspexpr_52_in1 = 0;
        dspexpr_53_in1 = 0;
        dspexpr_54_in1 = 0;
        dspexpr_54_in2 = 0;
        dspexpr_55_in1 = 0;
        dspexpr_55_in2 = 0;
        dspexpr_55_in3 = 0;
        p_09_target = 0;
        p_10_target = 0;
        dspexpr_56_in1 = 0;
        dspexpr_56_in2 = 0;
        dspexpr_57_in1 = 0;
        dspexpr_57_in2 = 0;
        dspexpr_58_in1 = 0;
        dspexpr_58_in2 = 0;
        dspexpr_59_in1 = 0;
        dspexpr_59_in2 = 0;
        dspexpr_59_in3 = 0;
        dspexpr_60_in1 = 0;
        dspexpr_60_in2 = 0;
        dspexpr_61_in1 = 0;
        dspexpr_61_in2 = 0;
        p_11_target = 0;
        p_12_target = 0;
        p_13_target = 0;
        param_02_value = 0;
        p_14_target = 0;
        p_15_target = 0;
        p_16_target = 0;
        p_17_target = 0;
        expr_04_in1 = 0;
        expr_04_in2 = 0.01;
        expr_04_out1 = 0;
        param_03_value = 100;
        linetilde_11_time = 0;
        linetilde_11_keepramp = 0;
        dspexpr_62_in1 = 0;
        dspexpr_62_in2 = 0;
        dspexpr_62_in3 = 0;
        p_18_target = 0;
        param_04_value = 0;
        param_05_value = 50;
        param_06_value = 0;
        param_07_value = 50;
        dspexpr_63_in1 = 0;
        dspexpr_63_in2 = 0;
        dspexpr_63_in3 = 0;
        p_19_target = 0;
        param_08_value = 0;
        param_09_value = 0;
        p_20_target = 0;
        loadmess_16_message = { 0 };
        param_10_value = 50;
        ctlin_01_input = 0;
        ctlin_01_controller = 1;
        ctlin_01_channel = -1;
        expr_03_in1 = 0;
        expr_03_in2 = 0.007874015748;
        expr_03_out1 = 0;
        ctlin_02_input = 0;
        ctlin_02_controller = 1;
        ctlin_02_channel = -1;
        expr_05_in1 = 0;
        expr_05_in2 = 0.007874015748;
        expr_05_out1 = 0;
        ctlin_03_input = 0;
        ctlin_03_controller = 1;
        ctlin_03_channel = -1;
        expr_06_in1 = 0;
        expr_06_in2 = 0.007874015748;
        expr_06_out1 = 0;
        _currentTime = 0;
        audioProcessSampleCount = 0;
        sampleOffsetIntoNextAudioBuffer = 0;
        zeroBuffer = nullptr;
        dummyBuffer = nullptr;
        signals[0] = nullptr;
        signals[1] = nullptr;
        signals[2] = nullptr;
        signals[3] = nullptr;
        signals[4] = nullptr;
        signals[5] = nullptr;
        signals[6] = nullptr;
        signals[7] = nullptr;
        signals[8] = nullptr;
        signals[9] = nullptr;
        signals[10] = nullptr;
        signals[11] = nullptr;
        signals[12] = nullptr;
        signals[13] = nullptr;
        signals[14] = nullptr;
        signals[15] = nullptr;
        didAllocateSignals = 0;
        vs = 0;
        maxvs = 0;
        sr = 44100;
        invsr = 0.00002267573696;
        param_01_lastValue = 0;
        ip_06_lastIndex = 0;
        ip_06_lastValue = 0;
        ip_06_resetCount = 0;
        ip_06_sigbuf = nullptr;
        ip_06_setupDone = false;
        linetilde_10_currentValue = 10;
        ip_07_lastIndex = 0;
        ip_07_lastValue = 0;
        ip_07_resetCount = 0;
        ip_07_sigbuf = nullptr;
        ip_07_setupDone = false;
        ip_08_lastIndex = 0;
        ip_08_lastValue = 0;
        ip_08_resetCount = 0;
        ip_08_sigbuf = nullptr;
        ip_08_setupDone = false;
        ip_09_lastIndex = 0;
        ip_09_lastValue = 0;
        ip_09_resetCount = 0;
        ip_09_sigbuf = nullptr;
        ip_09_setupDone = false;
        slide_tilde_06_prev = 0;
        slide_tilde_07_prev = 0;
        param_02_lastValue = 0;
        param_03_lastValue = 0;
        linetilde_11_currentValue = 10;
        param_04_lastValue = 0;
        param_05_lastValue = 0;
        param_06_lastValue = 0;
        param_07_lastValue = 0;
        param_08_lastValue = 0;
        param_09_lastValue = 0;
        param_10_lastValue = 0;
        ctlin_01_status = 0;
        ctlin_01_byte1 = -1;
        ctlin_01_inchan = 0;
        ctlin_02_status = 0;
        ctlin_02_byte1 = -1;
        ctlin_02_inchan = 0;
        ctlin_03_status = 0;
        ctlin_03_byte1 = -1;
        ctlin_03_inchan = 0;
        stackprotect_count = 0;
        _voiceIndex = 0;
        _noteNumber = 0;
        isMuted = 1;
        parameterOffset = 0;
    }
    
    // member variables
    
        number expr_02_in1;
        number expr_02_in2;
        number expr_02_out1;
        number param_01_value;
        number p_06_target;
        list loadmess_08_message;
        number dspexpr_26_in1;
        number dspexpr_26_in2;
        number dspexpr_26_in3;
        number dspexpr_27_in1;
        number dspexpr_27_in2;
        number dspexpr_28_in1;
        number dspexpr_28_in2;
        number dspexpr_29_in1;
        number dspexpr_29_in2;
        number dspexpr_30_in1;
        number dspexpr_30_in2;
        number ip_06_value;
        number ip_06_impulse;
        list linetilde_10_segments;
        number linetilde_10_time;
        number linetilde_10_keepramp;
        list scale_10_input;
        number scale_10_inlow;
        number scale_10_inhigh;
        number scale_10_outlow;
        number scale_10_outhigh;
        number scale_10_power;
        list scale_10_out;
        number scale_tilde_10_x;
        number scale_tilde_10_lowin;
        number scale_tilde_10_hiin;
        number scale_tilde_10_lowout;
        number scale_tilde_10_highout;
        number scale_tilde_10_pow;
        number p_07_target;
        number dspexpr_31_in1;
        number dspexpr_31_in2;
        number dspexpr_32_in1;
        number dspexpr_32_in2;
        number dspexpr_33_in1;
        number dspexpr_34_in1;
        number dspexpr_34_in2;
        number dspexpr_35_in1;
        number dspexpr_35_in2;
        number dspexpr_36_in1;
        number dspexpr_36_in2;
        number dspexpr_37_in1;
        number dspexpr_37_in2;
        number ip_07_value;
        number ip_07_impulse;
        number ip_08_value;
        number ip_08_impulse;
        number dspexpr_38_in1;
        number dspexpr_38_in2;
        number dspexpr_38_in3;
        number dspexpr_39_in1;
        number dspexpr_39_in2;
        number scale_tilde_11_x;
        number scale_tilde_11_lowin;
        number scale_tilde_11_hiin;
        number scale_tilde_11_lowout;
        number scale_tilde_11_highout;
        number scale_tilde_11_pow;
        number dspexpr_40_in1;
        number dspexpr_40_in2;
        number dspexpr_41_in1;
        number dspexpr_41_in2;
        number dspexpr_42_in1;
        number dspexpr_42_in2;
        number dspexpr_43_in1;
        number dspexpr_43_in2;
        number dspexpr_43_in3;
        list loadmess_09_message;
        number dspexpr_44_in1;
        number dspexpr_44_in2;
        number dspexpr_44_in3;
        list loadmess_10_message;
        number dspexpr_45_in1;
        number dspexpr_45_in2;
        number ip_09_value;
        number ip_09_impulse;
        number dspexpr_46_in1;
        number dspexpr_46_in2;
        number dspexpr_47_in1;
        number dspexpr_47_in2;
        number dspexpr_47_in3;
        number dspexpr_48_in1;
        number p_08_target;
        number dspexpr_49_in1;
        number dspexpr_49_in2;
        number dspexpr_50_in1;
        number dspexpr_50_in2;
        list loadmess_11_message;
        number scale_tilde_12_x;
        number scale_tilde_12_lowin;
        number scale_tilde_12_hiin;
        number scale_tilde_12_lowout;
        number scale_tilde_12_highout;
        number scale_tilde_12_pow;
        number slide_tilde_06_x;
        number slide_tilde_06_up;
        number slide_tilde_06_down;
        number dspexpr_51_in1;
        number dspexpr_51_in2;
        number dspexpr_51_in3;
        list loadmess_12_message;
        number slide_tilde_07_x;
        number slide_tilde_07_up;
        number slide_tilde_07_down;
        list loadmess_13_message;
        number mstosamps_06_ms;
        number mstosamps_07_ms;
        list loadmess_14_message;
        number maximum_tilde_01_x;
        number maximum_tilde_01_y;
        number mstosamps_08_ms;
        list loadmess_15_message;
        number dspexpr_52_in1;
        number dspexpr_53_in1;
        number dspexpr_54_in1;
        number dspexpr_54_in2;
        number dspexpr_55_in1;
        number dspexpr_55_in2;
        number dspexpr_55_in3;
        number p_09_target;
        number p_10_target;
        number dspexpr_56_in1;
        number dspexpr_56_in2;
        number dspexpr_57_in1;
        number dspexpr_57_in2;
        number dspexpr_58_in1;
        number dspexpr_58_in2;
        number dspexpr_59_in1;
        number dspexpr_59_in2;
        number dspexpr_59_in3;
        number dspexpr_60_in1;
        number dspexpr_60_in2;
        number dspexpr_61_in1;
        number dspexpr_61_in2;
        number p_11_target;
        number p_12_target;
        number p_13_target;
        number param_02_value;
        number p_14_target;
        number p_15_target;
        number p_16_target;
        number p_17_target;
        number expr_04_in1;
        number expr_04_in2;
        number expr_04_out1;
        number param_03_value;
        list linetilde_11_segments;
        number linetilde_11_time;
        number linetilde_11_keepramp;
        number dspexpr_62_in1;
        number dspexpr_62_in2;
        number dspexpr_62_in3;
        number p_18_target;
        number param_04_value;
        number param_05_value;
        number param_06_value;
        number param_07_value;
        number dspexpr_63_in1;
        number dspexpr_63_in2;
        number dspexpr_63_in3;
        number p_19_target;
        number param_08_value;
        number param_09_value;
        number p_20_target;
        list loadmess_16_message;
        number param_10_value;
        number ctlin_01_input;
        number ctlin_01_controller;
        number ctlin_01_channel;
        number expr_03_in1;
        number expr_03_in2;
        number expr_03_out1;
        number ctlin_02_input;
        number ctlin_02_controller;
        number ctlin_02_channel;
        number expr_05_in1;
        number expr_05_in2;
        number expr_05_out1;
        number ctlin_03_input;
        number ctlin_03_controller;
        number ctlin_03_channel;
        number expr_06_in1;
        number expr_06_in2;
        number expr_06_out1;
        MillisecondTime _currentTime;
        UInt64 audioProcessSampleCount;
        SampleIndex sampleOffsetIntoNextAudioBuffer;
        signal zeroBuffer;
        signal dummyBuffer;
        SampleValue * signals[16];
        bool didAllocateSignals;
        Index vs;
        Index maxvs;
        number sr;
        number invsr;
        number param_01_lastValue;
        SampleIndex ip_06_lastIndex;
        number ip_06_lastValue;
        SampleIndex ip_06_resetCount;
        signal ip_06_sigbuf;
        bool ip_06_setupDone;
        list linetilde_10_activeRamps;
        number linetilde_10_currentValue;
        SampleIndex ip_07_lastIndex;
        number ip_07_lastValue;
        SampleIndex ip_07_resetCount;
        signal ip_07_sigbuf;
        bool ip_07_setupDone;
        SampleIndex ip_08_lastIndex;
        number ip_08_lastValue;
        SampleIndex ip_08_resetCount;
        signal ip_08_sigbuf;
        bool ip_08_setupDone;
        UInt noise_tilde_11_state[4] = { };
        SampleIndex ip_09_lastIndex;
        number ip_09_lastValue;
        SampleIndex ip_09_resetCount;
        signal ip_09_sigbuf;
        bool ip_09_setupDone;
        UInt noise_tilde_12_state[4] = { };
        number slide_tilde_06_prev;
        number slide_tilde_07_prev;
        number param_02_lastValue;
        number param_03_lastValue;
        list linetilde_11_activeRamps;
        number linetilde_11_currentValue;
        number param_04_lastValue;
        number param_05_lastValue;
        number param_06_lastValue;
        number param_07_lastValue;
        number param_08_lastValue;
        number param_09_lastValue;
        number param_10_lastValue;
        int ctlin_01_status;
        int ctlin_01_byte1;
        int ctlin_01_inchan;
        int ctlin_02_status;
        int ctlin_02_byte1;
        int ctlin_02_inchan;
        int ctlin_03_status;
        int ctlin_03_byte1;
        int ctlin_03_inchan;
        number stackprotect_count;
        Index _voiceIndex;
        Int _noteNumber;
        Index isMuted;
        ParameterIndex parameterOffset;
        RNBOSubpatcher_640* p_06;
        RNBOSubpatcher_641* p_07;
        RNBOSubpatcher_642* p_08;
        RNBOSubpatcher_643* p_09;
        RNBOSubpatcher_644* p_10;
        RNBOSubpatcher_645* p_11;
        RNBOSubpatcher_646* p_12;
        RNBOSubpatcher_647* p_13;
        RNBOSubpatcher_648* p_14;
        RNBOSubpatcher_649* p_15;
        RNBOSubpatcher_650* p_16;
        RNBOSubpatcher_651* p_17;
        RNBOSubpatcher_652* p_18;
        RNBOSubpatcher_653* p_19;
        RNBOSubpatcher_654* p_20;
    
};

LoFiDrifter()
{
}

~LoFiDrifter()
{
    delete this->p_21;
}

LoFiDrifter* getTopLevelPatcher() {
    return this;
}

void cancelClockEvents()
{
}

template <typename T> void listquicksort(T& arr, T& sortindices, Int l, Int h, bool ascending) {
    if (l < h) {
        Int p = (Int)(this->listpartition(arr, sortindices, l, h, ascending));
        this->listquicksort(arr, sortindices, l, p - 1, ascending);
        this->listquicksort(arr, sortindices, p + 1, h, ascending);
    }
}

template <typename T> Int listpartition(T& arr, T& sortindices, Int l, Int h, bool ascending) {
    number x = arr[(Index)h];
    Int i = (Int)(l - 1);

    for (Int j = (Int)(l); j <= h - 1; j++) {
        bool asc = (bool)((bool)(ascending) && arr[(Index)j] <= x);
        bool desc = (bool)((bool)(!(bool)(ascending)) && arr[(Index)j] >= x);

        if ((bool)(asc) || (bool)(desc)) {
            i++;
            this->listswapelements(arr, i, j);
            this->listswapelements(sortindices, i, j);
        }
    }

    i++;
    this->listswapelements(arr, i, h);
    this->listswapelements(sortindices, i, h);
    return i;
}

template <typename T> void listswapelements(T& arr, Int a, Int b) {
    auto tmp = arr[(Index)a];
    arr[(Index)a] = arr[(Index)b];
    arr[(Index)b] = tmp;
}

number mstosamps(MillisecondTime ms) {
    return ms * this->sr * 0.001;
}

number maximum(number x, number y) {
    return (x < y ? y : x);
}

MillisecondTime sampstoms(number samps) {
    return samps * 1000 / this->sr;
}

Index getNumMidiInputPorts() const {
    return 1;
}

void processMidiEvent(MillisecondTime time, int port, ConstByteArray data, Index length) {
    this->updateTime(time);
    this->p_21_midihandler(data[0] & 240, (data[0] & 15) + 1, port, data, length);
}

Index getNumMidiOutputPorts() const {
    return 0;
}

void process(
    const SampleValue * const* inputs,
    Index numInputs,
    SampleValue * const* outputs,
    Index numOutputs,
    Index n
) {
    this->vs = n;
    this->updateTime(this->getEngine()->getCurrentTime());
    SampleValue * out1 = (numOutputs >= 1 && outputs[0] ? outputs[0] : this->dummyBuffer);
    SampleValue * out2 = (numOutputs >= 2 && outputs[1] ? outputs[1] : this->dummyBuffer);
    SampleValue * out3 = (numOutputs >= 3 && outputs[2] ? outputs[2] : this->dummyBuffer);
    SampleValue * out4 = (numOutputs >= 4 && outputs[3] ? outputs[3] : this->dummyBuffer);
    const SampleValue * in1 = (numInputs >= 1 && inputs[0] ? inputs[0] : this->zeroBuffer);
    const SampleValue * in2 = (numInputs >= 2 && inputs[1] ? inputs[1] : this->zeroBuffer);
    this->p_21_perform(in1, in2, out1, out2, out3, out4, n);
    this->stackprotect_perform(n);
    this->globaltransport_advance();
    this->audioProcessSampleCount += this->vs;
}

void prepareToProcess(number sampleRate, Index maxBlockSize, bool force) {
    if (this->maxvs < maxBlockSize || !this->didAllocateSignals) {
        this->globaltransport_tempo = resizeSignal(this->globaltransport_tempo, this->maxvs, maxBlockSize);
        this->globaltransport_state = resizeSignal(this->globaltransport_state, this->maxvs, maxBlockSize);
        this->zeroBuffer = resizeSignal(this->zeroBuffer, this->maxvs, maxBlockSize);
        this->dummyBuffer = resizeSignal(this->dummyBuffer, this->maxvs, maxBlockSize);
        this->didAllocateSignals = true;
    }

    const bool sampleRateChanged = sampleRate != this->sr;
    const bool maxvsChanged = maxBlockSize != this->maxvs;
    const bool forceDSPSetup = sampleRateChanged || maxvsChanged || force;

    if (sampleRateChanged || maxvsChanged) {
        this->vs = maxBlockSize;
        this->maxvs = maxBlockSize;
        this->sr = sampleRate;
        this->invsr = 1 / sampleRate;
    }

    this->globaltransport_dspsetup(forceDSPSetup);
    this->p_21->prepareToProcess(sampleRate, maxBlockSize, force);

    if (sampleRateChanged)
        this->onSampleRateChanged(sampleRate);
}

void setProbingTarget(MessageTag id) {
    switch (id) {
    default:
        {
        this->setProbingIndex(-1);
        break;
        }
    }
}

void setProbingIndex(ProbingIndex ) {}

Index getProbingChannels(MessageTag outletId) const {
    RNBO_UNUSED(outletId);
    return 0;
}

DataRef* getDataRef(DataRefIndex index)  {
    switch (index) {
    case 0:
        {
        return addressOf(this->RNBODefaultSinus);
        break;
        }
    default:
        {
        return nullptr;
        }
    }
}

DataRefIndex getNumDataRefs() const {
    return 1;
}

void fillRNBODefaultSinus(DataRef& ref) {
    Float64BufferRef buffer;
    buffer = new Float64Buffer(ref);
    number bufsize = buffer->getSize();

    for (Index i = 0; i < bufsize; i++) {
        buffer[i] = rnbo_cos(i * 3.14159265358979323846 * 2. / bufsize);
    }
}

void fillDataRef(DataRefIndex index, DataRef& ref) {
    switch (index) {
    case 0:
        {
        this->fillRNBODefaultSinus(ref);
        break;
        }
    }
}

void processDataViewUpdate(DataRefIndex index, MillisecondTime time) {
    this->p_21->processDataViewUpdate(index, time);
}

void initialize() {
    this->RNBODefaultSinus = initDataRef("RNBODefaultSinus", true, nullptr, "buffer~");
    this->assign_defaults();
    this->setState();
    this->RNBODefaultSinus->setIndex(0);
    this->initializeObjects();
    this->allocateDataRefs();
    this->startup();
}

Index getIsMuted()  {
    return this->isMuted;
}

void setIsMuted(Index v)  {
    this->isMuted = v;
}

void onSampleRateChanged(double ) {}

void processTempoEvent(MillisecondTime time, Tempo tempo) {
    this->updateTime(time);

    if (this->globaltransport_setTempo(this->_currentTime, tempo, false)) {
        this->p_21->processTempoEvent(time, tempo);
    }
}

void processTransportEvent(MillisecondTime time, TransportState state) {
    this->updateTime(time);

    if (this->globaltransport_setState(this->_currentTime, state, false)) {
        this->p_21->processTransportEvent(time, state);
    }
}

void processBeatTimeEvent(MillisecondTime time, BeatTime beattime) {
    this->updateTime(time);

    if (this->globaltransport_setBeatTime(this->_currentTime, beattime, false)) {
        this->p_21->processBeatTimeEvent(time, beattime);
    }
}

void processTimeSignatureEvent(MillisecondTime time, int numerator, int denominator) {
    this->updateTime(time);

    if (this->globaltransport_setTimeSignature(this->_currentTime, numerator, denominator, false)) {
        this->p_21->processTimeSignatureEvent(time, numerator, denominator);
    }
}

void processBBUEvent(MillisecondTime time, number bars, number beats, number units) {
    this->updateTime(time);

    if (this->globaltransport_setBBU(this->_currentTime, bars, beats, units, false)) {
        this->p_21->processBBUEvent(time, bars, beats, units);
    }
}

Index getPatcherSerial() const {
    return 0;
}

void getState(PatcherStateInterface& ) {}

void setState() {
    this->p_21 = new RNBOSubpatcher_655();
    this->p_21->setEngineAndPatcher(this->getEngine(), this);
    this->p_21->initialize();
    this->p_21->setParameterOffset(this->getParameterOffset(this->p_21));
}

void getPreset(PatcherStateInterface& preset) {
    preset["__presetid"] = "rnbo";
    this->p_21->getPreset(getSubState(getSubState(preset, "__sps"), "drifter"));
}

void setPreset(MillisecondTime time, PatcherStateInterface& preset) {
    this->updateTime(time);

    this->p_21->param_05_setPresetValue(
        getSubState(getSubState(getSubState(preset, "__sps"), "drifter"), "ripple")
    );

    this->p_21->param_04_setPresetValue(
        getSubState(getSubState(getSubState(preset, "__sps"), "drifter"), "rippleWidth")
    );

    this->p_21->param_02_setPresetValue(
        getSubState(getSubState(getSubState(preset, "__sps"), "drifter"), "rippleMode")
    );

    this->p_21->param_10_setPresetValue(getSubState(getSubState(getSubState(preset, "__sps"), "drifter"), "drift"));

    this->p_21->param_08_setPresetValue(
        getSubState(getSubState(getSubState(preset, "__sps"), "drifter"), "driftWidth")
    );

    this->p_21->param_09_setPresetValue(
        getSubState(getSubState(getSubState(preset, "__sps"), "drifter"), "driftMode")
    );

    this->p_21->param_07_setPresetValue(
        getSubState(getSubState(getSubState(preset, "__sps"), "drifter"), "dropout")
    );

    this->p_21->param_06_setPresetValue(
        getSubState(getSubState(getSubState(preset, "__sps"), "drifter"), "dropoutMode")
    );

    this->p_21->param_01_setPresetValue(getSubState(getSubState(getSubState(preset, "__sps"), "drifter"), "hiss"));
    this->p_21->param_03_setPresetValue(getSubState(getSubState(getSubState(preset, "__sps"), "drifter"), "mix"));
}

void setParameterValue(ParameterIndex index, ParameterValue v, MillisecondTime time) {
    RNBO_UNUSED(v);
    this->updateTime(time);

    switch (index) {
    default:
        {
        index -= 0;

        if (index < this->p_21->getNumParameters())
            this->p_21->setParameterValue(index, v, time);

        break;
        }
    }
}

void processParameterEvent(ParameterIndex index, ParameterValue value, MillisecondTime time) {
    this->setParameterValue(index, value, time);
}

void processParameterBangEvent(ParameterIndex index, MillisecondTime time) {
    this->setParameterValue(index, this->getParameterValue(index), time);
}

void processNormalizedParameterEvent(ParameterIndex index, ParameterValue value, MillisecondTime time) {
    this->setParameterValueNormalized(index, value, time);
}

ParameterValue getParameterValue(ParameterIndex index)  {
    switch (index) {
    default:
        {
        index -= 0;

        if (index < this->p_21->getNumParameters())
            return this->p_21->getParameterValue(index);

        return 0;
        }
    }
}

ParameterIndex getNumSignalInParameters() const {
    return 0;
}

ParameterIndex getNumSignalOutParameters() const {
    return 0;
}

ParameterIndex getNumParameters() const {
    return 0 + this->p_21->getNumParameters();
}

ConstCharPointer getParameterName(ParameterIndex index) const {
    switch (index) {
    default:
        {
        index -= 0;

        if (index < this->p_21->getNumParameters())
            return this->p_21->getParameterName(index);

        return "bogus";
        }
    }
}

ConstCharPointer getParameterId(ParameterIndex index) const {
    switch (index) {
    default:
        {
        index -= 0;

        if (index < this->p_21->getNumParameters())
            return this->p_21->getParameterId(index);

        return "bogus";
        }
    }
}

void getParameterInfo(ParameterIndex index, ParameterInfo * info) const {
    {
        switch (index) {
        default:
            {
            index -= 0;

            if (index < this->p_21->getNumParameters())
                this->p_21->getParameterInfo(index, info);

            break;
            }
        }
    }
}

void sendParameter(ParameterIndex index, bool ignoreValue) {
    this->getEngine()->notifyParameterValueChanged(index, (ignoreValue ? 0 : this->getParameterValue(index)), ignoreValue);
}

ParameterIndex getParameterOffset(BaseInterface* subpatcher) const {
    if (subpatcher == this->p_21)
        return 0;

    return 0;
}

ParameterValue applyStepsToNormalizedParameterValue(ParameterValue normalizedValue, int steps) const {
    if (steps == 1) {
        if (normalizedValue > 0) {
            normalizedValue = 1.;
        }
    } else {
        ParameterValue oneStep = (number)1. / (steps - 1);
        ParameterValue numberOfSteps = rnbo_fround(normalizedValue / oneStep * 1 / (number)1) * (number)1;
        normalizedValue = numberOfSteps * oneStep;
    }

    return normalizedValue;
}

ParameterValue convertToNormalizedParameterValue(ParameterIndex index, ParameterValue value) const {
    switch (index) {
    default:
        {
        index -= 0;

        if (index < this->p_21->getNumParameters())
            return this->p_21->convertToNormalizedParameterValue(index, value);

        return value;
        }
    }
}

ParameterValue convertFromNormalizedParameterValue(ParameterIndex index, ParameterValue value) const {
    value = (value < 0 ? 0 : (value > 1 ? 1 : value));

    switch (index) {
    default:
        {
        index -= 0;

        if (index < this->p_21->getNumParameters())
            return this->p_21->convertFromNormalizedParameterValue(index, value);

        return value;
        }
    }
}

ParameterValue constrainParameterValue(ParameterIndex index, ParameterValue value) const {
    switch (index) {
    default:
        {
        index -= 0;

        if (index < this->p_21->getNumParameters())
            return this->p_21->constrainParameterValue(index, value);

        return value;
        }
    }
}

void scheduleParamInit(ParameterIndex index, Index order) {
    this->paramInitIndices->push(index);
    this->paramInitOrder->push(order);
}

void processParamInitEvents() {
    this->listquicksort(
        this->paramInitOrder,
        this->paramInitIndices,
        0,
        (int)(this->paramInitOrder->length - 1),
        true
    );

    for (Index i = 0; i < this->paramInitOrder->length; i++) {
        this->getEngine()->scheduleParameterBang(this->paramInitIndices[i], 0);
    }
}

void processClockEvent(MillisecondTime , ClockId , bool , ParameterValue ) {}

void processOutletAtCurrentTime(EngineLink* , OutletIndex , ParameterValue ) {}

void processOutletEvent(
    EngineLink* sender,
    OutletIndex index,
    ParameterValue value,
    MillisecondTime time
) {
    this->updateTime(time);
    this->processOutletAtCurrentTime(sender, index, value);
}

void processNumMessage(MessageTag tag, MessageTag objectId, MillisecondTime time, number payload) {
    RNBO_UNUSED(objectId);
    this->updateTime(time);
    this->p_21->processNumMessage(tag, objectId, time, payload);
}

void processListMessage(
    MessageTag tag,
    MessageTag objectId,
    MillisecondTime time,
    const list& payload
) {
    RNBO_UNUSED(objectId);
    this->updateTime(time);
    this->p_21->processListMessage(tag, objectId, time, payload);
}

void processBangMessage(MessageTag tag, MessageTag objectId, MillisecondTime time) {
    RNBO_UNUSED(objectId);
    this->updateTime(time);
    this->p_21->processBangMessage(tag, objectId, time);
}

MessageTagInfo resolveTag(MessageTag tag) const {
    switch (tag) {

    }

    auto subpatchResult_0 = this->p_21->resolveTag(tag);

    if (subpatchResult_0)
        return subpatchResult_0;

    return "";
}

MessageIndex getNumMessages() const {
    return 0;
}

const MessageInfo& getMessageInfo(MessageIndex index) const {
    switch (index) {

    }

    return NullMessageInfo;
}

protected:

number msToSamps(MillisecondTime ms, number sampleRate) {
    return ms * sampleRate * 0.001;
}

MillisecondTime sampsToMs(SampleIndex samps) {
    return samps * (this->invsr * 1000);
}

Index getMaxBlockSize() const {
    return this->maxvs;
}

number getSampleRate() const {
    return this->sr;
}

bool hasFixedVectorSize() const {
    return false;
}

Index getNumInputChannels() const {
    return 2;
}

Index getNumOutputChannels() const {
    return 4;
}

void allocateDataRefs() {
    this->p_21->allocateDataRefs();

    if (this->RNBODefaultSinus->hasRequestedSize()) {
        if (this->RNBODefaultSinus->wantsFill())
            this->fillRNBODefaultSinus(this->RNBODefaultSinus);

        this->getEngine()->sendDataRefUpdated(0);
    }
}

void initializeObjects() {
    this->p_21->initializeObjects();
}

void sendOutlet(OutletIndex index, ParameterValue value) {
    this->getEngine()->sendOutlet(this, index, value);
}

void startup() {
    this->updateTime(this->getEngine()->getCurrentTime());
    this->p_21->startup();
    this->processParamInitEvents();
}

void p_21_midihandler(int status, int channel, int port, ConstByteArray data, Index length) {
    RNBO_UNUSED(port);
    RNBO_UNUSED(channel);
    RNBO_UNUSED(status);
    this->p_21->processMidiEvent(_currentTime, 0, data, length);
}

void p_21_perform(
    const SampleValue * in1,
    const SampleValue * in2,
    SampleValue * out1,
    SampleValue * out2,
    SampleValue * out3,
    SampleValue * out4,
    Index n
) {
    // subpatcher: drifter
    ConstSampleArray<2> ins = {in1, in2};

    SampleArray<4> outs = {out1, out2, out3, out4};
    this->p_21->process(ins, 2, outs, 4, n);
}

void stackprotect_perform(Index n) {
    RNBO_UNUSED(n);
    auto __stackprotect_count = this->stackprotect_count;
    __stackprotect_count = 0;
    this->stackprotect_count = __stackprotect_count;
}

Index globaltransport_getSampleOffset(MillisecondTime time) {
    return this->mstosamps(this->maximum(0, time - this->getEngine()->getCurrentTime()));
}

number globaltransport_getTempoAtSample(SampleIndex sampleOffset) {
    return (sampleOffset >= 0 && sampleOffset < this->vs ? this->globaltransport_tempo[(Index)sampleOffset] : this->globaltransport_lastTempo);
}

number globaltransport_getStateAtSample(SampleIndex sampleOffset) {
    return (sampleOffset >= 0 && sampleOffset < this->vs ? this->globaltransport_state[(Index)sampleOffset] : this->globaltransport_lastState);
}

number globaltransport_getState(MillisecondTime time) {
    return this->globaltransport_getStateAtSample(this->globaltransport_getSampleOffset(time));
}

number globaltransport_getTempo(MillisecondTime time) {
    return this->globaltransport_getTempoAtSample(this->globaltransport_getSampleOffset(time));
}

number globaltransport_getBeatTime(MillisecondTime time) {
    number i = 2;

    while (i < this->globaltransport_beatTimeChanges->length && this->globaltransport_beatTimeChanges[(Index)(i + 1)] <= time) {
        i += 2;
    }

    i -= 2;
    number beatTimeBase = this->globaltransport_beatTimeChanges[(Index)i];

    if (this->globaltransport_getState(time) == 0)
        return beatTimeBase;

    number beatTimeBaseMsTime = this->globaltransport_beatTimeChanges[(Index)(i + 1)];
    number diff = time - beatTimeBaseMsTime;
    number diffInBeats = diff * this->globaltransport_getTempo(time) * 0.008 / (number)480;
    return beatTimeBase + diffInBeats;
}

bool globaltransport_setTempo(MillisecondTime time, number tempo, bool notify) {
    if ((bool)(notify)) {
        this->processTempoEvent(time, tempo);
        this->globaltransport_notify = true;
    } else {
        Index offset = (Index)(this->globaltransport_getSampleOffset(time));

        if (this->globaltransport_getTempoAtSample((SampleIndex)(offset)) != tempo) {
            this->globaltransport_beatTimeChanges->push(this->globaltransport_getBeatTime(time));
            this->globaltransport_beatTimeChanges->push(time);
            fillSignal(this->globaltransport_tempo, this->vs, tempo, offset);
            this->globaltransport_lastTempo = tempo;
            this->globaltransport_tempoNeedsReset = true;
            return true;
        }
    }

    return false;
}

bool globaltransport_setState(MillisecondTime time, number state, bool notify) {
    if ((bool)(notify)) {
        this->processTransportEvent(time, TransportState(state));
        this->globaltransport_notify = true;
    } else {
        Index offset = (Index)(this->globaltransport_getSampleOffset(time));

        if (this->globaltransport_getStateAtSample(offset) != state) {
            this->globaltransport_beatTimeChanges->push(this->globaltransport_getBeatTime(time));
            this->globaltransport_beatTimeChanges->push(time);
            fillSignal(this->globaltransport_state, this->vs, state, offset);
            this->globaltransport_lastState = TransportState(state);
            this->globaltransport_stateNeedsReset = true;
            return true;
        }
    }

    return false;
}

bool globaltransport_setBeatTime(MillisecondTime time, number beattime, bool notify) {
    if ((bool)(notify)) {
        this->processBeatTimeEvent(time, beattime);
        this->globaltransport_notify = true;
        return false;
    } else {
        bool beatTimeHasChanged = false;
        float oldBeatTime = (float)(this->globaltransport_getBeatTime(time));
        float newBeatTime = (float)(beattime);

        if (oldBeatTime != newBeatTime) {
            beatTimeHasChanged = true;
        }

        this->globaltransport_beatTimeChanges->push(beattime);
        this->globaltransport_beatTimeChanges->push(time);
        return beatTimeHasChanged;
    }
}

number globaltransport_getBeatTimeAtSample(SampleIndex sampleOffset) {
    auto msOffset = this->sampstoms(sampleOffset);
    return this->globaltransport_getBeatTime(this->getEngine()->getCurrentTime() + msOffset);
}

array<number, 2> globaltransport_getTimeSignature(MillisecondTime time) {
    number i = 3;

    while (i < this->globaltransport_timeSignatureChanges->length && this->globaltransport_timeSignatureChanges[(Index)(i + 2)] <= time) {
        i += 3;
    }

    i -= 3;

    return {
        this->globaltransport_timeSignatureChanges[(Index)i],
        this->globaltransport_timeSignatureChanges[(Index)(i + 1)]
    };
}

array<number, 2> globaltransport_getTimeSignatureAtSample(SampleIndex sampleOffset) {
    MillisecondTime msOffset = (MillisecondTime)(this->sampstoms(sampleOffset));
    return this->globaltransport_getTimeSignature(this->getEngine()->getCurrentTime() + msOffset);
}

void globaltransport_setBBUBase(
    MillisecondTime time,
    number numerator,
    number denominator,
    number bars,
    number beats,
    number units
) {
    number beatsInQuarterNotes = this->globaltransport_getBeatTime(time);
    bars--;
    beats--;
    number beatsIncCurrenttDenom = beatsInQuarterNotes * (denominator * 0.25);
    number beatLength = (number)4 / denominator;
    number beatLengthInUnits = beatLength * 480;

    while (units > beatLengthInUnits) {
        units -= beatLengthInUnits;
        beats++;
    }

    number targetBeatTime = bars * numerator + beats + units / beatLengthInUnits;
    this->globaltransport_bbuBase = targetBeatTime - beatsIncCurrenttDenom;
}

array<number, 3> globaltransport_getBBU(MillisecondTime time) {
    array<number, 2> currentSig = this->globaltransport_getTimeSignature(time);
    number numerator = currentSig[0];
    number denominator = currentSig[1];
    number beatsInQuarterNotes = this->globaltransport_getBeatTime(time);
    number beatsIncCurrenttDenom = beatsInQuarterNotes * (denominator * 0.25);
    number beatLength = (number)4 / denominator;
    number beatLengthInUnits = beatLength * 480;
    number targetBeatTime = beatsIncCurrenttDenom + this->globaltransport_bbuBase;
    number currentBars = 0;
    number currentBeats = 0;
    number currentUnits = 0;

    if (targetBeatTime >= 0) {
        currentBars = trunc(targetBeatTime / numerator);
        targetBeatTime -= currentBars * numerator;
        currentBeats = trunc(targetBeatTime);
        targetBeatTime -= currentBeats;
        currentUnits = targetBeatTime * beatLengthInUnits;
    } else {
        currentBars = trunc(targetBeatTime / numerator);
        targetBeatTime -= currentBars * numerator;

        if (targetBeatTime != 0) {
            currentBars -= 1;
            currentBeats = trunc(targetBeatTime);
            targetBeatTime -= currentBeats;
            currentBeats = numerator + currentBeats;
            currentUnits = targetBeatTime * beatLengthInUnits;

            if (currentUnits != 0) {
                currentUnits = beatLengthInUnits + currentUnits;
                currentBeats -= 1;
            }
        }
    }

    return {currentBars + 1, currentBeats + 1, currentUnits};
}

bool globaltransport_setTimeSignature(MillisecondTime time, number numerator, number denominator, bool notify) {
    if ((bool)(notify)) {
        this->processTimeSignatureEvent(time, (int)(numerator), (int)(denominator));
        this->globaltransport_notify = true;
    } else {
        array<number, 2> currentSig = this->globaltransport_getTimeSignature(time);

        if (currentSig[0] != numerator || currentSig[1] != denominator) {
            array<number, 3> bbu = this->globaltransport_getBBU(time);
            this->globaltransport_setBBUBase(time, numerator, denominator, bbu[0], bbu[1], bbu[2]);
            this->globaltransport_timeSignatureChanges->push(numerator);
            this->globaltransport_timeSignatureChanges->push(denominator);
            this->globaltransport_timeSignatureChanges->push(time);
            return true;
        }
    }

    return false;
}

array<number, 3> globaltransport_getBBUAtSample(SampleIndex sampleOffset) {
    auto msOffset = this->sampstoms(sampleOffset);
    return this->globaltransport_getBBU(this->getEngine()->getCurrentTime() + msOffset);
}

bool globaltransport_setBBU(MillisecondTime time, number bars, number beats, number units, bool notify) {
    RNBO_UNUSED(notify);
    array<number, 2> sig = this->globaltransport_getTimeSignature(time);
    number numerator = sig[0];
    number denominator = sig[1];
    this->globaltransport_setBBUBase(time, numerator, denominator, bars, beats, units);
    return true;
}

void globaltransport_advance() {
    if ((bool)(this->globaltransport_tempoNeedsReset)) {
        fillSignal(this->globaltransport_tempo, this->vs, this->globaltransport_lastTempo);
        this->globaltransport_tempoNeedsReset = false;

        if ((bool)(this->globaltransport_notify)) {
            this->getEngine()->sendTempoEvent(this->globaltransport_lastTempo);
        }
    }

    if ((bool)(this->globaltransport_stateNeedsReset)) {
        fillSignal(this->globaltransport_state, this->vs, this->globaltransport_lastState);
        this->globaltransport_stateNeedsReset = false;

        if ((bool)(this->globaltransport_notify)) {
            this->getEngine()->sendTransportEvent(TransportState(this->globaltransport_lastState));
        }
    }

    if (this->globaltransport_beatTimeChanges->length > 2) {
        this->globaltransport_beatTimeChanges[0] = this->globaltransport_beatTimeChanges[(Index)(this->globaltransport_beatTimeChanges->length - 2)];
        this->globaltransport_beatTimeChanges[1] = this->globaltransport_beatTimeChanges[(Index)(this->globaltransport_beatTimeChanges->length - 1)];
        this->globaltransport_beatTimeChanges->length = 2;

        if ((bool)(this->globaltransport_notify)) {
            this->getEngine()->sendBeatTimeEvent(this->globaltransport_beatTimeChanges[0]);
        }
    }

    if (this->globaltransport_timeSignatureChanges->length > 3) {
        this->globaltransport_timeSignatureChanges[0] = this->globaltransport_timeSignatureChanges[(Index)(this->globaltransport_timeSignatureChanges->length - 3)];
        this->globaltransport_timeSignatureChanges[1] = this->globaltransport_timeSignatureChanges[(Index)(this->globaltransport_timeSignatureChanges->length - 2)];
        this->globaltransport_timeSignatureChanges[2] = this->globaltransport_timeSignatureChanges[(Index)(this->globaltransport_timeSignatureChanges->length - 1)];
        this->globaltransport_timeSignatureChanges->length = 3;

        if ((bool)(this->globaltransport_notify)) {
            this->getEngine()->sendTimeSignatureEvent(
                (int)(this->globaltransport_timeSignatureChanges[0]),
                (int)(this->globaltransport_timeSignatureChanges[1])
            );
        }
    }

    this->globaltransport_notify = false;
}

void globaltransport_dspsetup(bool force) {
    if ((bool)(this->globaltransport_setupDone) && (bool)(!(bool)(force)))
        return;

    fillSignal(this->globaltransport_tempo, this->vs, this->globaltransport_lastTempo);
    this->globaltransport_tempoNeedsReset = false;
    fillSignal(this->globaltransport_state, this->vs, this->globaltransport_lastState);
    this->globaltransport_stateNeedsReset = false;
    this->globaltransport_setupDone = true;
}

bool stackprotect_check() {
    this->stackprotect_count++;

    if (this->stackprotect_count > 128) {
        console->log("STACK OVERFLOW DETECTED - stopped processing branch !");
        return true;
    }

    return false;
}

void updateTime(MillisecondTime time) {
    this->_currentTime = time;
    this->sampleOffsetIntoNextAudioBuffer = (SampleIndex)(rnbo_fround(this->msToSamps(time - this->getEngine()->getCurrentTime(), this->sr)));

    if (this->sampleOffsetIntoNextAudioBuffer >= (SampleIndex)(this->vs))
        this->sampleOffsetIntoNextAudioBuffer = (SampleIndex)(this->vs) - 1;

    if (this->sampleOffsetIntoNextAudioBuffer < 0)
        this->sampleOffsetIntoNextAudioBuffer = 0;
}

void assign_defaults()
{
    p_21_target = 0;
    _currentTime = 0;
    audioProcessSampleCount = 0;
    sampleOffsetIntoNextAudioBuffer = 0;
    zeroBuffer = nullptr;
    dummyBuffer = nullptr;
    didAllocateSignals = 0;
    vs = 0;
    maxvs = 0;
    sr = 44100;
    invsr = 0.00002267573696;
    globaltransport_tempo = nullptr;
    globaltransport_tempoNeedsReset = false;
    globaltransport_lastTempo = 120;
    globaltransport_state = nullptr;
    globaltransport_stateNeedsReset = false;
    globaltransport_lastState = 0;
    globaltransport_beatTimeChanges = { 0, 0 };
    globaltransport_timeSignatureChanges = { 4, 4, 0 };
    globaltransport_notify = false;
    globaltransport_bbuBase = 0;
    globaltransport_setupDone = false;
    stackprotect_count = 0;
    _voiceIndex = 0;
    _noteNumber = 0;
    isMuted = 1;
}

// member variables

    number p_21_target;
    MillisecondTime _currentTime;
    UInt64 audioProcessSampleCount;
    SampleIndex sampleOffsetIntoNextAudioBuffer;
    signal zeroBuffer;
    signal dummyBuffer;
    bool didAllocateSignals;
    Index vs;
    Index maxvs;
    number sr;
    number invsr;
    signal globaltransport_tempo;
    bool globaltransport_tempoNeedsReset;
    number globaltransport_lastTempo;
    signal globaltransport_state;
    bool globaltransport_stateNeedsReset;
    number globaltransport_lastState;
    list globaltransport_beatTimeChanges;
    list globaltransport_timeSignatureChanges;
    bool globaltransport_notify;
    number globaltransport_bbuBase;
    bool globaltransport_setupDone;
    number stackprotect_count;
    DataRef RNBODefaultSinus;
    Index _voiceIndex;
    Int _noteNumber;
    Index isMuted;
    indexlist paramInitIndices;
    indexlist paramInitOrder;
    RNBOSubpatcher_655* p_21;

};

PatcherInterface* createLoFiDrifter()
{
    return new LoFiDrifter();
}

#ifndef RNBO_NO_PATCHERFACTORY

extern "C" PatcherFactoryFunctionPtr GetPatcherFactoryFunction(PlatformInterface* platformInterface)
#else

extern "C" PatcherFactoryFunctionPtr LoFiDrifterFactoryFunction(PlatformInterface* platformInterface)
#endif

{
    Platform::set(platformInterface);
    return createLoFiDrifter;
}

} // end RNBO namespace

