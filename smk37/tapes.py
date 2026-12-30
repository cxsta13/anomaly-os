# Original single-note instrument cycles. 8-bit square-root companding, seamless periodic partials.
from math import sin,pi,exp,sqrt
def write(out):
    with out.open('w') as f:
        f.write("static const signed char reels[4][2][4096]={\n")
        for a in range(4):
            f.write("{")
            for z in range(2):
                base=(52,104)[z]
                data=[0.]*4096
                for h in range(1,1800//base):
                    hz=h*base*11025/4096
                    bell=lambda c,w:exp(-((hz-c)/w)**2)
                    level=(1/h**2.15*(1+.3*bell(900,440)),
                           (.08+1.3*bell(710,165)+bell(1150,182)+.6*bell(2520,290))/h**.56,
                           (1+.95*bell(480,170)+.8*bell(1600,400))/h**1.27,
                           (.62+bell(850,290)+1.4*bell(2700,550))/h**.94)[a]
                    for j in range(4096):
                        t=j/4096
                        phase=2*pi*(base*h*t+.014*h*sin(4*pi*t)+.07*sin(8*pi*t+h)+h*h*.113)
                        data[j]+=level*(sin(phase)+(.06,.5,.17,.42)[a]*sin(phase+2*pi*t+.57*h))
                peak=max(map(abs,data))
                f.write("{"+",".join(str(round(126*sqrt(abs(x)/peak)*(1 if x>0 else -1))) for x in data)+"},\n")
            f.write("},\n")
        f.write("};\n")
