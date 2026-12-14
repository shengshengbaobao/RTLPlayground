# IGMP (Internet Group Management Protocol) and MLD (Multicast Listener Discovery)
IGMP (for IPv4) and MLD (for IPv6) are protocols that control the distribution
of Layer-3 Multicast packets on the LAN, which otherwise would be flooded across the
entire network. For this to work, IGMP/MLD messages are sent, in particular
from MC consumers (e.g. the video-player that plays an IP-Multicast stream), but
also Multicast-aware routers to control switching of the IP-MC or underlying
L2-MC packets. The main usage in home networks is IPTV. 

The Web interface has independent IGMP and MLD settings in the Multicast menu.
The console accepts `igmp on|off|status` and `mld on|off|status`. Both default
to off and can be saved to Flash.

## Static router ports

In the Multicast menu, select a VLAN and its static IGMP router ports.
`igmp router <vid> <port>...` sets the same ports from the console.
The switch combines them with learned router ports for reports, leaves
and learned multicast groups. Link state, VLAN membership and STP apply.
Up to 16 VLANs can have static ports. `igmp router` lists the settings.
Use `igmp router <vid> delete` or clear the VLAN's selections to remove them.
Deleting a VLAN also removes its static router ports.

`mld router <port>...` sets the static ports for the switch-wide MLDv1
hardware path. `mld router` shows them. Use `mld router off` or clear all
selections to remove the mask. Both protocols retain their static settings
when snooping is disabled. Use **Save to flash** to restore them at boot.

## IPv4 forwarding

The CPU receives IGMP control frames and learns listeners and query sources
in their ingress VLAN. It programs the ASIC's independent VLAN lookup
table with the multicast MAC and VID. For a learned group in a VLAN with
a querier or static router port, the entry includes its listener and router ports. The ASIC
forwards the data frames. Unknown groups and link-local groups use VLAN
flooding. A query in one VLAN leaves other VLANs' forwarding unchanged.

The switch tracks 32 multicast MAC/VID pairs and queriers in 16 VLANs.
Additional groups use VLAN flooding when the corresponding state is full.
Members and router ports expire 260 seconds after their last report or
query, respectively. Loss of link or a blocking STP state also expires port
state. Changing a VLAN's ports or disabling IGMP removes the affected
hardware entries.

IPv4 multicast groups sharing a multicast MAC share the port mask within
that VLAN. IGMPv3 joins add listeners at group granularity. Leaves and empty
INCLUDE records retain the existing port until expiry because multiple
listeners can share a port. Source-specific filtering remains the router's
responsibility. Group MACs that alias 224.0.0.x use VLAN flooding.

## IPv6 forwarding

MLD enables the ASIC's MLDv1 control processing and dynamic multicast router
port learning. MLDv2 reports and IPv6 lookup misses are flooded within
their VLAN. With both protocols enabled, the shared IP multicast lookup
uses VLAN-aware MAC lookup for IPv4. MLD by itself uses the ASIC's IP
multicast lookup mode.

## Multicast status

On the Multicast page, the IGMP snooping card lists the VLAN and multicast
MAC of each learned IPv4 group. It shows listener ports and the forwarding
mask selected for the ASIC entry, using physical port numbers. An empty
forwarding list means the group is learned and uses VLAN flooding until a
router port is active.
IPv4 groups mapped to the same MAC share the row. `igmp show` displays
the same memberships with the ASIC port settings. When snooping is off,
the command returns immediately.

On the Overview page, a separate card below the Port card shows broadcast
and multicast RX/TX rates for every physical port, even with snooping
disabled. While the page is visible and active, it samples ASIC counters
and calculates packets per second using the elapsed time between samples.
The first sample and any counter that decreased are shown without a rate.

## Checking forwarding

Connect a querier, a sender and a receiver to ports in a test VLAN. With
IGMP enabled, start the receiver before sending the multicast stream.
Compare egress counters on the receiver and a switch port without listeners
or a router. Once the group has a report and a querier, the stream should
reach its listeners and router ports within the VLAN. Repeat in a second
VLAN with the same group and a different set of listeners. Check that both
port masks remain independent.
