set ns [new Simulator]

set tf [open exp10.tr w]
$ns trace-all $tf

set nf [open exp10.nam w]
$ns namtrace-all $nf

set n0 [$ns node]
set n1 [$ns node]
set n2 [$ns node]

$ns duplex-link $n0 $n1 1Mb 10ms DropTail
$ns duplex-link $n1 $n2 500Kb 10ms DropTail

$ns queue-limit $n0 $n1 10
$ns queue-limit $n1 $n2 5

$ns duplex-link-op $n0 $n1 orient right
$ns duplex-link-op $n1 $n2 orient right

set udp [new Agent/UDP]
$ns attach-agent $n0 $udp

set null [new Agent/Null]
$ns attach-agent $n2 $null

$ns connect $udp $null

set cbr [new Application/Traffic/CBR]
$cbr set packetSize_ 1000
$cbr set interval_ 0.005
$cbr attach-agent $udp

$ns at 0.5 "$cbr start"
$ns at 4.5 "$cbr stop"

proc countDrops {filename} {
    set fp [open $filename r]
    set drops 0

    while {[gets $fp line] >= 0} {
        set fields [split $line]
        if {[lindex $fields 0] == "d"} {
            incr drops
        }
    }

    close $fp
    return $drops
}

proc finish {} {
    global ns tf nf

    $ns flush-trace
    close $tf
    close $nf

    set drops [countDrops "exp10.tr"]
    puts "Total Packets Dropped = $drops"

    exec nam exp10.nam &
    exit 0
}

$ns at 5.0 "finish"
$ns run
