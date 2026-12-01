# /*****************************************************************************
# * | File        :	  epdconfig.py
# * | Author      :   Waveshare electrices
# * | Function    :   Hardware underlying interface
# * | Info        :
# *----------------
# * |	This version:   V1.0
# * | Date        :   2019-11-01
# * | Info        :   
# ******************************************************************************/
# Permission is hereby granted, free of charge, to any person obtaining a copy
# of this software and associated documnetation files (the "Software"), to deal
# in the Software without restriction, including without limitation the rights
# to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
# copies of the Software, and to permit persons to  whom the Software is
# furished to do so, subject to the following conditions:
#
# The above copyright notice and this permission notice shall be included in
# all copies or substantial portions of the Software.
#
# THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
# IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
# FITNESS OR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
# AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
# LIABILITY WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
# OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN
# THE SOFTWARE.
#
# Requires python3-lgpio and SPI0 enabled (CE0 and CE1).
from pathlib import Path
import time

import lgpio

EPD_CS_M_PIN = 8
EPD_CS_S_PIN = 7
EPD_DC_PIN = 25
EPD_RST_PIN = 17
EPD_BUSY_PIN = 24
EPD_PWR_PIN = 18

_gpio = None
_spi_m = None
_spi_s = None


def digital_write(pin, value):
    lgpio.gpio_write(_gpio, pin, value)


def digital_read(pin):
    return lgpio.gpio_read(_gpio, pin)


def spi_writebyte_m(value):
    lgpio.spi_write(_spi_m, bytes((value,)))


def spi_writebyte_s(value):
    lgpio.spi_write(_spi_s, bytes((value,)))


def spi_writebyte_all(value):
    spi_writebyte_m(value)
    spi_writebyte_s(value)


def spi_writebyte2_m(buf, length):
    lgpio.spi_write(_spi_m, bytes(buf[:length]))


def spi_writebyte2_s(buf, length):
    lgpio.spi_write(_spi_s, bytes(buf[:length]))


def spi_writebyte2_all(buf, length):
    spi_writebyte2_m(buf, length)
    spi_writebyte2_s(buf, length)


def delay_ms(delaytime):
    time.sleep(delaytime / 1000.0)


def module_init():
    global _gpio, _spi_m, _spi_s
    if _gpio is not None:
        return
    model = Path("/proc/device-tree/model").read_text()
    _gpio = lgpio.gpiochip_open(4 if "Raspberry Pi 5" in model else 0)
    try:
        lgpio.gpio_claim_output(_gpio, EPD_DC_PIN, 0)
        lgpio.gpio_claim_output(_gpio, EPD_RST_PIN, 0)
        lgpio.gpio_claim_input(_gpio, EPD_BUSY_PIN)
        lgpio.gpio_claim_output(_gpio, EPD_PWR_PIN, 0)
        _spi_m = lgpio.spi_open(0, 0, 10_000_000, 0)
        _spi_s = lgpio.spi_open(0, 1, 10_000_000, 0)
        digital_write(EPD_PWR_PIN, 1)
    except Exception:
        _close_handles()
        raise


def _close_handles():
    global _gpio, _spi_m, _spi_s
    if _spi_s is not None:
        lgpio.spi_close(_spi_s)
        _spi_s = None
    if _spi_m is not None:
        lgpio.spi_close(_spi_m)
        _spi_m = None
    if _gpio is not None:
        lgpio.gpiochip_close(_gpio)
        _gpio = None


def module_exit():
    if _gpio is None:
        return
    try:
        digital_write(EPD_DC_PIN, 0)
        digital_write(EPD_RST_PIN, 0)
        digital_write(EPD_PWR_PIN, 0)
    finally:
        _close_handles()
