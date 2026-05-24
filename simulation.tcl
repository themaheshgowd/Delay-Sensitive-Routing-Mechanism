set ns [new Simulator]

set tracefile [open out.tr w]
$ns trace-all $tracefile

for {set i 0} {$i < 6} {incr i} {
    set n($i) [$ns node]
}

$ns duplex-link $n(0) $n(1) 10Mb 5ms DropTail
$ns duplex-link $n(1) $n(3) 10Mb 3ms DropTail
$ns duplex-link $n(3) $n(4) 10Mb 4ms DropTail
$ns duplex-link $n(4) $n(5) 10Mb 6ms DropTail

set udp0 [new Agent/UDP]
$ns attach-agent $n(0) $udp0

set null0 [new Agent/Null]
$ns attach-agent $n(5) $null0

$ns connect $udp0 $null0

set cbr0 [new Application/Traffic/CBR]
$cbr0 set packetSize_ 512
$cbr0 set interval_ 0.01
$cbr0 attach-agent $udp0

$ns at 1.0 "$cbr0 start"
$ns at 5.0 "$cbr0 stop"

proc finish {} {
    global ns tracefile
    $ns flush-trace
    close $tracefile
    exit 0
}

$ns at 5.1 "finish"

$ns run
