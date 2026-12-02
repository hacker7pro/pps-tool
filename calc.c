/* pps_calc.c  –  PPS Calculator (min 6 bytes, holds window open) */
#include <stdio.h>

#define MIN_PKT_BYTES 6.0
#define MIN_PKT_BITS  (MIN_PKT_BYTES * 8.0)   /* 48 bits */

/* Flush the rest of the current input line (EOF-safe) */
static void flush_line(void)
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF) { /* discard */ }
}

int main(void)
{
    double duration, bandwidth, packet_size;
    int    bw_unit, pkt_unit;

    printf("===== PPS (Packets Per Second) Calculator =====\n");
    printf("(Minimum packet size = %.0f bytes = %.0f bits)\n\n",
           MIN_PKT_BYTES, MIN_PKT_BITS);

    /* ---------- 1. Real time ---------- */
    do {
        printf("Enter real time (duration) in seconds (> 0): ");
        if (scanf("%lf", &duration) == 1 && duration > 0)
            break;
        printf("  !! Invalid duration, try again.\n");
        flush_line();
    } while (1);
    flush_line();

    /* ---------- 2. Bandwidth ---------- */
    do {
        printf("\nBandwidth unit:\n"
               "  1) bps\n"
               "  2) Kbps (1e3)\n"
               "  3) Mbps (1e6)\n"
               "  4) Gbps (1e9)\n"
               "Select unit [1-4]: ");
        if (scanf("%d", &bw_unit) == 1 && bw_unit >= 1 && bw_unit <= 4)
            break;
        printf("  !! Invalid unit, try again.\n");
        flush_line();
    } while (1);
    flush_line();

    do {
        printf("Enter bandwidth size (> 0): ");
        if (scanf("%lf", &bandwidth) == 1 && bandwidth > 0)
            break;
        printf("  !! Invalid bandwidth, try again.\n");
        flush_line();
    } while (1);
    flush_line();

    double bw_bps;
    switch (bw_unit) {
        case 1: bw_bps = bandwidth;        break;
        case 2: bw_bps = bandwidth * 1e3;  break;
        case 3: bw_bps = bandwidth * 1e6;  break;
        default:bw_bps = bandwidth * 1e9;  break;
    }

    /* ---------- 3. Packet size (min 6 bytes / 48 bits) ---------- */
    do {
        printf("\nPacket size unit:\n"
               "  1) bytes\n"
               "  2) bits\n"
               "Select unit [1-2]: ");
        if (scanf("%d", &pkt_unit) == 1 && pkt_unit >= 1 && pkt_unit <= 2)
            break;
        printf("  !! Invalid unit, try again.\n");
        flush_line();
    } while (1);
    flush_line();

    double pkt_bits;
    for (;;) {
        if (pkt_unit == 1) {
            printf("Enter packet size in bytes (min %.0f): ", MIN_PKT_BYTES);
            if (scanf("%lf", &packet_size) != 1) {
                printf("  !! Invalid number, try again.\n");
                flush_line();
                continue;
            }
            if (packet_size < MIN_PKT_BYTES) {
                printf("  !! Must be >= %.0f bytes. You entered %.2f.\n",
                       MIN_PKT_BYTES, packet_size);
                flush_line();
                continue;
            }
            pkt_bits = packet_size * 8.0;
            break;
        } else {
            printf("Enter packet size in bits (min %.0f): ", MIN_PKT_BITS);
            if (scanf("%lf", &packet_size) != 1) {
                printf("  !! Invalid number, try again.\n");
                flush_line();
                continue;
            }
            if (packet_size < MIN_PKT_BITS) {
                printf("  !! Must be >= %.0f bits. You entered %.2f.\n",
                       MIN_PKT_BITS, packet_size);
                flush_line();
                continue;
            }
            pkt_bits = packet_size;
            break;
        }
    }
    flush_line();   /* eat trailing newline after last scanf */

    /* ---------- 4. Compute ---------- */
    double pps           = bw_bps / pkt_bits;
    double total_packets = pps * duration;

    /* ---------- 5. Report ---------- */
    printf("\n===== Results =====\n");
    printf("Bandwidth      : %.3f bps  (%.4f Mbps)\n", bw_bps, bw_bps / 1e6);
    printf("Packet size    : %.2f bytes (%.2f bits)\n",
           pkt_bits / 8.0, pkt_bits);
    printf("Duration       : %.3f s\n", duration);
    printf("-----------------------------------\n");
    printf("PPS            : %.2f packets/sec\n", pps);
    printf("Total packets  : %.0f packets in %.3f s\n",
           total_packets, duration);
    printf("===================================\n");
    printf("Note: overhead (Ethernet/IP/UDP headers, IFG) not included.\n");

    /* ---------- 6. Hold the window open ---------- */
    printf("\nPress Enter to exit...");
    fflush(stdout);
    getchar();      /* waits for Enter; leftover newline already flushed */

    return 0;
}
