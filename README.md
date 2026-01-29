# I2c mux and hot plug 

The goal of this mini project is simulate hot pluging HH modules. 

There are three parts: 
- device tree overlay for the static I2C multiplexer (TCA9548A) 
- a userspace program to react to hot plug detect events and instantate the TCA 9539 gpio expander driver (this does not exist just yet) 



## Build the device tree overlay

```bash
dtc -@ -I dts -O dtb -o tca9548a.dtbo tca9548a-overlay.dts
```

Copy the .dtbo into the overlays directory 
The directory below is for ubuntu on raspi. Raspian is different. 
```bash
sudo cp tca9548a.dtbo /boot/firmware/current/overlays/
sudo sync
```

Add the following lines to /boot/firmware/config.txt
```bash
dtparam=i2c_arm=on
dtoverlay=tca9548a
```

## check on the i2c bus
### list the i2c busses
```bash
i2cdetect -l
```
response 
```bash
i2c-1   i2c             Synopsys DesignWare I2C adapter         I2C adapter
i2c-13  i2c             107d508200.i2c                          I2C adapter
i2c-14  i2c             107d508280.i2c                          I2C adapter
i2c-15  i2c             i2c-1-mux (chan_id 0)                   I2C adapter
i2c-16  i2c             i2c-1-mux (chan_id 1)                   I2C adapter
i2c-17  i2c             i2c-1-mux (chan_id 2)                   I2C adapter
i2c-18  i2c             i2c-1-mux (chan_id 3)                   I2C adapter
i2c-19  i2c             i2c-1-mux (chan_id 4)                   I2C adapter
i2c-20  i2c             i2c-1-mux (chan_id 5)                   I2C adapter
i2c-21  i2c             i2c-1-mux (chan_id 6)                   I2C adapter
i2c-22  i2c             i2c-1-mux (chan_id 7)                   I2C adapter
```
### detect i2c devices
```bash
i2cdetect -y 1
```
response - address 0x70 is the mux
```bash
     0  1  2  3  4  5  6  7  8  9  a  b  c  d  e  f
00:                         -- -- -- -- -- -- -- -- 
10: -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- 
20: -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- 
30: -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- 
40: -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- 
50: -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- 
60: -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- 
70: UU -- -- -- -- -- -- --    
```

## Manually instantiate the TCA9539 device - from above i2c-16 is channel 1 of the mux
```bash
echo tca9539 0x77 | sudo tee /sys/bus/i2c/devices/i2c-16/new_device
```

remove the same device 
```bash
echo 0x77 | sudo tee /sys/bus/i2c/devices/i2c-16/delete_device
```
