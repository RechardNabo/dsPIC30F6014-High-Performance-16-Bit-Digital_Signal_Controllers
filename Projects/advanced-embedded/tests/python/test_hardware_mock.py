from mock_hardware import MockDspicAccumulator

def test_fixed_point_accumulator_round_trip_and_clear():
    dsp = MockDspicAccumulator()
    dsp.mac([16384, -16384], [16384, 16384])
    assert dsp.read_q15() == 0
    dsp.clear()
    dsp.mac([16384], [16384])
    assert dsp.read_q15() == 8192

def test_overflow_saturates_instead_of_wrapping():
    dsp = MockDspicAccumulator()
    dsp.mac([32767, 32767], [32767, 32767])
    assert dsp.read_q15() == 32767
