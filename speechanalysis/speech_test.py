import numpy as np

def test_AC(func):
    test_frame = [-1, 0, 1, 0, -1, 0, 1, 0, -1, 0, 1, 0, -1, 0, 1, 0]
    lpc_order = 8
    estimated_out = [1, 0.0, 0.9230769230769231, 0.0, 2.391249591500338e-16, 0.0, 5.828670879282072e-16, 0.0, 0.07692307692307729]

    test_lpc_coeffs_AC = func(test_frame, lpc_order)
    return np.allclose(estimated_out, test_lpc_coeffs_AC)


def test_LD(func):
    test_frame = [-1, 0, 1, 0, -1, 0, 1, 0, -1, 0, 1, 0, -1, 0, 1, 0]
    lpc_order = 8
    estimated_out = [1, 0.0, 0.9230769230769231, 0.0, 2.391249591500338e-16, 0.0, 5.828670879282072e-16, 0.0, 0.07692307692307729]

    test_lpc_coeffs_ld = func(test_frame, lpc_order)
    return np.allclose(estimated_out, test_lpc_coeffs_ld)


def test_formants(func):
    test_lpc = [ 1.        , -1.2       ,  0.365     , -0.8275    ,  1.03933125, -0.68083125,  0.94358356, -0.5481268 ,  0.19899489, -0.33499384, 0.16320558]
    formants = np.array([ 0.9+0.3j, 0.1+0.85j, -0.7+0.6j])
    estimated_formants = func(test_lpc)
    print('formants:', formants, 'estimated_formants:', estimated_formants)
    return np.allclose(formants,  estimated_formants)


def test_complex2hertz(func):
    complex_numbers = [1, 1j, -1, -1j]
    estimated_out = np.array([ 0., 25., 50., -25.])
    test_hertz = func(complex_numbers, 100)
    return np.allclose(estimated_out, test_hertz)


def test_CalcResPredGain(func):
    test_frame = np.array([-1, 0, 1, 0, -1, 0, 1, 0, -1, 0, 1, 0, -1, 0, 1, 0])
    test_lpc = np.array([1, 0.0, 0.9230769230769231, 0.0, 2.391249591500338e-16, 0.0, 5.828670879282072e-16, 0.0, 0.07692307692307729])
    output_res = np.array([-1., 0., 0.07692308, 0., -0.07692308, 0., 0.07692308, 0., -0.15384615, 0., 0.15384615, 0., -0.15384615, 0., 0.15384615, 0.])
    test_predGain = 8.56818842342
    res1, predGain = func(test_lpc, test_frame)
    res = np.array(res1)
    return np.allclose(output_res, res) and np.allclose(test_predGain, predGain)

def test_freq_vec(func):
    test_winlen = 16
    test_samplingrate = 16000
    test_freq_vec = np.array([   0, 1000, 2000, 3000, 4000, 5000, 6000, 7000])
    output_freq_vec = func(test_winlen, test_samplingrate)
    return np.allclose(test_freq_vec, output_freq_vec)
