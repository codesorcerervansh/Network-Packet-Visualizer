# Demonstration checklist

1. Launch with R1, R2, R3 visible.
2. Click **Select Source**, click R1.
3. Click **Select Destination**, click R3.
4. Click **Find Shortest Path** and show the highlighted R1-R2-R3 route and cost 6.0.
5. Click **Send Packet** and show the packet moving along the highlighted route.
6. Click **+ Add Router**. Enter R4. Select R1 and R2 and set weights directly in their row fields. Create the router.
7. Click **+ Add Link**, set a weight, then click two routers.
8. Click **Toggle Link**, choose the two ends of a link, then run Dijkstra again to demonstrate recalculation.
9. Use **Clear Route** before starting a fresh route demonstration.
10. Maximize or resize the window once before the demonstration and verify that buttons and graph nodes remain clickable.


Add Router validation: at least one adjacent router is required; a second adjacent router is optional. If none is selected, creation is blocked and the UI shows a clear message.
