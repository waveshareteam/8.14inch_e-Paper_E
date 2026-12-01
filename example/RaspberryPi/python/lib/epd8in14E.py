# /*****************************************************************************
# * | File        :   epd8in14E.py
# * | Author      :   Waveshare team
# * | Function    :   8.14inch e-Paper E driver
# ******************************************************************************/
import time
import epdconfig

from PIL import Image

EPD_WIDTH = 1024
EPD_HEIGHT = 576


class EPD:
    def __init__(self):
        self.width = EPD_WIDTH
        self.height = EPD_HEIGHT

        self.BLACK = 0x000000
        self.WHITE = 0xffffff
        self.YELLOW = 0x00ffff
        self.RED = 0x0000ff
        self.ORANGE = 0x0080ff
        self.BLUE = 0xff0000
        self.GREEN = 0x00ff00

        self.EPD_CS_M_PIN = epdconfig.EPD_CS_M_PIN
        self.EPD_CS_S_PIN = epdconfig.EPD_CS_S_PIN
        self.EPD_DC_PIN = epdconfig.EPD_DC_PIN
        self.EPD_RST_PIN = epdconfig.EPD_RST_PIN
        self.EPD_BUSY_PIN = epdconfig.EPD_BUSY_PIN
        self.EPD_PWR_PIN = epdconfig.EPD_PWR_PIN

    def reset(self):
        epdconfig.digital_write(self.EPD_RST_PIN, 1)
        time.sleep(0.02)
        epdconfig.digital_write(self.EPD_RST_PIN, 0)
        time.sleep(0.03)
        epdconfig.digital_write(self.EPD_RST_PIN, 1)
        time.sleep(0.03)

    def send_command_m(self, command):
        epdconfig.digital_write(self.EPD_DC_PIN, 0)
        epdconfig.spi_writebyte_m(command)

    def send_command_s(self, command):
        epdconfig.digital_write(self.EPD_DC_PIN, 0)
        epdconfig.spi_writebyte_s(command)

    def send_command_all(self, command):
        epdconfig.digital_write(self.EPD_DC_PIN, 0)
        epdconfig.spi_writebyte_all(command)

    def send_data_m(self, data):
        epdconfig.digital_write(self.EPD_DC_PIN, 1)
        epdconfig.spi_writebyte_m(data)

    def send_data_s(self, data):
        epdconfig.digital_write(self.EPD_DC_PIN, 1)
        epdconfig.spi_writebyte_s(data)

    def send_data_all(self, data):
        epdconfig.digital_write(self.EPD_DC_PIN, 1)
        epdconfig.spi_writebyte_all(data)

    def send_data2_m(self, buf, length):
        epdconfig.digital_write(self.EPD_DC_PIN, 1)
        epdconfig.spi_writebyte2_m(buf, length)

    def send_data2_s(self, buf, length):
        epdconfig.digital_write(self.EPD_DC_PIN, 1)
        epdconfig.spi_writebyte2_s(buf, length)

    def send_data2_all(self, buf, length):
        epdconfig.digital_write(self.EPD_DC_PIN, 1)
        epdconfig.spi_writebyte2_all(buf, length)

    def read_busy_h(self):
        print("e-Paper busy")
        while epdconfig.digital_read(self.EPD_BUSY_PIN) == 0:
            epdconfig.delay_ms(10)
        epdconfig.delay_ms(20)
        print("e-Paper busy release")

    def turn_on_display(self):
        print("Write PON")
        self.send_command_all(0x04)
        self.read_busy_h()
        epdconfig.delay_ms(10)

        self.send_command_all(0x06)
        self.send_data_all(0x6F)
        self.send_data_all(0x1F)
        self.send_data_all(0x16)
        self.send_data_all(0x25)

        print("Write DRF")
        epdconfig.delay_ms(50)
        self.send_command_all(0x12)
        self.send_data_all(0x00)
        self.read_busy_h()
        epdconfig.delay_ms(10)

        print("Write POF")
        self.send_command_all(0x02)
        self.send_data_all(0x00)
        self.read_busy_h()
        epdconfig.delay_ms(10)
        print("Display Done!!")

    def Init(self):
        print("EPD init...")
        epdconfig.module_init()

        self.reset()
        self.read_busy_h()

        self.send_command_all(0xAA)
        self.send_data_all(0x49)
        self.send_data_all(0x55)
        self.send_data_all(0x20)
        self.send_data_all(0x08)
        self.send_data_all(0x09)
        self.send_data_all(0x18)

        self.send_command_all(0x01)
        self.send_data_all(0x3F)

        self.send_command_all(0x00)
        self.send_data_all(0x5F)
        self.send_data_all(0x69)
        self.read_busy_h()
        epdconfig.delay_ms(10)

        self.send_command_all(0x05)
        self.send_data_all(0x40)
        self.send_data_all(0x1F)
        self.send_data_all(0x1F)
        self.send_data_all(0x2C)

        self.send_command_all(0x08)
        self.send_data_all(0x6F)
        self.send_data_all(0x1F)
        self.send_data_all(0x1F)
        self.send_data_all(0x22)

        self.send_command_all(0x06)
        self.send_data_all(0x6F)
        self.send_data_all(0x1F)
        self.send_data_all(0x16)
        self.send_data_all(0x16)

        self.send_command_all(0x03)
        self.send_data_all(0x00)
        self.send_data_all(0x54)
        self.send_data_all(0x00)
        self.send_data_all(0x44)

        self.send_command_all(0x60)
        self.send_data_all(0x02)
        self.send_data_all(0x00)

        self.send_command_all(0x30)
        self.send_data_all(0x08)

        self.send_command_all(0x61)
        self.send_data_all(0x02)
        self.send_data_all(0x00)
        self.send_data_all(0x02)
        self.send_data_all(0x40)
        self.read_busy_h()
        epdconfig.delay_ms(10)

        self.send_command_all(0x50)
        self.send_data_all(0x3F)

        self.send_command_all(0xE3)
        self.send_data_all(0x2F)

        self.send_command_all(0x84)
        self.send_data_all(0x01)

        self.send_command_all(0xE0)
        self.send_data_all(0x01)

    def getbuffer(self, image):
        pal_image = Image.new("P", (1, 1))
        pal_image.putpalette(
            (
                0, 0, 0,
                255, 255, 255,
                255, 255, 0,
                255, 0, 0,
                255, 128, 0,
                0, 0, 255,
                0, 255, 0,
            ) + (0, 0, 0) * 249
        )

        imwidth, imheight = image.size
        if imwidth == self.width and imheight == self.height:
            image_temp = image
        elif imwidth == self.height and imheight == self.width:
            image_temp = image.rotate(90, expand=True)
        else:
            raise ValueError(
                "Invalid image dimensions: %d x %d, expected %d x %d"
                % (imwidth, imheight, self.width, self.height)
            )

        image_7color = image_temp.convert("RGB").quantize(palette=pal_image)
        buf_7color = bytearray(image_7color.tobytes("raw"))

        buf = [0x00] * int(self.width * self.height / 2)
        idx = 0
        for i in range(0, len(buf_7color), 2):
            buf[idx] = (buf_7color[i] << 4) + buf_7color[i + 1]
            idx += 1
        return buf

    def Clear(self, color=0x01):
        packed_color = (color << 4) | color
        line = [packed_color] * int(self.width / 2)

        self.send_command_m(0x10)
        for _ in range(int(self.height / 2)):
            self.send_data2_m(line, len(line))

        self.send_command_s(0x10)
        for _ in range(int(self.height / 2)):
            self.send_data2_s(line, len(line))

        self.turn_on_display()

    def display(self, image):
        width_bytes = int(self.width / 2)
        chip_width_bytes = int(width_bytes / 2)

        self.send_command_m(0x10)
        for j in range(self.height):
            start = j * width_bytes
            self.send_data2_m(image[start:start + chip_width_bytes], chip_width_bytes)

        self.send_command_s(0x10)
        for j in range(self.height):
            start = j * width_bytes + chip_width_bytes
            self.send_data2_s(image[start:start + chip_width_bytes], chip_width_bytes)

        self.turn_on_display()

    def sleep(self):
        self.send_command_all(0x07)
        self.send_data_all(0xA5)
        epdconfig.delay_ms(2000)
        epdconfig.module_exit()


### END OF FILE ###
